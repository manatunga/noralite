/// @file token.hpp
/// @brief Lexical token types and source location metadata for the RV32I assembler.
///
/// Defines the token categories and lightweight source-location structs shared
/// across the streaming lexer, parser, encoder, and diagnostic subsystems.

#pragma once

#include <cstdint>
#include <string_view>

namespace noralite::assembler
{
    /// @brief Lexical categories recognized by the RV32I assembly scanner.
    enum class TokenType : std::uint8_t
    {
        TokenInvalid = 0, ///< Unrecognized character or malformed literal
        TokenEOF,         ///< End of input source buffer
        TokenIdent,       ///< Instruction mnemonic, register name, or label
        TokenDir,         ///< Assembler directive (e.g., .text, .data, .word)
        TokenInt,         ///< Unsigned integer literal (dec, hex, bin)
        TokenString,      ///< Double-quoted string literal
        TokenChar,        ///< Single-quoted character literal
        TokenColon,       ///< Label delimiter (':')
        TokenComma,       ///< Operand separator (',')
        TokenLParen,      ///< Opening memory offset parenthesis ('(')
        TokenRParen,      ///< Closing memory offset parenthesis (')')
        TokenPercent,     ///< Relocation modifier prefix ('%', e.g. %hi, &lo)
        TokenPlus,        ///< Unary or binary plus operator ('+')
        TokenMinus,       ///< Unary minus / negative offset operator ('-')
        TokenNewline      ///< Statement terminator ('\n')
    };

    /// @brief 1-based source file coordinates for tokens and diagnostics.
    struct SourceLoc
    {
        std::uint32_t row = 1; ///< 1-based line number
        std::uint32_t col = 1; ///< 1-based column offset
    };

    /// @brief Lightweight, zero-copy representation of a scanned lexical unit.
    struct Token
    {
        std::string_view lexeme{};                ///< Slice pointing into the source buffer
        SourceLoc loc{};                          ///< Starting source location of the token
        TokenType type = TokenType::TokenInvalid; ///< Lexical category
    };

    /// @brief Converts a TokenType enumerator into a human-readable label.
    /// @param type The token category to format.
    /// @return Static uppercase string view naming the token category.
    [[nodiscard]] constexpr std::string_view to_string(TokenType type) noexcept
    {
        switch (type)
        {
        case TokenType::TokenInvalid:
            return "INVALID";
        case TokenType::TokenEOF:
            return "EOF";
        case TokenType::TokenIdent:
            return "IDENTIFIER";
        case TokenType::TokenDir:
            return "DIRECTIVE";
        case TokenType::TokenInt:
            return "INTEGER";
        case TokenType::TokenString:
            return "STRING";
        case TokenType::TokenChar:
            return "CHAR";
        case TokenType::TokenColon:
            return "COLON";
        case TokenType::TokenComma:
            return "COMMA";
        case TokenType::TokenLParen:
            return "LEFT PAREN";
        case TokenType::TokenRParen:
            return "RIGHT PAREN";
        case TokenType::TokenPercent:
            return "PERCENT";
        case TokenType::TokenPlus:
            return "PLUS";
        case TokenType::TokenMinus:
            return "MINUS";
        case TokenType::TokenNewline:
            return "NEWLINE";
        default:
            return "UNKNOWN";
        }
    }

} // namespace noralite::assembler
