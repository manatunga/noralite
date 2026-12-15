/// @file source_location.hpp
/// @brief Source code coordinate tracking for tokens and diagnostics.

#pragma once

#include <cstdint>

namespace noralite::assembler
{
    /// @brief Represents a 1-based line and column position in a source file.
    struct Location
    {
        std::uint32_t row = 1;    ///< 1-based line number.
        std::uint32_t col = 1;    ///< 1-based column offset.
        std::uint32_t length = 1; ///< Character span length.
    };
} // namespace noralite::assembler
