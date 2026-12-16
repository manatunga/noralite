/// @file codegen.cpp
/// @brief Implementation of Pass 2 RV32I bit-packing and immediate range validation.

#include <format>
#include <utility>

#include "codegen.hpp"

namespace noralite::assembler
{
    namespace
    {
        /// @brief Encodes an R-type instruction (register-register ALU).
        /// @param inst Validated parsed instruction.
        /// @return Packed 32-bit machine word.
        [[nodiscard]] constexpr std::uint32_t encode_r(const ParsedInstruction &inst) noexcept
        {
            const std::uint32_t rd = static_cast<std::uint32_t>(inst.rd);
            const std::uint32_t rs1 = static_cast<std::uint32_t>(inst.rs1);
            const std::uint32_t rs2 = static_cast<std::uint32_t>(inst.rs2);
            const std::uint32_t opcode = static_cast<std::uint32_t>(inst.spec->opcode);
            const std::uint32_t funct3 = static_cast<std::uint32_t>(inst.spec->funct3);
            const std::uint32_t funct7 = static_cast<std::uint32_t>(inst.spec->funct7);

            return ((funct7 & 0x7fu) << 25) |
                   ((rs2 & 0x1fu) << 20) |
                   ((rs1 & 0x1fu) << 15) |
                   ((funct3 & 0x7u) << 12) |
                   ((rd & 0x1fu) << 7) |
                   (opcode & 0x7fu);
        }

        /// @brief Encodes an I-type instruction (immediate ALU, shift immediate, load, or JALR).
        /// @param inst Validated parsed instruction.
        /// @param imm Resolved 12-bit signed immediate or 5-bit shift amount.
        /// @return Packed 32-bit machine word.
        [[nodiscard]] constexpr std::uint32_t encode_i(const ParsedInstruction &inst, std::int32_t imm) noexcept
        {
            const std::uint32_t uimm = static_cast<std::uint32_t>(imm);
            const std::uint32_t rd = static_cast<std::uint32_t>(inst.rd);
            const std::uint32_t rs1 = static_cast<std::uint32_t>(inst.rs1);
            const std::uint32_t opcode = static_cast<std::uint32_t>(inst.spec->opcode);
            const std::uint32_t funct3 = static_cast<std::uint32_t>(inst.spec->funct3);
            const std::uint32_t funct7 = static_cast<std::uint32_t>(inst.spec->funct7);

            const std::uint32_t upper_bits = (inst.spec->syntax == SyntaxPattern::REG_REG_SHAMT)
                                                 ? (((funct7 & 0x7fu) << 25) | ((uimm & 0x1fu) << 20))
                                                 : ((uimm & 0xfffu) << 20);

            return upper_bits |
                   ((rs1 & 0x1fu) << 15) |
                   ((funct3 & 0x7u) << 12) |
                   ((rd & 0x1fu) << 7) |
                   (opcode & 0x7fu);
        }

        /// @brief Encodes an S-type instruction (memory store).
        /// @param inst Validated parsed instruction.
        /// @param imm Resolved 12-bit signed byte offset.
        /// @return Packed 32-bit machine word.
        [[nodiscard]] constexpr std::uint32_t encode_s(const ParsedInstruction &inst, std::int32_t imm) noexcept
        {
            const std::uint32_t uimm = static_cast<std::uint32_t>(imm);
            const std::uint32_t rs1 = static_cast<std::uint32_t>(inst.rs1);
            const std::uint32_t rs2 = static_cast<std::uint32_t>(inst.rs2);
            const std::uint32_t opcode = static_cast<std::uint32_t>(inst.spec->opcode);
            const std::uint32_t funct3 = static_cast<std::uint32_t>(inst.spec->funct3);

            return (((uimm >> 5) & 0x7fu) << 25) |
                   ((rs2 & 0x1fu) << 20) |
                   ((rs1 & 0x1fu) << 15) |
                   ((funct3 & 0x7u) << 12) |
                   ((uimm & 0x1fu) << 7) |
                   (opcode & 0x7fu);
        }

        /// @brief Encodes a B-type instruction (conditional branch).
        /// @param inst Validated parsed instruction.
        /// @param offset Resolved 13-bit signed PC-relative byte offset.
        /// @return Packed 32-bit machine word.
        [[nodiscard]] constexpr std::uint32_t encode_b(const ParsedInstruction &inst, std::int32_t offset) noexcept
        {
            const std::uint32_t uimm = static_cast<std::uint32_t>(offset);
            const std::uint32_t rs1 = static_cast<std::uint32_t>(inst.rs1);
            const std::uint32_t rs2 = static_cast<std::uint32_t>(inst.rs2);
            const std::uint32_t opcode = static_cast<std::uint32_t>(inst.spec->opcode);
            const std::uint32_t funct3 = static_cast<std::uint32_t>(inst.spec->funct3);

            return (((uimm >> 12) & 0x1u) << 31) |
                   (((uimm >> 5) & 0x3fu) << 25) |
                   ((rs2 & 0x1fu) << 20) |
                   ((rs1 & 0x1fu) << 15) |
                   ((funct3 & 0x7u) << 12) |
                   (((uimm >> 1) & 0xfu) << 8) |
                   (((uimm >> 11) & 0x1u) << 7) |
                   (opcode & 0x7fu);
        }

        /// @brief Encodes a U-type instruction (LUI, AUIPC).
        /// @param inst Validated parsed instruction.
        /// @param imm 20-bit upper immediate value (0 to 0xFFFFF).
        /// @return Packed 32-bit machine word.
        [[nodiscard]] constexpr std::uint32_t encode_u(const ParsedInstruction &inst, std::int32_t imm) noexcept
        {
            const std::uint32_t uimm = static_cast<std::uint32_t>(imm);
            const std::uint32_t rd = static_cast<std::uint32_t>(inst.rd);
            const std::uint32_t opcode = static_cast<std::uint32_t>(inst.spec->opcode);

            return ((uimm & 0xfffffu) << 12) |
                   ((rd & 0x1fu) << 7) |
                   (opcode & 0x7fu);
        }

        /// @brief Encodes a J-type instruction (JAL unconditional jump).
        /// @param inst Validated parsed instruction.
        /// @param offset Resolved 21-bit signed PC-relative byte offset.
        /// @return Packed 32-bit machine word.
        [[nodiscard]] constexpr std::uint32_t encode_j(const ParsedInstruction &inst, std::int32_t offset) noexcept
        {
            const std::uint32_t uimm = static_cast<std::uint32_t>(offset);
            const std::uint32_t rd = static_cast<std::uint32_t>(inst.rd);
            const std::uint32_t opcode = static_cast<std::uint32_t>(inst.spec->opcode);

            return (((uimm >> 20) & 0x1u) << 31) |
                   (((uimm >> 1) & 0x3ffu) << 21) |
                   (((uimm >> 11) & 0x1u) << 20) |
                   (((uimm >> 12) & 0xffu) << 12) |
                   ((rd & 0x1fu) << 7) |
                   (opcode & 0x7fu);
        }
    } // namespace

    CodeGen::CodeGen(const ProgramIR &program, const SymbolMap &symbols, Diagnostics &diagnostics) noexcept
        : program_(program), symbols_(symbols), diagnostics_(diagnostics) {}

    std::optional<std::int32_t> CodeGen::resolve_immediate(const ParsedInstruction &inst)
    {
        if (inst.target_label.has_value())
        {
            auto it = symbols_.find(*inst.target_label);
            if (it == symbols_.end())
            {
                diagnostics_.report({
                    ErrorSeverity::ERROR,
                    ErrorCode::SYM_UNDEFINED_LABEL,
                    inst.location,
                    std::format("undefined target label '{}'", *inst.target_label),
                    std::format("define '{}:' in the file or check the label spelling", *inst.target_label),
                });
                return std::nullopt;
            }

            const std::int32_t offset = static_cast<std::int32_t>(it->second) - static_cast<std::int32_t>(pc_);
            if ((offset & 0x1) != 0)
            {
                diagnostics_.report({
                    ErrorSeverity::ERROR,
                    ErrorCode::CODEGEN_MISALIGNED_TARGET,
                    inst.location,
                    std::format("branch/jump target offset {} is not 2-byte aligned", offset),
                    "instruction addresses and branch targets must be aligned to multiples of 2 or 4 bytes",
                });
                return std::nullopt;
            }

            return offset;
        }

        return inst.imm;
    }

    std::optional<std::uint32_t> CodeGen::encode_instruction(const ParsedInstruction &inst)
    {
        if (inst.spec->syntax == SyntaxPattern::NONE)
        {
            if (inst.spec->opcode == 0b0001111)
            {
                return 0x0ff0000fu;
            }
            if (inst.spec->opcode == 0b1110011 && inst.spec->funct7 == 1)
            {
                return 0x00100073u;
            }
            if (inst.spec->opcode == 0b1110011)
            {
                return 0x00000073u;
            }
        }

        if (inst.spec->format == FormatType::R)
        {
            return encode_r(inst);
        }

        const auto imm = resolve_immediate(inst);
        if (!imm)
        {
            return std::nullopt;
        }

        switch (inst.spec->format)
        {
        case FormatType::I:
            if (inst.spec->syntax == SyntaxPattern::REG_REG_SHAMT && !(0 <= *imm && *imm <= 31))
            {
                diagnostics_.report({
                    ErrorSeverity::ERROR,
                    ErrorCode::CODEGEN_IMM_OUT_OF_RANGE,
                    inst.location,
                    std::format("immediate value {} is out of range for 5-bit shift field", *imm),
                    "RV32I shift amounts must be between 0 and 31",
                });
                return std::nullopt;
            }
            else if (!(-2048 <= *imm && *imm <= 2047))
            {
                diagnostics_.report({
                    ErrorSeverity::ERROR,
                    ErrorCode::CODEGEN_IMM_OUT_OF_RANGE,
                    inst.location,
                    std::format("immediate value {} is out of range for signed 12-bit field", *imm),
                    "signed 12-bit immediates must be between -2048 and 2047 (use 'lui' + 'addi' for larger constants)",
                });
                return std::nullopt;
            }
            else
            {
                return encode_i(inst, *imm);
            }

        case FormatType::S:
            if (!(-2048 <= *imm && *imm <= 2047))
            {
                diagnostics_.report({
                    ErrorSeverity::ERROR,
                    ErrorCode::CODEGEN_IMM_OUT_OF_RANGE,
                    inst.location,
                    std::format("immediate value {} is out of range for signed 12-bit field", *imm),
                    "signed 12-bit immediates must be between -2048 and 2047 (use 'lui' + 'addi' for larger constants)",
                });
                return std::nullopt;
            }

            return encode_s(inst, *imm);

        case FormatType::B:
            if (!(-4096 <= *imm && *imm <= 4094))
            {
                diagnostics_.report({
                    ErrorSeverity::ERROR,
                    ErrorCode::CODEGEN_IMM_OUT_OF_RANGE,
                    inst.location,
                    std::format("branch offset {} exceeds signed 13-bit range", *imm),
                    "conditional branches can only jump between -4096 and +4094 bytes from the current instruction",
                });
                return std::nullopt;
            }

            return encode_b(inst, *imm);

        case FormatType::U:
            if (!(0 <= *imm && *imm <= 0xfffff))
            {
                diagnostics_.report({
                    ErrorSeverity::ERROR,
                    ErrorCode::CODEGEN_IMM_OUT_OF_RANGE,
                    inst.location,
                    std::format("upper immediate {} is out of range for 20-bit field", *imm),
                    "upper immediates must fit within 20 bits (0 to 0xFFFFF)",
                });
                return std::nullopt;
            }

            return encode_u(inst, *imm);

        case FormatType::J:
            if (!(-1048576 <= *imm && *imm <= 1048574))
            {
                diagnostics_.report({
                    ErrorSeverity::ERROR,
                    ErrorCode::CODEGEN_IMM_OUT_OF_RANGE,
                    inst.location,
                    std::format("jump offset {} exceeds signed 21-bit range", *imm),
                    "'jal' can only jump between -1048576 and +1048574 bytes from the current instruction",
                });
                return std::nullopt;
            }

            return encode_j(inst, *imm);

        default:
            return std::nullopt;
        }
    }

    MachineCode CodeGen::generate(const ProgramIR &program, const SymbolMap &symbols, Diagnostics &diagnostics)
    {
        CodeGen gen(program, symbols, diagnostics);
        for (const auto &inst : gen.program_)
        {
            if (inst.spec == nullptr)
            {
                continue;
            }

            const auto word = gen.encode_instruction(inst);
            if (word.has_value())
            {
                gen.code_.push_back(*word);
            }

            gen.pc_ += 4;
        }

        return std::move(gen.code_);
    }
} // namespace noralite::assembler
