#include "metric_impl/code_lines_count.hpp"

#include <algorithm>
#include <ranges>
#include <set>
#include <stdexcept>
#include <vector>

#include "ast.hpp"

namespace analyzer::metric::metric_impl {

namespace rs = std::ranges;
namespace rv = std::ranges::views;

namespace {

std::vector<int> CoveredLines(const ast::Node &node) {
    if (node.type == "string") {
        return rv::iota(node.start_line, node.end_line + 1) | rs::to<std::vector>();
    }
    return {node.start_line, node.end_line};
}

}  // namespace

std::string CodeLinesCountMetric::Name() const { return kName; }

MetricResult::ValueType CodeLinesCountMetric::CalculateImpl(const function::Function &f) const {
    auto nodes = ast::Nodes(f.ast);
    const auto body_node = rs::find_if(nodes, [](const ast::Node &node) { return node.type == "block"; });
    if (body_node == nodes.end()) {
        throw std::runtime_error("Function '" + f.name + "' has no body in its AST");
    }
    const ast::Node body = *body_node;

    const auto code_lines =
        nodes | rv::filter([](const ast::Node &node) { return node.type != "comment" && node.type != "block"; }) |
        rv::transform(CoveredLines) | rv::join |
        rv::filter([&](int line) { return line >= body.start_line && line <= body.end_line; }) |
        rs::to<std::set<int>>();
    return static_cast<int>(code_lines.size());
}

}  // namespace analyzer::metric::metric_impl
