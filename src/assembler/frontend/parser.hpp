/// @file parser.hpp
/// @brief Recursive-descent line parser transforming lexical tokens into validated RV32I IR.

#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string_view>
#include <vector>

#include "../diagnostics/diagnostics.hpp"
#include "../diagnostics/source_location.hpp"
#include "../isa/instructions.hpp"
#include "../isa/registers.hpp"
#include "token.hpp"

namespace noralite::assembler
{
    /// @brief Intermediate representation of a single parsed assembly line (label, instruction, or both).
    struct ParsedInstruction
    {
        std::optional<std::string_view> label = std::nullopt;        ///< Optional label defined on this line.
        std::optional<std::string_view> target_label = std::nullopt; ///< Target label for branch or jump operands.
        const InstructionSpec *spec = nullptr;                       ///< Matched ISA specification (nullptr if label-only).
        Location location{};                                         ///< Source location of the instruction or label.
        std::int32_t imm = 0;                                        ///< Parsed signed immediate or memory offset.
        Register rd = 0;                                             ///< Destination register index (0-31).
        Register rs1 = 0;                                            ///< First source or base register index (0-31).
        Register rs2 = 0;                                            ///< Second source register index (0-31).
    };

    /// @brief Ordered sequence of parsed assembly statements produced by the parser.
    using ProgramIR = std::vector<ParsedInstruction>;

    /// @brief Line-oriented parser that validates RV32I assembly grammar and operand shapes.
    class Parser
    {
    public:
        /// @brief Parses a token stream into validated intermediate instructions.
        /// @param tokens Token sequence produced by the lexer (terminated by END_OF_FILE).
        /// @param diagnostics Shared diagnostic collector for syntax and operand errors.
        /// @return Ordered list of parsed instructions and label definitions.
        [[nodiscard]] static ProgramIR parse(const TokenList &tokens, Diagnostics &diagnostics);

    private:
        /// @brief Constructs an internal parser cursor over the given token stream.
        /// @param tokens Input token sequence.
        /// @param diagnostics Shared diagnostic collector.
        Parser(const TokenList &tokens, Diagnostics &diagnostics) noexcept;

        /// @brief Checks whether the parser cursor has reached the END_OF_FILE token.
        /// @return True if at end of token stream, false otherwise.
        [[nodiscard]] bool is_at_end() const noexcept;

        /// @brief Returns the current unread token without advancing the cursor.
        /// @return Reference to the current token.
        [[nodiscard]] const Token &peek() const noexcept;

        /// @brief Returns the token immediately following the current cursor without advancing.
        /// @return Reference to the next token (or END_OF_FILE if at stream end).
        [[nodiscard]] const Token &peek_next() const noexcept;

        /// @brief Checks whether the current token matches the expected category.
        /// @param type Token category to test against.
        /// @return True if peek().type == type, false otherwise.
        [[nodiscard]] bool check(TokenType type) const noexcept;

        /// @brief Consumes and returns the current token, advancing the cursor if not at EOF.
        /// @return Reference to the consumed token.
        const Token &advance() noexcept;

        /// @brief Consumes the current token if it matches the given category.
        /// @param type Expected token category.
        /// @return True if matched and consumed, false otherwise.
        bool match(TokenType type) noexcept;

        /// @brief Consumes a required token or reports a diagnostic on mismatch.
        /// @param type Required token category.
        /// @param expected_desc Description on expected syntax for error messages.
        /// @param hint Actionable fix suggestion included in the diagnostic.
        /// @return True if the expected token was consumed, false otherwise.
        bool expect(TokenType type, std::string_view expected_desc, std::string_view hint);

        /// @brief Advances the cursor past the next NEWLINE (or to EOF) for error recovery.
        void skip_to_next_line() noexcept;

        /// @brief Parses and validates a register operand token into a 5-bit register index.
        /// @return Register index (0-31) if valid, or std::nullopt on error.
        [[nodiscard]] std::optional<Register> parse_register_operand();

        /// @brief Parses an optionally signed integer literal (decimal, hex, or binary).
        /// @return Signed 32-bit integer value if valid, or std::nullopt on syntax/overflow error.
        [[nodiscard]] std::optional<std::int32_t> parse_immediate();

        /// @brief Parses a memory addressing operand of the form imm(rs1).
        /// @param inst Instruction record to populate with imm and rs1.
        /// @return True if the memory operand was valid, false on error.
        bool parse_mem_operands(ParsedInstruction &inst);

        /// @brief Parses all operands required by inst.spec->syntax.
        /// @param inst Instruction record to populate with parsed operands.
        /// @return True if all operands matched the instruction syntax, false on error.
        bool parse_operands(ParsedInstruction &inst);

        /// @brief Parses a single assembly line (optional label, optional instruction, and newline).
        void parse_line();

        const TokenList &tokens_;  ///< Input token stream produced by the lexer.
        Diagnostics &diagnostics_; ///< Shared diagnostic collector.
        ProgramIR program_{};      ///< Accumulated output IR statements.
        std::size_t current_ = 0;  ///< Current unread token index in tokens_.
    };
} // namespace noralite::assembler
