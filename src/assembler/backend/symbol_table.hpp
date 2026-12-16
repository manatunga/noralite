/// @file symbol_table.hpp
/// @brief Pass 1 symbol table resolution mapping label definitions to byte addresses.

#pragma once

#include <cstdint>
#include <string_view>
#include <unordered_map>

#include "../diagnostics/diagnostics.hpp"
#include "../frontend/parser.hpp"

namespace noralite::assembler
{
    /// @brief Maps defined label names to their 32-bit byte addresses in instruction memory.
    using SymbolMap = std::unordered_map<std::string_view, std::uint32_t>;

    /// @brief Walks parsed instructions to assign byte addresses and record label definitions.
    /// @param program Parsed intermediate instruction list from Pass 0 (Parser).
    /// @param diagnostics Shared diagnostic collector for duplicate label errors.
    /// @return Map of label names to resolved byte addresses.
    [[nodiscard]] SymbolMap resolve(const ProgramIR &program, Diagnostics &diagnostics);
} // namespace noralite::assembler
