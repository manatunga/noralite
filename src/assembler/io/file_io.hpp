/// @file file_io.hpp
/// @brief File reading and Verilog $readmemh hex emission utilities.

#pragma once

#include <filesystem>
#include <optional>
#include <string>

#include "../backend/codegen.hpp"

namespace noralite::assembler
{
    /// @brief Reads an entire assembly source file into a string buffer.
    /// @param filepath Path to the input .s source file.
    /// @return File contents as a string, or std::nullopt if the file could not be read.
    [[nodiscard]] std::optional<std::string> read_source_file(const std::filesystem::path &filepath);

    /// @brief Writes packed 32-bit RV32I machine words as 8-digit hex lines for Verilog $readmemh.
    /// @param filepath Destination path for the output .hex file.
    /// @param code Vector of 32-bit machine words to emit.
    /// @return True if all words were written cleanly, false on I/O failure.
    [[nodiscard]] bool write_hex_file(const std::filesystem::path &filepath, const MachineCode &code);
} // namespace noralite::assembler
