/// @file test_end_to_end.cpp
/// @brief End-to-end golden machine-word tests for all 40 RV32I instructions and backend errors.

#include "backend/codegen.hpp"
#include "backend/symbol_table.hpp"
#include "diagnostics/diagnostics.hpp"
#include "frontend/lexer.hpp"
#include "frontend/parser.hpp"
#include "test_helpers.hpp"

namespace
{
    using namespace noralite::assembler;

    [[nodiscard]] MachineCode assemble_ok(std::string_view src)
    {
        Diagnostics diag;
        const TokenList tokens = Lexer::tokenize(src, diag);
        const ProgramIR ir = Parser::parse(tokens, diag);
        EXPECT_TRUE(!diag.has_error());

        const SymbolMap syms = resolve(ir, diag);
        const MachineCode code = CodeGen::generate(ir, syms, diag);
        EXPECT_TRUE(!diag.has_error());
        return code;
    }

    [[nodiscard]] Diagnostics assemble_err(std::string_view src)
    {
        Diagnostics diag;
        const TokenList tokens = Lexer::tokenize(src, diag);
        const ProgramIR ir = Parser::parse(tokens, diag);
        if (!diag.has_error())
        {
            const SymbolMap syms = resolve(ir, diag);
            (void)CodeGen::generate(ir, syms, diag);
        }
        EXPECT_TRUE(diag.has_error());
        return diag;
    }
} // namespace

int main()
{
    using namespace noralite::assembler;

    // 1. Golden 32-bit encodings for all 40 base RV32I instructions
    const std::string_view all_40_src =
        "start:\n"
        "add   x1, x2, x3\n"    // 0x00: 0x003100b3
        "sub   x1, x2, x3\n"    // 0x04: 0x403100b3
        "xor   x1, x2, x3\n"    // 0x08: 0x003140b3
        "or    x1, x2, x3\n"    // 0x0c: 0x003160b3
        "and   x1, x2, x3\n"    // 0x10: 0x003170b3
        "sll   x1, x2, x3\n"    // 0x14: 0x003110b3
        "srl   x1, x2, x3\n"    // 0x18: 0x003150b3
        "sra   x1, x2, x3\n"    // 0x1c: 0x403150b3
        "slt   x1, x2, x3\n"    // 0x20: 0x003120b3
        "sltu  x1, x2, x3\n"    // 0x24: 0x003130b3
        "addi  x1, x2, -1\n"    // 0x28: 0xfff10093
        "xori  x1, x2, 15\n"    // 0x2c: 0x00f14093
        "ori   x1, x2, 15\n"    // 0x30: 0x00f16093
        "andi  x1, x2, 15\n"    // 0x34: 0x00f17093
        "slli  x1, x2, 5\n"     // 0x38: 0x00511093
        "srli  x1, x2, 5\n"     // 0x3c: 0x00515093
        "srai  x1, x2, 5\n"     // 0x40: 0x40515093
        "slti  x1, x2, -1\n"    // 0x44: 0xfff12093
        "sltiu x1, x2, 1\n"     // 0x48: 0x00113093
        "lb    x1, 4(x2)\n"     // 0x4c: 0x00410083
        "lh    x1, 4(x2)\n"     // 0x50: 0x00411083
        "lw    x1, 4(x2)\n"     // 0x54: 0x00412083
        "lbu   x1, 4(x2)\n"     // 0x58: 0x00414083
        "lhu   x1, 4(x2)\n"     // 0x5c: 0x00415083
        "sb    x3, 8(x2)\n"     // 0x60: 0x00310423
        "sh    x3, 8(x2)\n"     // 0x64: 0x00311423
        "sw    x3, 8(x2)\n"     // 0x68: 0x00312423
        "beq   x1, x2, end\n"   // 0x6c -> 0xa0 (+52 bytes): 0x02208a63
        "bne   x1, x2, end\n"   // 0x70 -> 0xa0 (+48 bytes): 0x02209863
        "blt   x1, x2, end\n"   // 0x74 -> 0xa0 (+44 bytes): 0x0220c663
        "bge   x1, x2, end\n"   // 0x78 -> 0xa0 (+40 bytes): 0x0220d463
        "bltu  x1, x2, end\n"   // 0x7c -> 0xa0 (+36 bytes): 0x0220e263
        "bgeu  x1, x2, start\n" // 0x80 -> 0x00 (-128 bytes): 0xf820f0e3
        "jal   x1, start\n"     // 0x84 -> 0x00 (-132 bytes): 0xf7dff0ef
        "jalr  x1, 0(x2)\n"     // 0x88: 0x000100e7
        "lui   x1, 0x12345\n"   // 0x8c: 0x123450b7
        "auipc x1, 0x12345\n"   // 0x90: 0x12345097
        "ecall\n"               // 0x94: 0x00000073
        "ebreak\n"              // 0x98: 0x00100073
        "fence\n"               // 0x9c: 0x0ff0000f
        "end:\n";               // 0xa0

    const MachineCode code = assemble_ok(all_40_src);
    EXPECT_EQ(code.size(), 40u);

    EXPECT_HEX_EQ(code[0], 0x003100b3u);  // add
    EXPECT_HEX_EQ(code[1], 0x403100b3u);  // sub
    EXPECT_HEX_EQ(code[2], 0x003140b3u);  // xor
    EXPECT_HEX_EQ(code[3], 0x003160b3u);  // or
    EXPECT_HEX_EQ(code[4], 0x003170b3u);  // and
    EXPECT_HEX_EQ(code[5], 0x003110b3u);  // sll
    EXPECT_HEX_EQ(code[6], 0x003150b3u);  // srl
    EXPECT_HEX_EQ(code[7], 0x403150b3u);  // sra
    EXPECT_HEX_EQ(code[8], 0x003120b3u);  // slt
    EXPECT_HEX_EQ(code[9], 0x003130b3u);  // sltu
    EXPECT_HEX_EQ(code[10], 0xfff10093u); // addi
    EXPECT_HEX_EQ(code[11], 0x00f14093u); // xori
    EXPECT_HEX_EQ(code[12], 0x00f16093u); // ori
    EXPECT_HEX_EQ(code[13], 0x00f17093u); // andi
    EXPECT_HEX_EQ(code[14], 0x00511093u); // slli
    EXPECT_HEX_EQ(code[15], 0x00515093u); // srli
    EXPECT_HEX_EQ(code[16], 0x40515093u); // srai
    EXPECT_HEX_EQ(code[17], 0xfff12093u); // slti
    EXPECT_HEX_EQ(code[18], 0x00113093u); // sltiu
    EXPECT_HEX_EQ(code[19], 0x00410083u); // lb
    EXPECT_HEX_EQ(code[20], 0x00411083u); // lh
    EXPECT_HEX_EQ(code[21], 0x00412083u); // lw
    EXPECT_HEX_EQ(code[22], 0x00414083u); // lbu
    EXPECT_HEX_EQ(code[23], 0x00415083u); // lhu
    EXPECT_HEX_EQ(code[24], 0x00310423u); // sb
    EXPECT_HEX_EQ(code[25], 0x00311423u); // sh
    EXPECT_HEX_EQ(code[26], 0x00312423u); // sw
    EXPECT_HEX_EQ(code[27], 0x02208a63u); // beq (forward +52)
    EXPECT_HEX_EQ(code[28], 0x02209863u); // bne (forward +48)
    EXPECT_HEX_EQ(code[29], 0x0220c663u); // blt (forward +44)
    EXPECT_HEX_EQ(code[30], 0x0220d463u); // bge (forward +40)
    EXPECT_HEX_EQ(code[31], 0x0220e263u); // bltu (forward +36)
    EXPECT_HEX_EQ(code[32], 0xf820f0e3u); // bgeu (backward -128)
    EXPECT_HEX_EQ(code[33], 0xf7dff0efu); // jal (backward -132)
    EXPECT_HEX_EQ(code[34], 0x000100e7u); // jalr
    EXPECT_HEX_EQ(code[35], 0x123450b7u); // lui
    EXPECT_HEX_EQ(code[36], 0x12345097u); // auipc
    EXPECT_HEX_EQ(code[37], 0x00000073u); // ecall
    EXPECT_HEX_EQ(code[38], 0x00100073u); // ebreak
    EXPECT_HEX_EQ(code[39], 0x0ff0000fu); // fence

    // 2. Backend error checks
    {
        const auto d1 = assemble_err("loop:\nloop:\naddi x1, x0, 1\n");
        EXPECT_EQ(d1.entries()[0].code, ErrorCode::SYM_DUPLICATE_LABEL);

        const auto d2 = assemble_err("beq x1, x2, nonexistent\n");
        EXPECT_EQ(d2.entries()[0].code, ErrorCode::SYM_UNDEFINED_LABEL);

        const auto d3 = assemble_err("addi x1, x0, 2048\n");
        EXPECT_EQ(d3.entries()[0].code, ErrorCode::CODEGEN_IMM_OUT_OF_RANGE);

        const auto d4 = assemble_err("slli x1, x0, 32\n");
        EXPECT_EQ(d4.entries()[0].code, ErrorCode::CODEGEN_IMM_OUT_OF_RANGE);

        const auto d5 = assemble_err("lui x1, 0x100000\n");
        EXPECT_EQ(d5.entries()[0].code, ErrorCode::CODEGEN_IMM_OUT_OF_RANGE);
    }

    return 0;
}
