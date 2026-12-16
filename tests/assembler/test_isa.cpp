/// @file test_isa.cpp
/// @brief Unit tests for RV32I register parsing and static instruction specification lookup.

#include <array>
#include <string_view>

#include "isa/instructions.hpp"
#include "isa/registers.hpp"
#include "test_helpers.hpp"

int main()
{
    using namespace noralite::assembler;

    // 1. Hardware registers x0..x31 (case-insensitive prefix)
    for (std::uint8_t i = 0; i < 32; ++i)
    {
        const auto lower = parse_register("x" + std::to_string(i));
        const auto upper = parse_register("X" + std::to_string(i));
        EXPECT_TRUE(lower.has_value());
        EXPECT_TRUE(upper.has_value());
        EXPECT_EQ(*lower, i);
        EXPECT_EQ(*upper, i);
    }

    // 2. ABI aliases & reverse lookup
    EXPECT_EQ(*parse_register("zero"), 0);
    EXPECT_EQ(*parse_register("ra"), 1);
    EXPECT_EQ(*parse_register("sp"), 2);
    EXPECT_EQ(*parse_register("gp"), 3);
    EXPECT_EQ(*parse_register("tp"), 4);
    EXPECT_EQ(*parse_register("s0"), 8);
    EXPECT_EQ(*parse_register("fp"), 8);
    EXPECT_EQ(*parse_register("a0"), 10);
    EXPECT_EQ(*parse_register("t6"), 31);

    EXPECT_EQ(register_to_abi(0), "zero");
    EXPECT_EQ(register_to_abi(8), "s0");
    EXPECT_EQ(register_to_abi(31), "t6");
    EXPECT_EQ(register_to_abi(32), "unknown");

    // 3. Invalid register names
    EXPECT_TRUE(!parse_register("").has_value());
    EXPECT_TRUE(!parse_register("x").has_value());
    EXPECT_TRUE(!parse_register("x01").has_value());
    EXPECT_TRUE(!parse_register("x32").has_value());
    EXPECT_TRUE(!parse_register("x1a").has_value());
    EXPECT_TRUE(!parse_register("rax").has_value());

    // 4. All 40 RV32I instructions exist in lookup table
    constexpr std::array<std::string_view, 40> ALL_MNEMONICS{{
        "add",
        "sub",
        "xor",
        "or",
        "and",
        "sll",
        "srl",
        "sra",
        "slt",
        "sltu",
        "addi",
        "xori",
        "ori",
        "andi",
        "slli",
        "srli",
        "srai",
        "slti",
        "sltiu",
        "lb",
        "lh",
        "lw",
        "lbu",
        "lhu",
        "sb",
        "sh",
        "sw",
        "beq",
        "bne",
        "blt",
        "bge",
        "bltu",
        "bgeu",
        "jal",
        "jalr",
        "lui",
        "auipc",
        "ecall",
        "ebreak",
        "fence",
    }};

    for (const auto mnemonic : ALL_MNEMONICS)
    {
        const auto *spec = lookup_instruction(mnemonic);
        EXPECT_TRUE(spec != nullptr);
        EXPECT_EQ(spec->mnemonic, mnemonic);
    }

    EXPECT_TRUE(lookup_instruction("mov") == nullptr);
    EXPECT_TRUE(lookup_instruction("mul") == nullptr);

    return 0;
}
