#include "file.hpp"

#include <sys/wait.h>

#include <array>
#include <cerrno>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <memory>
#include <ranges>
#include <stdexcept>
#include <string>
#include <vector>

namespace analyzer::file {

namespace {

std::string QuoteForShell(const std::string &value) {
    const auto escaped =
        value | std::views::transform([](char c) { return c == '\'' ? std::string("'\\''") : std::string(1, c); }) |
        std::views::join | std::ranges::to<std::string>();
    return "'" + escaped + "'";
}

}  // namespace

File::File(const std::string &filename) : name{filename} {
    std::ifstream file(name);

    if (!file.is_open()) {
        throw std::runtime_error("Can't open file " + filename);
    }
    ast = GetAst(filename);
    source_lines = ReadSourceFile(file);
}

std::vector<std::string> File::ReadSourceFile(std::ifstream &file) {
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(file, line)) {
        lines.push_back(line);
    }
    return lines;
}

std::string File::GetAst(const std::string &filename) {
    const std::string command = command_prefix + QuoteForShell(filename) + " 2>&1";

    FILE *pipe = popen(command.c_str(), "r");
    if (pipe == nullptr) {
        throw std::runtime_error("Failed to run tree-sitter for " + filename + ": " + std::strerror(errno));
    }

    std::string output;
    std::array<char, 256> buffer;
    while (fgets(buffer.data(), buffer.size(), pipe)) {
        output += buffer.data();
    }

    const int status = pclose(pipe);
    if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        throw std::runtime_error("tree-sitter could not parse " + filename + ":\n" + output);
    }
    return output;
}

}  // namespace analyzer::file
