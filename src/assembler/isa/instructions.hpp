/// @file instructions.hpp
/// @brief RV32I base instruction metadata, formats, syntax patterns, and lookup interface.

#pragma once

#include <cstdint>
#include <string_view>

namespace noralite::assembler
{
    /// @brief Hardware bit-packing format for RV32I instructions.
    enum class FormatType : std::uint8_t
    {
        R = 0, ///< Register-register ALU operations.
        I,     ///< Immediate ALU, loads, JALR, and system instructions.
        S,     ///< Memory store instructions.
        B,     ///< Conditional branch instructions.
        U,     ///< Upper immediate instructions (LUI, AUIPC).
        J      ///< Unconditional jump instruction (JAL).
    };

    /// @brief Expected assembly operand layout used by the parser for syntax validation.
    enum class SyntaxPattern : std::uint8_t
    {
        REG_REG_REG = 0, ///< rd, rs1, rs2 (e.g., add x1, x2, x3).
        REG_REG_IMM,     ///< rd, rs1, imm (e.g., addi x1, x2, 10).
        REG_REG_SHAMT,   ///< rd, rs1, shamt (e.g., slli x1, x2, 4).
        REG_MEM,         ///< rd, imm(rs1) (e.g., lw x1, 4(x2)).
        REG_MEM_STORE,   ///< rs2, imm(rs1) (e.g., sw x3, 8(x2)).
        REG_REG_LABEL,   ///< rs1, rs2, label (e.g., beq x1, x2, loop).
        REG_IMM,         ///< rd, imm (e.g., lui x1, 0x12345).
        REG_LABEL,       ///< rd, label (e.g., jal x1, func).
        NONE             ///< Zero operands (e.g., ecall, ebreak, fence).
    };

    /// @brief Static specification for a single RV32I instruction.
    struct InstructionSpec
    {
        std::string_view mnemonic = ""; ///< Lowercase instruction mnemonic.
        FormatType format{};            ///< Hardware bit-encoding format.
        SyntaxPattern syntax{};         ///< Expected assembly operand syntax.
        std::uint8_t opcode{};          ///< 7-bit base opcode field.
        std::uint8_t funct3{};          ///< 3-bit function selector (0 if unused).
        std::uint8_t funct7{};          ///< 7-bit function modifier or shift type (0 if unused).
    };

    /// @brief Looks up the static specification for an RV32I instruction mnemonic.
    /// @param mnemonic Instruction mnemonic to search for.
    /// @return Pointer to the matching InstructionSpec, or nullptr if unrecognized.
    [[nodiscard]] const InstructionSpec *lookup_instruction(std::string_view mnemonic) noexcept;
} // namespace noralite::assembler
