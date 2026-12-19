#pragma once

#include <charconv>
#include <optional>
#include <ranges>
#include <string_view>

namespace analyzer::ast {

inline constexpr int kIndentStep = 2;

struct Node {
    std::string_view type;
    int indent;
    int start_line;
    int end_line;
};

inline std::optional<int> ReadInt(std::string_view text) {
    int value{};
    const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), value);
    if (error != std::errc{}) {
        return std::nullopt;
    }
    return value;
}

inline std::optional<Node> ParseNode(std::string_view line) {
    const auto open = line.find('(');
    const auto range_start = line.find('[', open);
    const auto range_end = line.find("- [", range_start);
    if (open == std::string_view::npos || range_start == std::string_view::npos ||
        range_end == std::string_view::npos) {
        return std::nullopt;
    }
    const auto type_end = line.find(' ', open);
    const auto start_line = ReadInt(line.substr(range_start + 1));
    const auto end_line = ReadInt(line.substr(range_end + 3));
    if (!start_line || !end_line) {
        return std::nullopt;
    }
    return Node{.type = line.substr(open + 1, type_end - open - 1),
                .indent = static_cast<int>(line.find_first_not_of(' ')),
                .start_line = *start_line,
                .end_line = *end_line};
}

inline auto Nodes(std::string_view ast) {
    return ast | std::views::split('\n') |
           std::views::transform([](auto line) { return ParseNode(std::string_view(line.begin(), line.end())); }) |
           std::views::filter([](const std::optional<Node> &node) { return node.has_value(); }) |
           std::views::transform([](const std::optional<Node> &node) { return *node; });
}

}  // namespace analyzer::ast
