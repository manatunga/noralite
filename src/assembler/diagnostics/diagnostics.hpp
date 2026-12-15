/// @file diagnostics.hpp
/// @brief Error, warning, and note reporting structures for the assembler pipeline.

#pragma once

#include <cstdint>
#include <iostream>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "source_location.hpp"

namespace noralite::assembler
{
    /// @brief Severity level of an assembler diagnostic.
    enum class ErrorSeverity : std::uint8_t
    {
        ERROR = 0, ///< Fatal issue preventing valid code generation.
        WARNING,   ///< Non-fatal suspicious construct.
        NOTE       ///< Supplemental context attached to another diagnostic.
    };

    /// @brief Converts an ErrorSeverity enum into a lowercase display label.
    /// @param severity The severity level to convert.
    /// @return Human-readable string view ("error", "warning", or "note").
    [[nodiscard]] constexpr std::string_view severity_to_string(ErrorSeverity severity) noexcept
    {
        switch (severity)
        {
        case ErrorSeverity::ERROR:
            return "error";
        case ErrorSeverity::WARNING:
            return "warning";
        case ErrorSeverity::NOTE:
            return "note";
        default:
            return "error";
        }
    }

    /// @brief Categorized diagnostic codes grouped by assembler stage.
    enum class ErrorCode : std::uint8_t
    {
        LEX_INVALID_CHAR = 0, ///< Unrecognized character in input stream.
        LEX_INVALID_NUMBER,   ///< Malformed integer or radix literal.

        PARSE_UNEXPECTED_TOKEN = 10, ///< Token violated expected line grammar.
        PARSE_UNKNOWN_MNEMONIC,      ///< Mnemonic not found in RV32I specification.
        PARSE_INVALID_OPERAND,       ///< Operand type or syntax mismatch for instruction.

        SYM_DUPLICATE_LABEL = 20, ///< Label defined more than once.
        SYM_UNDEFINED_LABEL,      ///< Referenced branch/jump label was never defined.

        CODEGEN_IMM_OUT_OF_RANGE = 30, ///< Immediate value exceeds bitfield limits.
        CODEGEN_MISALIGNED_TARGET      ///< Branch or jump target is not 2-byte aligned.
    };

    /// @brief Represents a single diagnostic message tied to a source location.
    struct Diagnostic
    {
        ErrorSeverity severity = ErrorSeverity::ERROR;  ///< Diagnostic severity level.
        ErrorCode code = ErrorCode::LEX_INVALID_CHAR;   ///< Stage-specific error category.
        Location location{};                            ///< Source coordinate of the issue.
        std::string message = "";                       ///< Primary diagnostic description.
        std::optional<std::string> hint = std::nullopt; ///< Optional fix suggestion.
    };

    /// @brief Collects and formats diagnostics across all assembler stages.
    class Diagnostics
    {
    public:
        /// @brief Records a new diagnostic and updates the error state if severe.
        /// @param diagnostic The diagnostic entry to store.
        void report(Diagnostic diagnostic);

        /// @brief Checks whether at least one ERROR-level diagnostic was recorded.
        /// @return True if any error occurred, false otherwise.
        [[nodiscard]] bool has_error() const noexcept;

        /// @brief Returns read-only access to all recorded diagnostics.
        /// @return Constant reference to the internal diagnostic list.
        [[nodiscard]] const std::vector<Diagnostic> &entries() const noexcept;

        /// @brief Formats and writes all recorded diagnostics with source line context.
        /// @param filename Name or path of the source file being assembled.
        /// @param source Full source text used to extract offending lines.
        /// @param out Output stream to write formatted diagnostics to.
        void render(
            std::string_view filename,
            std::string_view source,
            std::ostream &out = std::cerr) const;

    private:
        std::vector<Diagnostic> diagnostics_{}; ///< Accumulated diagnostic entries.
        bool has_errors_ = false;               ///< Cached flag indicating any ERROR entry.
    };

} // namespace noralite::assembler
