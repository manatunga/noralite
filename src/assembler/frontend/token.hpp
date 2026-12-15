/// @file token.hpp
/// @brief Lexical token types, structures, and formatting helpers for RV32I assembly.

#pragma once

#include <cstdint>
#include <string_view>
#include <vector>

#include "../diagnostics/source_location.hpp"

namespace noralite::assembler
{
    /// @brief Categories of lexical tokens recognized by the assembler lexer.
    enum class TokenType : std::uint8_t
    {
        INVALID = 0, ///< Unrecognized or malformed token.
        IDENTIFIER,  ///< Word token representing a mnemonic, register, or label.
        INTEGER,     ///< Numeric literal (decimal, hexadecimal, or binary).
        PLUS,        ///< '+' operator.
        MINUS,       ///< '-' operator.
        LPAREN,      ///< '(' delimiter for memory offset operands.
        RPAREN,      ///< ')' delimiter for memory offset operands.
        COMMA,       ///< ',' operand separator.
        COLON,       ///< ':' label declaration terminator.
        NEWLINE,     ///< End-of-line delimiter ('\n').
        END_OF_FILE  ///< End-of-input sentinel token.
    };

    /// @brief Converts a TokenType enum into its uppercase symbolic name.
    /// @param type Token category to convert.
    /// @return Symbolic name string view (e.g., "IDENTIFIER", "COMMA").
    [[nodiscard]] constexpr std::string_view type_to_string(TokenType type) noexcept
    {
        switch (type)
        {
        case TokenType::INVALID:
            return "INVALID";
        case TokenType::IDENTIFIER:
            return "IDENTIFIER";
        case TokenType::INTEGER:
            return "INTEGER";
        case TokenType::PLUS:
            return "PLUS";
        case TokenType::MINUS:
            return "MINUS";
        case TokenType::LPAREN:
            return "LPAREN";
        case TokenType::RPAREN:
            return "RPAREN";
        case TokenType::COMMA:
            return "COMMA";
        case TokenType::COLON:
            return "COLON";
        case TokenType::NEWLINE:
            return "NEWLINE";
        case TokenType::END_OF_FILE:
            return "END_OF_FILE";
        default:
            return "UNKNOWN";
        }
    }

    /// @brief Returns the literal punctuation character for punctuation token types.
    /// @param type Punctuation token category.
    /// @return Single-character punctuation string view, or "UNKNOWN" if non-punctuation.
    [[nodiscard]] constexpr std::string_view type_to_punc(TokenType type) noexcept
    {
        switch (type)
        {
        case TokenType::PLUS:
            return "+";
        case TokenType::MINUS:
            return "-";
        case TokenType::LPAREN:
            return "(";
        case TokenType::RPAREN:
            return ")";
        case TokenType::COMMA:
            return ",";
        case TokenType::COLON:
            return ":";
        default:
            return "UNKNOWN";
        }
    }

    /// @brief Represents a single lexical token sliced from the source text.
    struct Token
    {
        std::string_view lexeme = "";        ///< Zero-copy view of the token text in source.
        Location location{};                 ///< 1-based source position and span length.
        TokenType type = TokenType::INVALID; ///< Lexical category of the token.
    };

    /// @brief Ordered sequence of tokens produced by the lexer.
    using TokenList = std::vector<Token>;
} // namespace noralite::assembler
