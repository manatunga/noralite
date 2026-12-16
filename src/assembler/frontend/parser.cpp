/// @file parser.cpp
/// @brief Implementation of the RV32I recursive-descent assembly parser.

#include <charconv>
#include <climits>
#include <format>
#include <utility>

#include "parser.hpp"

namespace noralite::assembler
{
    namespace
    {
        /// @brief Formats a token's text for readable diagnostic messages.
        /// @param token Token to format.
        /// @return Human-readable label for newlines/EOF, or the raw token lexeme.
        [[nodiscard]] constexpr std::string_view display_token(const Token &token) noexcept
        {
            switch (token.type)
            {
            case TokenType::NEWLINE:
                return "end of line";
            case TokenType::END_OF_FILE:
                return "end of file";
            default:
                return token.lexeme;
            }
        }
    } // namespace

    Parser::Parser(const TokenList &tokens, Diagnostics &diagnostics) noexcept
        : tokens_(tokens), diagnostics_(diagnostics) {}

    bool Parser::is_at_end() const noexcept
    {
        return peek().type == TokenType::END_OF_FILE;
    }

    const Token &Parser::peek() const noexcept
    {
        return tokens_[current_];
    }

    const Token &Parser::peek_next() const noexcept
    {
        return (current_ + 1 < tokens_.size()) ? tokens_[current_ + 1] : tokens_.back();
    }

    bool Parser::check(TokenType type) const noexcept
    {
        return !is_at_end() && peek().type == type;
    }

    const Token &Parser::advance() noexcept
    {
        const Token &token = peek();
        if (!is_at_end())
        {
            current_++;
        }

        return token;
    }

    bool Parser::match(TokenType type) noexcept
    {
        if (check(type))
        {
            advance();
            return true;
        }

        return false;
    }

    bool Parser::expect(TokenType type, std::string_view expected_desc, std::string_view hint)
    {
        if (!match(type))
        {
            diagnostics_.report({
                ErrorSeverity::ERROR,
                ErrorCode::PARSE_UNEXPECTED_TOKEN,
                peek().location,
                std::format("expected {}, found '{}'", expected_desc, display_token(peek())),
                std::string(hint),
            });
            return false;
        }

        return true;
    }

    void Parser::skip_to_next_line() noexcept
    {
        while (!is_at_end() && peek().type != TokenType::NEWLINE)
        {
            advance();
        }

        match(TokenType::NEWLINE);
    }

    std::optional<Register> Parser::parse_register_operand()
    {
        if (!check(TokenType::IDENTIFIER))
        {
            diagnostics_.report({
                ErrorSeverity::ERROR,
                ErrorCode::PARSE_UNEXPECTED_TOKEN,
                peek().location,
                std::format("expected register name, found '{}'", display_token(peek())),
                "provide a valid register such as 'x0'-'x31' or an ABI alias (e.g., 'zero', 'ra', 'sp')",
            });
            return std::nullopt;
        }

        const Token &reg_token = advance();
        const auto reg = parse_register(reg_token.lexeme);
        if (!reg)
        {
            diagnostics_.report({
                ErrorSeverity::ERROR,
                ErrorCode::PARSE_INVALID_OPERAND,
                reg_token.location,
                std::format("invalid register name '{}'", reg_token.lexeme),
                "valid registers are 'x0'-'x31' or standard ABI names (e.g., 'a0', 't0', 's0')",
            });
            return std::nullopt;
        }

        return *reg;
    }

    std::optional<std::int32_t> Parser::parse_immediate()
    {
        bool is_negative = false;
        if (match(TokenType::MINUS))
        {
            is_negative = true;
        }
        else
        {
            match(TokenType::PLUS);
        }

        if (!check(TokenType::INTEGER))
        {
            diagnostics_.report({
                ErrorSeverity::ERROR,
                ErrorCode::PARSE_UNEXPECTED_TOKEN,
                peek().location,
                std::format("expected integer literal, found '{}'", display_token(peek())),
                "provide a numeric immediate in decimal (10), hex (0x0A), or binary (0b1010)",
            });
            return std::nullopt;
        }

        const Token &num_token = advance();
        std::string_view digits = num_token.lexeme;

        int base = 10;
        if (digits.starts_with("0x") || digits.starts_with("0X"))
        {
            base = 16;
            digits.remove_prefix(2);
        }
        else if (digits.starts_with("0b") || digits.starts_with("0B"))
        {
            base = 2;
            digits.remove_prefix(2);
        }

        std::int64_t val = 0;
        auto [ptr, ec] = std::from_chars(digits.data(), digits.data() + digits.size(), val, base);

        if (is_negative)
        {
            val = -val;
        }

        if (ec != std::errc{} || val < INT32_MIN || val > INT32_MAX)
        {
            diagnostics_.report({
                ErrorSeverity::ERROR,
                ErrorCode::PARSE_INVALID_OPERAND,
                num_token.location,
                std::format("integer literal '{}' exceeds 32-bit range", num_token.lexeme),
                "immediate values must fit within a signed 32-bit integer (-2147483648 to 2147483647)",
            });
            return std::nullopt;
        }

        return static_cast<std::int32_t>(val);
    }

    bool Parser::parse_mem_operands(ParsedInstruction &inst)
    {
        const auto offset = parse_immediate();
        if (!offset)
        {
            return false;
        }
        inst.imm = *offset;

        if (!expect(TokenType::LPAREN, "'(' after memory offset", "memory operands must follow the syntax 'offset(base)' (e.g., '4(x2)')"))
        {
            return false;
        }

        const auto base_reg = parse_register_operand();
        if (!base_reg)
        {
            return false;
        }
        inst.rs1 = *base_reg;

        if (!expect(TokenType::RPAREN, "')' after base register", "close the base register with ')' (e.g., '4(x2)')"))
        {
            return false;
        }

        return true;
    }

    bool Parser::parse_operands(ParsedInstruction &inst)
    {
        switch (inst.spec->syntax)
        {
        case SyntaxPattern::NONE:
            return true;

        case SyntaxPattern::REG_IMM:
        {
            const auto rd = parse_register_operand();
            if (!rd)
            {
                return false;
            }
            inst.rd = *rd;

            if (!expect(TokenType::COMMA, "',' after operand", "separate instruction operands with commas (e.g., 'lui x5, 0x12345')"))
            {
                return false;
            }

            const auto imm = parse_immediate();
            if (!imm)
            {
                return false;
            }
            inst.imm = *imm;

            return true;
        }

        case SyntaxPattern::REG_LABEL:
        {
            const auto rd = parse_register_operand();
            if (!rd)
            {
                return false;
            }
            inst.rd = *rd;

            if (!expect(TokenType::COMMA, "',' after operand", "separate instruction operands with commas (e.g., 'jal x1, loop')"))
            {
                return false;
            }

            if (!check(TokenType::IDENTIFIER))
            {
                diagnostics_.report({
                    ErrorSeverity::ERROR,
                    ErrorCode::PARSE_UNEXPECTED_TOKEN,
                    peek().location,
                    std::format("expected target label identifier, found '{}'", display_token(peek())),
                    "provide a defined label name as the jump target (e.g., 'jal x1, loop')",
                });
                return false;
            }
            inst.target_label = advance().lexeme;

            return true;
        }

        case SyntaxPattern::REG_REG_REG:
        {
            const auto rd = parse_register_operand();
            if (!rd)
            {
                return false;
            }
            inst.rd = *rd;

            if (!expect(TokenType::COMMA, "',' after operand", "separate instruction operands with commas (e.g., 'add x1, x2, x3')"))
            {
                return false;
            }

            const auto rs1 = parse_register_operand();
            if (!rs1)
            {
                return false;
            }
            inst.rs1 = *rs1;

            if (!expect(TokenType::COMMA, "',' after operand", "separate instruction operands with commas (e.g., 'add x1, x2, x3')"))
            {
                return false;
            }

            const auto rs2 = parse_register_operand();
            if (!rs2)
            {
                return false;
            }
            inst.rs2 = *rs2;

            return true;
        }

        case SyntaxPattern::REG_REG_SHAMT:
        case SyntaxPattern::REG_REG_IMM:
        {
            const auto rd = parse_register_operand();
            if (!rd)
            {
                return false;
            }
            inst.rd = *rd;

            if (!expect(TokenType::COMMA, "',' after operand", "separate instruction operands with commas (e.g., 'addi x1, x2, 10')"))
            {
                return false;
            }

            const auto rs1 = parse_register_operand();
            if (!rs1)
            {
                return false;
            }
            inst.rs1 = *rs1;

            if (!expect(TokenType::COMMA, "',' after operand", "separate instruction operands with commas (e.g., 'addi x1, x2, 10')"))
            {
                return false;
            }

            const auto imm = parse_immediate();
            if (!imm)
            {
                return false;
            }
            inst.imm = *imm;

            return true;
        }

        case SyntaxPattern::REG_REG_LABEL:
        {
            const auto rs1 = parse_register_operand();
            if (!rs1)
            {
                return false;
            }
            inst.rs1 = *rs1;

            if (!expect(TokenType::COMMA, "',' after operand", "separate instruction operands with commas (e.g., 'beq x1, x2, loop')"))
            {
                return false;
            }

            const auto rs2 = parse_register_operand();
            if (!rs2)
            {
                return false;
            }
            inst.rs2 = *rs2;

            if (!expect(TokenType::COMMA, "',' after operand", "separate instruction operands with commas (e.g., 'beq x1, x2, loop')"))
            {
                return false;
            }

            if (!check(TokenType::IDENTIFIER))
            {
                diagnostics_.report({
                    ErrorSeverity::ERROR,
                    ErrorCode::PARSE_UNEXPECTED_TOKEN,
                    peek().location,
                    std::format("expected target label identifier, found '{}'", display_token(peek())),
                    "provide a defined label name as the branch target (e.g., 'beq x1, x2, loop')",
                });
                return false;
            }
            inst.target_label = advance().lexeme;

            return true;
        }

        case SyntaxPattern::REG_MEM:
        {
            const auto rd = parse_register_operand();
            if (!rd)
            {
                return false;
            }
            inst.rd = *rd;

            if (!expect(TokenType::COMMA, "',' after operand", "separate instruction operands with commas (e.g., 'lw x1, 4(x2)')"))
            {
                return false;
            }

            return parse_mem_operands(inst);
        }

        case SyntaxPattern::REG_MEM_STORE:
        {
            const auto rs2 = parse_register_operand();
            if (!rs2)
            {
                return false;
            }
            inst.rs2 = *rs2;

            if (!expect(TokenType::COMMA, "',' after operand", "separate instruction operands with commas (e.g., 'sw x3, 8(x2)')"))
            {
                return false;
            }

            return parse_mem_operands(inst);
        }

        default:
            return false;
        }
    }

    void Parser::parse_line()
    {
        ParsedInstruction inst{};
        if (check(TokenType::IDENTIFIER) && peek_next().type == TokenType::COLON)
        {
            const Token &label_token = advance();
            inst.label = label_token.lexeme;
            inst.location = label_token.location;

            advance();

            if (check(TokenType::NEWLINE) || is_at_end())
            {
                if (check(TokenType::NEWLINE))
                {
                    advance();
                }

                program_.push_back(inst);
                return;
            }
        }

        if (!check(TokenType::IDENTIFIER))
        {
            const Token &bad_token = peek();
            diagnostics_.report({
                ErrorSeverity::ERROR,
                ErrorCode::PARSE_UNEXPECTED_TOKEN,
                bad_token.location,
                std::format("expected instruction mnemonic or label, found '{}'", display_token(bad_token)),
                "lines must start with a label (e.g., 'loop:') or an RV32I instruction (e.g., 'addi')",
            });

            skip_to_next_line();
            return;
        }

        const Token &mnemonic_token = advance();
        const InstructionSpec *spec = lookup_instruction(mnemonic_token.lexeme);
        if (!spec)
        {
            diagnostics_.report({
                ErrorSeverity::ERROR,
                ErrorCode::PARSE_UNKNOWN_MNEMONIC,
                mnemonic_token.location,
                std::format("unknown instruction mnemonic '{}'", mnemonic_token.lexeme),
                "only base RV32I instructions are supported (e.g., 'add', 'addi', 'lw', 'beq')",
            });

            skip_to_next_line();
            return;
        }
        inst.spec = spec;
        inst.location = mnemonic_token.location;

        if (!parse_operands(inst))
        {
            skip_to_next_line();
            return;
        }

        if (!check(TokenType::NEWLINE) && !is_at_end())
        {
            const Token &trail_junk = advance();
            diagnostics_.report({
                ErrorSeverity::ERROR,
                ErrorCode::PARSE_UNEXPECTED_TOKEN,
                trail_junk.location,
                std::format("unexpected trailing token '{}' after operands", display_token(trail_junk)),
                "remove extra operands or start a comment with '#' or ';'",
            });

            skip_to_next_line();
            return;
        }

        advance();
        program_.push_back(inst);
    }

    ProgramIR Parser::parse(const TokenList &tokens, Diagnostics &diagnostics)
    {
        Parser parser(tokens, diagnostics);
        while (!parser.is_at_end())
        {
            if (parser.match(TokenType::NEWLINE))
            {
                continue;
            }

            parser.parse_line();
        }

        return std::move(parser.program_);
    }
} // namespace noralite::assembler
