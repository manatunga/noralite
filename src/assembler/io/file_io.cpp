/// @file file_io.cpp
/// @brief Implementation of source file reading and Verilog $readmemh hex output.

#include <format>
#include <fstream>
#include <sstream>

#include "file_io.hpp"

namespace noralite::assembler
{
    std::optional<std::string> read_source_file(const std::filesystem::path &filepath)
    {
        std::ifstream file(filepath);
        if (!file.is_open())
        {
            return std::nullopt;
        }

        std::ostringstream buffer;
        buffer << file.rdbuf();
        if (file.bad())
        {
            return std::nullopt;
        }

        return buffer.str();
    }

    bool write_hex_file(const std::filesystem::path &filepath, const MachineCode &code)
    {
        std::ofstream file(filepath);
        if (!file.is_open())
        {
            return false;
        }

        for (const auto &word : code)
        {
            file << std::format("{:08x}\n", word);
        }

        return file.good();
    }
} // namespace noralite::assembler
