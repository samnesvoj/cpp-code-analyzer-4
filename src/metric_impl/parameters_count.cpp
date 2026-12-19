#include "metric_impl/parameters_count.hpp"

#include <algorithm>
#include <functional>
#include <ranges>
#include <stdexcept>

#include "ast.hpp"

namespace analyzer::metric::metric_impl {

namespace rs = std::ranges;
namespace rv = std::ranges::views;

namespace {

bool IsParameter(const ast::Node &node) {
    return node.type != "comment" && node.type != "keyword_separator" && node.type != "positional_separator";
}

}  // namespace

std::string CountParametersMetric::Name() const { return kName; }

MetricResult::ValueType CountParametersMetric::CalculateImpl(const function::Function &f) const {
    auto nodes = ast::Nodes(f.ast);
    const auto is_list = [](const ast::Node &node) { return node.type == "parameters"; };
    const auto list_node = rs::find_if(nodes, is_list);
    if (list_node == nodes.end()) {
        throw std::runtime_error("Function '" + f.name + "' has no parameters node in its AST");
    }

    const int child_indent = (*list_node).indent + ast::kIndentStep;
    const auto count =
        rs::count_if(nodes | rv::drop_while(std::not_fn(is_list)) | rv::drop(1) |
                         rv::take_while([&](const ast::Node &node) { return node.indent >= child_indent; }) |
                         rv::filter([&](const ast::Node &node) { return node.indent == child_indent; }),
                     IsParameter);
    return static_cast<int>(count);
}

}  // namespace analyzer::metric::metric_impl
