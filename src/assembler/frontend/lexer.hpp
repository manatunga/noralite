/// @file lexer.hpp
/// @brief Lexical scanner interface for tokenizing RV32I assembly source text.

#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>

#include "../diagnostics/diagnostics.hpp"
#include "../diagnostics/source_location.hpp"
#include "token.hpp"

namespace noralite::assembler
{
    /// @brief Stateless-interface scanner that converts assembly source text into tokens.
    class Lexer
    {
    public:
        /// @brief Tokenizes an entire RV32I assembly source buffer.
        /// @param source Full assembly source text to scan.
        /// @param diagnostics Shared diagnostic collector for lexical errors.
        /// @return Ordered list of lexical tokens ending with END_OF_FILE.
        [[nodiscard]] static TokenList tokenize(std::string_view source, Diagnostics &diagnostics);

    private:
        /// @brief Constructs an internal lexer cursor over the given source text.
        /// @param source Assembly source buffer to scan.
        /// @param diagnostics Shared diagnostic collector.
        Lexer(std::string_view source, Diagnostics &diagnostics) noexcept;

        /// @brief Checks whether the scanner cursor has reached the end of source.
        /// @return True if no unread characters remain, false otherwise.
        [[nodiscard]] bool is_at_end() const noexcept;

        /// @brief Returns the current unread character without advancing the cursor.
        /// @return Current character, or '\0' if at end of input.
        [[nodiscard]] char peek() const noexcept;

        /// @brief Returns the character immediately following the current cursor without advancing.
        /// @return Next character, or '\0' if at or past end of input.
        [[nodiscard]] char peek_next() const noexcept;

        /// @brief Consumes and returns the current character, updating row and column counters.
        /// @return Consumed character.
        char advance() noexcept;

        /// @brief Skips characters from a comment delimiter until the end of the line.
        void skip_comment() noexcept;

        /// @brief Scans an identifier token (mnemonic, register, or label name).
        void scan_identifier();

        /// @brief Scans a decimal, hexadecimal (0x), or binary (0b) integer literal.
        void scan_integer();

        /// @brief Scans and emits the next single token at the current cursor position.
        void scan_token();

        /// @brief Appends a token spanning from start_ to current_ to the token list.
        /// @param type Lexical category of the token to emit.
        void add_token(TokenType type);

        std::string_view source_ = ""; ///< Full source text being scanned.
        Diagnostics &diagnostics_;     ///< Shared diagnostic collector.
        TokenList tokens_{};           ///< Accumulated output token buffer.
        std::size_t start_ = 0;        ///< Starting byte offset of the current token.
        std::size_t current_ = 0;      ///< Current unread byte offset in source_.
        std::uint32_t row_ = 1;        ///< Current 1-based line number.
        std::uint32_t col_ = 1;        ///< Current 1-based column number.
        Location token_start_loc_{};   ///< Source location recorded at the start of a token.
    };
} // namespace noralite::assembler
