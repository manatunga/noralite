/// @file registers.hpp
/// @brief RV32I hardware and ABI register definitions and parsing utilities.

#pragma once

#include <cstdint>
#include <optional>
#include <string_view>

namespace noralite::assembler
{
    /// @brief 5-bit RV32I register index (0 through 31).
    using Register = std::uint8_t;

    /// @brief Parses a hardware register name (x0-x31) or ABI alias (e.g., zero, ra, sp).
    /// @param name Register identifier string to parse.
    /// @return Register index (0-31) if valid, or std::nullopt otherwise.
    [[nodiscard]] std::optional<Register> parse_register(std::string_view name) noexcept;

    /// @brief Converts a register index (0-31) into its primary RISC-V ABI name.
    /// @param reg Register index to convert.
    /// @return Primary ABI name (e.g., "zero", "s0"), or "unknown" if out of range.
    [[nodiscard]] std::string_view register_to_abi(Register reg) noexcept;
} // namespace noralite::assembler
