#include <algorithm>
#include <array>

#include "instructions.hpp"

namespace noralite::assembler
{
    namespace
    {
        constexpr std::array<InstructionSpec, 40> RV32I_INSTRUCTIONS{{
            {"add", FormatType::R, SyntaxPattern::REG_REG_REG, 0b0110011, 0b000, 0b0000000},
            {"sub", FormatType::R, SyntaxPattern::REG_REG_REG, 0b0110011, 0b000, 0b0100000},
            {"xor", FormatType::R, SyntaxPattern::REG_REG_REG, 0b0110011, 0b100, 0b0000000},
            {"or", FormatType::R, SyntaxPattern::REG_REG_REG, 0b0110011, 0b110, 0b0000000},
            {"and", FormatType::R, SyntaxPattern::REG_REG_REG, 0b0110011, 0b111, 0b0000000},
            {"sll", FormatType::R, SyntaxPattern::REG_REG_REG, 0b0110011, 0b001, 0b0000000},
            {"srl", FormatType::R, SyntaxPattern::REG_REG_REG, 0b0110011, 0b101, 0b0000000},
            {"sra", FormatType::R, SyntaxPattern::REG_REG_REG, 0b0110011, 0b101, 0b0100000},
            {"slt", FormatType::R, SyntaxPattern::REG_REG_REG, 0b0110011, 0b010, 0b0000000},
            {"sltu", FormatType::R, SyntaxPattern::REG_REG_REG, 0b0110011, 0b011, 0b0000000},
            {"addi", FormatType::I, SyntaxPattern::REG_REG_IMM, 0b0010011, 0b000, 0b0000000},
            {"xori", FormatType::I, SyntaxPattern::REG_REG_IMM, 0b0010011, 0b100, 0b0000000},
            {"ori", FormatType::I, SyntaxPattern::REG_REG_IMM, 0b0010011, 0b110, 0b0000000},
            {"andi", FormatType::I, SyntaxPattern::REG_REG_IMM, 0b0010011, 0b111, 0b0000000},
            {"slli", FormatType::I, SyntaxPattern::REG_REG_SHAMT, 0b0010011, 0b001, 0b0000000},
            {"srli", FormatType::I, SyntaxPattern::REG_REG_SHAMT, 0b0010011, 0b101, 0b0000000},
            {"srai", FormatType::I, SyntaxPattern::REG_REG_SHAMT, 0b0010011, 0b101, 0b0100000},
            {"slti", FormatType::I, SyntaxPattern::REG_REG_IMM, 0b0010011, 0b010, 0b0000000},
            {"sltiu", FormatType::I, SyntaxPattern::REG_REG_IMM, 0b0010011, 0b011, 0b0000000},
            {"lb", FormatType::I, SyntaxPattern::REG_MEM, 0b0000011, 0b000, 0b0000000},
            {"lh", FormatType::I, SyntaxPattern::REG_MEM, 0b0000011, 0b001, 0b0000000},
            {"lw", FormatType::I, SyntaxPattern::REG_MEM, 0b0000011, 0b010, 0b0000000},
            {"lbu", FormatType::I, SyntaxPattern::REG_MEM, 0b0000011, 0b100, 0b0000000},
            {"lhu", FormatType::I, SyntaxPattern::REG_MEM, 0b0000011, 0b101, 0b0000000},
            {"sb", FormatType::S, SyntaxPattern::REG_MEM_STORE, 0b0100011, 0b000, 0b0000000},
            {"sh", FormatType::S, SyntaxPattern::REG_MEM_STORE, 0b0100011, 0b001, 0b0000000},
            {"sw", FormatType::S, SyntaxPattern::REG_MEM_STORE, 0b0100011, 0b010, 0b0000000},
            {"beq", FormatType::B, SyntaxPattern::REG_REG_LABEL, 0b1100011, 0b000, 0b0000000},
            {"bne", FormatType::B, SyntaxPattern::REG_REG_LABEL, 0b1100011, 0b001, 0b0000000},
            {"blt", FormatType::B, SyntaxPattern::REG_REG_LABEL, 0b1100011, 0b100, 0b0000000},
            {"bge", FormatType::B, SyntaxPattern::REG_REG_LABEL, 0b1100011, 0b101, 0b0000000},
            {"bltu", FormatType::B, SyntaxPattern::REG_REG_LABEL, 0b1100011, 0b110, 0b0000000},
            {"bgeu", FormatType::B, SyntaxPattern::REG_REG_LABEL, 0b1100011, 0b111, 0b0000000},
            {"jal", FormatType::J, SyntaxPattern::REG_LABEL, 0b1101111, 0b000, 0b0000000},
            {"jalr", FormatType::I, SyntaxPattern::REG_MEM, 0b1100111, 0b000, 0b0000000},
            {"lui", FormatType::U, SyntaxPattern::REG_IMM, 0b0110111, 0b000, 0b0000000},
            {"auipc", FormatType::U, SyntaxPattern::REG_IMM, 0b0010111, 0b000, 0b0000000},
            {"ecall", FormatType::I, SyntaxPattern::NONE, 0b1110011, 0b000, 0b0000000},
            {"ebreak", FormatType::I, SyntaxPattern::NONE, 0b1110011, 0b000, 0b0000001},
            {"fence", FormatType::I, SyntaxPattern::NONE, 0b0001111, 0b000, 0b0000000},
        }};
    } // namespace

    const InstructionSpec *lookup_instruction(std::string_view mnemonic) noexcept
    {
        const auto it = std::ranges::find(RV32I_INSTRUCTIONS, mnemonic, &InstructionSpec::mnemonic);
        if (it != RV32I_INSTRUCTIONS.end())
        {
            return &(*it);
        }

        return nullptr;
    }
} // namespace noralite::assembler