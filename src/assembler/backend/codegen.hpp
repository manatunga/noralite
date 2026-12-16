/// @file codegen.hpp
/// @brief Pass 2 RV32I machine code generator and bit-packer interface.

#pragma once

#include <cstdint>
#include <optional>
#include <vector>

#include "../diagnostics/diagnostics.hpp"
#include "../frontend/parser.hpp"
#include "symbol_table.hpp"

namespace noralite::assembler
{
    /// @brief Ordered sequence of encoded 32-bit RV32I machine words.
    using MachineCode = std::vector<std::uint32_t>;

    /// @brief Resolves label offsets, validates immediate ranges, and packs RV32I instructions.
    class CodeGen
    {
    public:
        /// @brief Encodes a validated program IR into 32-bit RV32I machine words.
        /// @param program Parsed instruction stream from the frontend parser.
        /// @param symbols Resolved label-to-byte-address map from Pass 1.
        /// @param diagnostics Shared diagnostic collector for undefined labels and range errors.
        /// @return Vector of packed 32-bit machine instructions.
        [[nodiscard]] static MachineCode generate(const ProgramIR &program, const SymbolMap &symbols, Diagnostics &diagnostics);

    private:
        /// @brief Constructs an internal code-generation pass over the given program and symbol map.
        /// @param program Parsed instruction stream.
        /// @param symbols Resolved symbol table.
        /// @param diagnostics Shared diagnostic collector.
        CodeGen(const ProgramIR &program, const SymbolMap &symbols, Diagnostics &diagnostics) noexcept;

        /// @brief Resolves an instruction's literal immediate or PC-relative label offset.
        /// @param inst Instruction whose immediate or target label should be resolved.
        /// @return Resolved signed 32-bit value, or std::nullopt on undefined/misaligned target.
        [[nodiscard]] std::optional<std::int32_t> resolve_immediate(const ParsedInstruction &inst);

        /// @brief Validates immediate bounds and bit-packs a single instruction at the current PC.
        /// @param inst Parsed instruction to encode.
        /// @return Packed 32-bit machine word, or std::nullopt if validation fails.
        [[nodiscard]] std::optional<std::uint32_t> encode_instruction(const ParsedInstruction &inst);

        const ProgramIR &program_; ///< Input parsed instruction list.
        const SymbolMap &symbols_; ///< Resolved label byte addresses.
        Diagnostics &diagnostics_; ///< Shared diagnostic collector.
        MachineCode code_{};       ///< Accumulated 32-bit machine words.
        std::uint32_t pc_ = 0;     ///< Current byte program counter during Pass 2.
    };
} // namespace noralite::assembler
