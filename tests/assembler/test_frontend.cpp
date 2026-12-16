/// @file test_frontend.cpp
/// @brief Unit tests for the batch lexer and LL(2) recursive-descent parser.

#include "diagnostics/diagnostics.hpp"
#include "frontend/lexer.hpp"
#include "frontend/parser.hpp"
#include "test_helpers.hpp"

int main()
{
    using namespace noralite::assembler;

    // 1. Valid multi-line program with comments, labels, hex/bin/negative immediates
    {
        Diagnostics diag;
        const std::string_view src =
            "# Header comment\n"
            "start:\n"
            "    addi x1, zero, -4   ; inline comment\n"
            "    ori  x2, x1, 0x1F\n"
            "    andi x3, x2, 0b1010\n"
            "    sw   x3, 8(sp)\n"
            "    beq  x1, x2, start\n";

        const TokenList tokens = Lexer::tokenize(src, diag);
        EXPECT_TRUE(!diag.has_error());

        const ProgramIR ir = Parser::parse(tokens, diag);
        EXPECT_TRUE(!diag.has_error());
        EXPECT_EQ(ir.size(), 6u);

        EXPECT_TRUE(ir[0].label.has_value());
        EXPECT_EQ(*ir[0].label, "start");
        EXPECT_TRUE(ir[0].spec == nullptr);

        EXPECT_EQ(ir[1].spec->mnemonic, "addi");
        EXPECT_EQ(ir[1].rd, 1);
        EXPECT_EQ(ir[1].rs1, 0);
        EXPECT_EQ(ir[1].imm, -4);

        EXPECT_EQ(ir[2].imm, 0x1F);
        EXPECT_EQ(ir[3].imm, 0b1010);

        EXPECT_EQ(ir[4].spec->mnemonic, "sw");
        EXPECT_EQ(ir[4].rs2, 3);
        EXPECT_EQ(ir[4].rs1, 2);
        EXPECT_EQ(ir[4].imm, 8);

        EXPECT_EQ(ir[5].spec->mnemonic, "beq");
        EXPECT_EQ(ir[5].rs1, 1);
        EXPECT_EQ(ir[5].rs2, 2);
        EXPECT_EQ(*ir[5].target_label, "start");
    }

    // 2. Lexer invalid tokens (malformed radix, trailing letters, illegal char)
    {
        Diagnostics diag;
        const std::string_view bad_src =
            "addi x1, x0, 0xZZ\n"
            "addi x1, x0, 123abc\n"
            "addi x1, x0, @\n";

        const TokenList tokens = Lexer::tokenize(bad_src, diag);
        EXPECT_TRUE(diag.has_error());
        EXPECT_EQ(diag.entries().size(), 3u);
        EXPECT_EQ(diag.entries()[0].code, ErrorCode::LEX_INVALID_NUMBER);
        EXPECT_EQ(diag.entries()[1].code, ErrorCode::LEX_INVALID_NUMBER);
        EXPECT_EQ(diag.entries()[2].code, ErrorCode::LEX_INVALID_CHAR);
    }

    // 3. Parser panic-mode error recovery across multiple broken lines
    {
        Diagnostics diag;
        const std::string_view bad_src =
            "mov x1, x2\n"
            "add x99, x1, x2\n"
            "lw x1, 4(x2\n"
            "addi x1, x0, 1\n";

        const TokenList tokens = Lexer::tokenize(bad_src, diag);
        const ProgramIR ir = Parser::parse(tokens, diag);
        EXPECT_TRUE(diag.has_error());
        EXPECT_EQ(diag.entries().size(), 3u);
        EXPECT_EQ(diag.entries()[0].code, ErrorCode::PARSE_UNKNOWN_MNEMONIC);
        EXPECT_EQ(diag.entries()[1].code, ErrorCode::PARSE_INVALID_OPERAND);
        EXPECT_EQ(diag.entries()[2].code, ErrorCode::PARSE_UNEXPECTED_TOKEN);
        // Line 4 still parsed cleanly after recovering from lines 1-3
        EXPECT_EQ(ir.size(), 1u);
        EXPECT_EQ(ir[0].spec->mnemonic, "addi");
    }

    return 0;
}
