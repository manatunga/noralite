/// @file symbol_table.cpp
/// @brief Implementation of Pass 1 label address resolution.

#include <format>

#include "symbol_table.hpp"

namespace noralite::assembler
{
    SymbolMap resolve(const ProgramIR &program, Diagnostics &diagnostics)
    {
        SymbolMap symbols{};
        std::uint32_t pc = 0;

        for (const auto &inst : program)
        {
            if (inst.label.has_value())
            {
                auto [it, inserted] = symbols.try_emplace(*inst.label, pc);
                if (!inserted)
                {
                    diagnostics.report({
                        ErrorSeverity::ERROR,
                        ErrorCode::SYM_DUPLICATE_LABEL,
                        inst.location,
                        std::format("duplicate definition of label '{}'", *inst.label),
                        "each label name must be unique across the assembly file",
                    });
                }
            }

            if (inst.spec != nullptr)
            {
                pc += 4;
            }
        }

        return symbols;
    }
} // namespace noralite::assembler
