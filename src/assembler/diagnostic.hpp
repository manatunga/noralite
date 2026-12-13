/// @file diagnostics.hpp
/// @brief Structured error codes and source-annotated diagnostic reporting.
///
/// Collects lexical, syntactic, symbol-resolution, and encoding errors across
/// all assembler stages and formats Rust/Clang-style source diagnostics.

#pragma once

#include <cstdint>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

#include "token.hpp"

namespace noralite::assembler
{
    /// @brief Stage-grouped error identifiers emitted during assembly.
    enum class ErrorCode : std::uint8_t
    {
        // Lexical errors (E100s)
        Lex_UnexpectedChar = 0, ///< Unrecognized character in source stream
        Lex_UnterminatedString, ///< String literal missing closing quote
        Lex_InvalidCharLiteral, ///< Empty or multi-character literal
        Lex_MalformedNumber,    ///< Invalid base prefix or digit sequence
        Lex_IntegerOverflow,    ///< Numeric literal exceeds 64-bit bounds

        // Syntactic / parser errors (E200s)
        Parse_UnexpectedToken = 10, ///< Token did not match expected grammar
        Parse_UnknownMnemonic,      ///< Unrecognized RV32I instruction mnemonic
        Parse_UnknownDirective,     ///< Unsupported assembler directive
        Parse_WrongOperandCount,    ///< Too few or too many operands supplied
        Parse_InvalidOperandType,   ///< Incompatible operand kind for instruction
        Parse_InvalidMemoryOperand, ///< Malformed offset(base) memory syntax

        // Symbol & register resolution errors (E300s)
        Symb_DuplicateLabel = 20, ///< Label defined more than once
        Symb_UndefinedLabel,      ///< Reference to an undeclared label
        Symb_UnknownRegister,     ///< Invalid register or ABI alias

        // Instruction encoding errors (E400s)
        Enc_ImmediateOutOfRange = 30, ///< Immediate exceeds bit-field capacity
        Enc_MisalignedBranchTarget    ///< Branch/jump target not 2-byte aligned
    };

    /// @brief Severity level attached to a diagnostic entry.
    enum class Severity : std::uint8_t
    {
        SeverityError = 0, ///< Fatal assembly error; prevents output generation
        SeverityWarning,   ///< Non-fatal suspicious construct
        SeverityInfo       ///< Informational note or suggestion
    };

    /// @brief Single diagnostic record with source location and highlight span.
    struct Diagnostic
    {
        std::string message{};                          ///< Primary diagnostic description
        std::string_view hint{};                        ///< Optional remediation hint
        SourceLoc loc{};                                ///< 1-based start coordinate
        std::uint32_t span_len = 1;                     ///< Highlight width in characters
        ErrorCode code = ErrorCode::Lex_UnexpectedChar; ///< Categorized error identifier
        Severity severity = Severity::SeverityError;    ///< Diagnostic severity
    };

    /// @brief Converts an ErrorCode enumerator into its short code ID (e.g., "E101").
    /// @param code The error code to format.
    /// @return Static string view representing the error ID.
    [[nodiscard]] constexpr std::string_view to_code_id(ErrorCode code) noexcept
    {
        switch (code)
        {
        case ErrorCode::Lex_UnexpectedChar:
            return "E101";
        case ErrorCode::Lex_UnterminatedString:
            return "E102";
        case ErrorCode::Lex_InvalidCharLiteral:
            return "E103";
        case ErrorCode::Lex_MalformedNumber:
            return "E104";
        case ErrorCode::Lex_IntegerOverflow:
            return "E105";
        case ErrorCode::Parse_UnexpectedToken:
            return "E201";
        case ErrorCode::Parse_UnknownMnemonic:
            return "E202";
        case ErrorCode::Parse_UnknownDirective:
            return "E203";
        case ErrorCode::Parse_WrongOperandCount:
            return "E204";
        case ErrorCode::Parse_InvalidOperandType:
            return "E205";
        case ErrorCode::Parse_InvalidMemoryOperand:
            return "E206";
        case ErrorCode::Symb_DuplicateLabel:
            return "E301";
        case ErrorCode::Symb_UndefinedLabel:
            return "E302";
        case ErrorCode::Symb_UnknownRegister:
            return "E303";
        case ErrorCode::Enc_ImmediateOutOfRange:
            return "E401";
        case ErrorCode::Enc_MisalignedBranchTarget:
            return "E402";
        default:
            return "E000";
        }
    }

    /// @brief Converts a Severity enumerator into a lowercase display label.
    /// @param severity The severity level to format.
    /// @return Static lowercase string view ("error", "warning", or "note").
    [[nodiscard]] constexpr std::string_view to_string(Severity severity) noexcept
    {
        switch (severity)
        {
        case Severity::SeverityError:
            return "error";
        case Severity::SeverityWarning:
            return "warning";
        case Severity::SeverityInfo:
            return "note";
        default:
            return "error";
        }
    }

    /// @brief Accumulates diagnostics across assembler passes and renders source snippets.
    class DiagnosticEngine
    {
    public:
        /// @brief Appends a diagnostic entry and updates error state.
        /// @param diag The diagnostic record to store.
        void report(Diagnostic diag);

        /// @brief Checks whether at least one error-severity diagnostic was recorded.
        /// @return True if any error was reported; false otherwise.
        [[nodiscard]] bool has_errors() const noexcept;

        /// @brief Provides read-only access to all recorded diagnostics.
        /// @return Const reference to the internal diagnostic vector.
        [[nodiscard]] const std::vector<Diagnostic> &entries() const noexcept;

        /// @brief Formats and writes all diagnostics with source context and carets.
        /// @param filename Display path of the source file being assembled.
        /// @param source Full source buffer used to extract offending lines.
        /// @param out Destination output stream (defaults to std::cerr).
        void render(
            std::string_view filename,
            std::string_view source,
            std::ostream &out = std::cerr) const;

    private:
        std::vector<Diagnostic> diagnostics_{}; ///< Collected diagnostics in emission order
        bool has_errors_ = false;               ///< Tracks whether any fatal error occurred
    };

} // namespace noralite::assembler
