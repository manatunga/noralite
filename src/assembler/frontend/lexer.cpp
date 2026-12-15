/// @file lexer.cpp
/// @brief Implementation of the RV32I assembly lexical scanner.

#include <format>
#include <utility>

#include "lexer.hpp"

namespace noralite::assembler
{
    namespace
    {
        /// @brief Checks whether a character can start or continue an identifier.
        /// @param c Character to inspect.
        /// @return True for ASCII letters ('a'-'z', 'A'-'Z') or underscore ('_').
        constexpr bool is_alpha(char c) noexcept
        {
            return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c == '_');
        }

        /// @brief Checks whether a character is an ASCII decimal digit.
        /// @param c Character to inspect.
        /// @return True for '0'-'9'.
        constexpr bool is_digit(char c) noexcept
        {
            return (c >= '0' && c <= '9');
        }

        /// @brief Checks whether a character is alphanumeric or an underscore.
        /// @param c Character to inspect.
        /// @return True if is_alpha(c) or is_digit(c).
        constexpr bool is_alnum(char c) noexcept
        {
            return is_alpha(c) || is_digit(c);
        }

        /// @brief Checks whether a character is a valid hexadecimal digit.
        /// @param c Character to inspect.
        /// @return True for '0'-'9', 'a'-'f', or 'A'-'F'.
        constexpr bool is_hex_digit(char c) noexcept
        {
            return is_digit(c) || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F');
        }

        /// @brief Checks whether a character is a valid binary digit.
        /// @param c Character to inspect.
        /// @return True for '0' or '1'.
        constexpr bool is_bin_digit(char c) noexcept
        {
            return (c == '0' || c == '1');
        }
    } // namespace

    Lexer::Lexer(std::string_view source, Diagnostics &diagnostics) noexcept
        : source_(source), diagnostics_(diagnostics) {}

    bool Lexer::is_at_end() const noexcept
    {
        return current_ >= source_.size();
    }

    char Lexer::peek() const noexcept
    {
        return is_at_end() ? '\0' : source_[current_];
    }

    char Lexer::peek_next() const noexcept
    {
        return (current_ + 1 >= source_.size()) ? '\0' : source_[current_ + 1];
    }

    char Lexer::advance() noexcept
    {
        const char c = source_[current_++];
        if (c == '\n')
        {
            row_++;
            col_ = 1;
        }
        else
        {
            col_++;
        }

        return c;
    }

    void Lexer::add_token(TokenType type)
    {
        const std::size_t len = current_ - start_;
        token_start_loc_.length = static_cast<std::uint32_t>(len);
        tokens_.push_back({source_.substr(start_, len), token_start_loc_, type});
    }

    void Lexer::skip_comment() noexcept
    {
        while (!is_at_end() && peek() != '\n')
        {
            advance();
        }
    }

    void Lexer::scan_identifier()
    {
        while (!is_at_end() && is_alnum(peek()))
        {
            advance();
        }

        add_token(TokenType::IDENTIFIER);
    }

    void Lexer::scan_integer()
    {
        if (source_[start_] == '0' && (peek() == 'x' || peek() == 'X' || peek() == 'b' || peek() == 'B'))
        {
            const char prefix = advance();
            const bool is_hex = (prefix == 'x' || prefix == 'X');
            const auto is_valid_radix_digit = is_hex ? is_hex_digit : is_bin_digit;

            if (!is_valid_radix_digit(peek()))
            {
                while (!is_at_end() && is_alnum(peek()))
                {
                    advance();
                }

                const std::size_t len = current_ - start_;
                token_start_loc_.length = static_cast<std::uint32_t>(len);

                const std::string_view valid_digits = is_hex ? "0-9, a-f" : "0 or 1";
                const std::string_view integer_type = is_hex ? "hexadecimal" : "binary";

                diagnostics_.report({
                    ErrorSeverity::ERROR,
                    ErrorCode::LEX_INVALID_NUMBER,
                    token_start_loc_,
                    std::format("expected digits after '0{}'", prefix),
                    std::format("provide {} digits ({}) after '0{}'", integer_type, valid_digits, prefix),
                });
                return;
            }

            while (!is_at_end() && is_valid_radix_digit(peek()))
            {
                advance();
            }
        }
        else
        {
            while (!is_at_end() && is_digit(peek()))
            {
                advance();
            }
        }

        if (!is_at_end() && is_alnum(peek()))
        {
            while (!is_at_end() && is_alnum(peek()))
            {
                advance();
            }

            const std::size_t len = current_ - start_;
            const std::string_view bad_lexeme = source_.substr(start_, len);
            token_start_loc_.length = static_cast<std::uint32_t>(len);

            diagnostics_.report({
                ErrorSeverity::ERROR,
                ErrorCode::LEX_INVALID_NUMBER,
                token_start_loc_,
                std::format("invalid integer literal '{}'", bad_lexeme),
                "integer literals must use decimal (42), hex (0x2A), or binary (0b101010) digits",
            });
            return;
        }

        add_token(TokenType::INTEGER);
    }

    void Lexer::scan_token()
    {
        start_ = current_;
        token_start_loc_ = {row_, col_, 1};

        const char c = advance();
        switch (c)
        {
        case ' ':
        case '\t':
        case '\r':
            break;
        case '\n':
            add_token(TokenType::NEWLINE);
            break;
        case '#':
        case ';':
            skip_comment();
            break;
        case '+':
            add_token(TokenType::PLUS);
            break;
        case '-':
            add_token(TokenType::MINUS);
            break;
        case '(':
            add_token(TokenType::LPAREN);
            break;
        case ')':
            add_token(TokenType::RPAREN);
            break;
        case ',':
            add_token(TokenType::COMMA);
            break;
        case ':':
            add_token(TokenType::COLON);
            break;
        default:
            if (is_digit(c))
            {
                scan_integer();
            }
            else if (is_alpha(c))
            {
                scan_identifier();
            }
            else
            {
                const std::size_t len = current_ - start_;
                token_start_loc_.length = static_cast<std::uint32_t>(len);

                diagnostics_.report({
                    ErrorSeverity::ERROR,
                    ErrorCode::LEX_INVALID_CHAR,
                    token_start_loc_,
                    std::format("unexpected character '{}'", c),
                    "remove invalid character; comments start with '#' or ';'",
                });
            }
            break;
        }
    }

    TokenList Lexer::tokenize(std::string_view source, Diagnostics &diagnostics)
    {
        Lexer lexer(source, diagnostics);
        while (!lexer.is_at_end())
        {
            lexer.scan_token();
        }

        lexer.tokens_.push_back(Token{"", Location{lexer.row_, lexer.col_, 1}, TokenType::END_OF_FILE});

        return std::move(lexer.tokens_);
    }

} // namespace noralite::assembler
