#include "metric_impl/cyclomatic_complexity.hpp"

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>

#include "ast.hpp"

namespace analyzer::metric::metric_impl {

namespace rs = std::ranges;

namespace {

constexpr std::array<std::string_view, 9> kBranchingNodes = {
    "if_statement",   "elif_clause", "for_statement",    "while_statement",        "except_clause",
    "finally_clause", "case_clause", "assert_statement", "conditional_expression",
};

}  // namespace

std::string CyclomaticComplexityMetric::Name() const { return kName; }

MetricResult::ValueType CyclomaticComplexityMetric::CalculateImpl(const function::Function &f) const {
    const auto branches =
        rs::count_if(ast::Nodes(f.ast), [](const ast::Node &node) { return rs::contains(kBranchingNodes, node.type); });
    return static_cast<int>(branches) + 1;
}

}  // namespace analyzer::metric::metric_impl
