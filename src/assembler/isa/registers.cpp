/// @file registers.cpp
/// @brief Implementation of RV32I hardware and ABI register lookup utilities.

#include <algorithm>
#include <array>
#include <charconv>
#include <cstdint>
#include <optional>
#include <string_view>
#include <utility>

#include "registers.hpp"

namespace noralite::assembler
{
    namespace
    {
        /// @brief Maps an ABI register alias string to its 5-bit register index.
        using RegisterEntry = std::pair<std::string_view, std::uint8_t>;

        /// @brief Static lookup table of all standard RISC-V ABI register aliases.
        constexpr std::array<RegisterEntry, 33> RegisterABI{{
            {"zero", 0},
            {"ra", 1},
            {"sp", 2},
            {"gp", 3},
            {"tp", 4},
            {"t0", 5},
            {"t1", 6},
            {"t2", 7},
            {"s0", 8},
            {"fp", 8},
            {"s1", 9},
            {"a0", 10},
            {"a1", 11},
            {"a2", 12},
            {"a3", 13},
            {"a4", 14},
            {"a5", 15},
            {"a6", 16},
            {"a7", 17},
            {"s2", 18},
            {"s3", 19},
            {"s4", 20},
            {"s5", 21},
            {"s6", 22},
            {"s7", 23},
            {"s8", 24},
            {"s9", 25},
            {"s10", 26},
            {"s11", 27},
            {"t3", 28},
            {"t4", 29},
            {"t5", 30},
            {"t6", 31},
        }};

        /// @brief Parses a raw x-register identifier (x0-x31, case-insensitive prefix).
        /// @param name Register identifier string to validate and parse.
        /// @return Register index (0-31) if valid, or std::nullopt otherwise.
        [[nodiscard]] std::optional<Register> parse_x_register(std::string_view name) noexcept
        {
            if (name.size() < 2 || (name.front() != 'x' && name.front() != 'X'))
            {
                return std::nullopt;
            }

            name.remove_prefix(1);

            if (name[0] == '0' && name.size() > 1)
            {
                return std::nullopt;
            }

            std::uint8_t reg_num{};
            auto [ptr, ec] = std::from_chars(name.data(), name.data() + name.size(), reg_num);
            if (ec != std::errc{} || ptr != name.data() + name.size() || reg_num > 31)
            {
                return std::nullopt;
            }

            return static_cast<Register>(reg_num);
        }
    } // namespace

    std::optional<Register> parse_register(std::string_view name) noexcept
    {
        std::optional<Register> x_reg = parse_x_register(name);
        if (x_reg)
        {
            return x_reg;
        }

        const auto reg_abi = std::ranges::find(RegisterABI, name, &RegisterEntry::first);
        if (reg_abi != RegisterABI.end())
        {
            return reg_abi->second;
        }

        return std::nullopt;
    }

    std::string_view register_to_abi(Register reg) noexcept
    {
        const auto reg_num = std::ranges::find(RegisterABI, reg, &RegisterEntry::second);
        if (reg_num != RegisterABI.end())
        {
            return reg_num->first;
        }

        return "unknown";
    }
} // namespace noralite::assembler
