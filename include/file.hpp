#pragma once

#include <fstream>
#include <ranges>
#include <string>
#include <vector>

namespace analyzer::file {

struct File {
    static constexpr std::string command_prefix =
        "tree-sitter parse ";
    explicit File(const std::string &filename);
    std::string name;
    std::string ast;
    std::vector<std::string> source_lines;

private:
    static std::vector<std::string> ReadSourceFile(std::ifstream &file);
    static std::string GetAst(const std::string &filename);
};

}  // namespace analyzer::file
