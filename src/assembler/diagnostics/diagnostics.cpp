/// @file diagnostic.cpp
/// @brief Implementation of DiagnosticEngine error collection and source rendering.

#include <algorithm>
#include <ostream>
#include <utility>

#include "diagnostics.hpp"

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

    void Diagnostics::report(Diagnostic diagnostic)
    {
        if (diagnostic.severity == ErrorSeverity::ERROR)
        {
            has_errors_ = true;
        }
        diagnostics_.push_back(std::move(diagnostic));
    }

    bool Diagnostics::has_error() const noexcept
    {
        return has_errors_;
    }

    const std::vector<Diagnostic> &Diagnostics::entries() const noexcept
    {
        return diagnostics_;
    }

    void Diagnostics::render(
        std::string_view filename,
        std::string_view source,
        std::ostream &out) const
    {
        for (const auto &diagnostic : diagnostics_)
        {
            out << severity_to_string(diagnostic.severity) << ": " << diagnostic.message << "\n";
            out << "  --> " << filename << ":" << diagnostic.location.row << ":" << diagnostic.location.col << "\n";

            const std::string gutter(std::to_string(diagnostic.location.row).size(), ' ');
            const std::string_view line = get_line(source, diagnostic.location.row);

            const std::size_t raw_pad = (diagnostic.location.col > 0) ? (diagnostic.location.col - 1) : 0;
            const std::size_t pad = std::min<std::size_t>(raw_pad, line.size());
            const std::string spaces_before_caret(pad, ' ');
            const std::string carets(std::max<std::uint32_t>(1, diagnostic.location.length), '^');

            out << gutter << " |\n";
            out << diagnostic.location.row << " | " << line << "\n";
            out << gutter << " | " << spaces_before_caret << carets << "\n";

            if (diagnostic.hint.has_value())
            {
                out << gutter << " = help: " << *diagnostic.hint << "\n";
            }
        }
    }

} // namespace noralite::assembler
