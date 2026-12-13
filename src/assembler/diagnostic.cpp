/// @file diagnostic.cpp
/// @brief Implementation of DiagnosticEngine error collection and source rendering.

#include <algorithm>
#include <utility>

#include "diagnostic.hpp"

namespace noralite::assembler
{
    namespace
    {
        /// @brief Extracts a single 1-based line from the source buffer without copying.
        /// @param source Full assembly source text.
        /// @param target_row 1-based line number to locate.
        /// @return View of the requested line with trailing CR/LF stripped, or empty if out of range.
        [[nodiscard]] std::string_view get_line(std::string_view source, std::uint32_t target_row) noexcept
        {
            if (target_row == 0)
            {
                return {};
            }

            std::uint32_t current_row = 1;
            std::size_t line_start = 0;

            while (line_start <= source.size())
            {
                const std::size_t nl_pos = source.find('\n', line_start);

                if (current_row == target_row)
                {
                    std::size_t len = (nl_pos == std::string_view::npos)
                                          ? (source.size() - line_start)
                                          : (nl_pos - line_start);
                    if (len > 0 && source[line_start + len - 1] == '\r')
                    {
                        --len;
                    }
                    return source.substr(line_start, len);
                }

                if (nl_pos == std::string_view::npos)
                {
                    break;
                }

                line_start = nl_pos + 1;
                ++current_row;
            }

            return {};
        }
    } // namespace

    void DiagnosticEngine::report(Diagnostic diag)
    {
        if (diag.severity == Severity::SeverityError)
        {
            has_errors_ = true;
        }
        diagnostics_.push_back(std::move(diag));
    }

    bool DiagnosticEngine::has_errors() const noexcept
    {
        return has_errors_;
    }

    const std::vector<Diagnostic> &DiagnosticEngine::entries() const noexcept
    {
        return diagnostics_;
    }

    void DiagnosticEngine::render(
        std::string_view filename,
        std::string_view source,
        std::ostream &out) const
    {
        for (const auto &diag : diagnostics_)
        {
            out << to_string(diag.severity) << "[" << to_code_id(diag.code) << "]: " << diag.message << "\n";
            out << "  --> " << filename << ":" << diag.loc.row << ":" << diag.loc.col << "\n";

            const std::string gutter(std::to_string(diag.loc.row).size(), ' ');
            const std::string_view line = get_line(source, diag.loc.row);

            const std::size_t pad = (diag.loc.col > 0) ? (diag.loc.col - 1) : 0;
            const std::string spaces_before_caret(pad, ' ');
            const std::string carets(std::max<std::uint32_t>(1, diag.span_len), '^');

            out << gutter << " |\n";
            out << diag.loc.row << " | " << line << "\n";
            out << gutter << " | " << spaces_before_caret << carets << "\n";

            if (!diag.hint.empty())
            {
                out << gutter << " = help: " << diag.hint << "\n";
            }
        }
    }

} // namespace noralite::assembler
