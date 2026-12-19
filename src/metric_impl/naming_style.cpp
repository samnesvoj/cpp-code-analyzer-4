#include "metric_impl/naming_style.hpp"

#include <algorithm>
#include <cctype>
#include <ranges>
#include <string>

namespace analyzer::metric::metric_impl {

namespace rs = std::ranges;
namespace rv = std::ranges::views;

namespace {

bool IsUpper(unsigned char c) { return std::isupper(c) != 0; }
bool IsLower(unsigned char c) { return std::islower(c) != 0; }
bool IsWordChar(unsigned char c) { return std::isalnum(c) != 0 || c == '_'; }
bool IsUnderscore(char c) { return c == '_'; }

std::string Classify(const std::string &name) {
    const auto core = name | rv::drop_while(IsUnderscore) | rv::reverse | rv::drop_while(IsUnderscore) | rv::reverse |
                      rs::to<std::string>();
    if (core.empty() || !rs::all_of(core, IsWordChar)) {
        return "Unknown";
    }

    const bool has_upper = rs::any_of(core, IsUpper);
    if (core.contains('_')) {
        return has_upper || core.contains("__") ? "Unknown" : "Snake Case";
    }
    if (!has_upper) {
        return "Lower Case";
    }
    if (IsUpper(core.front())) {
        return rs::any_of(core, IsLower) ? "Pascal Case" : "Unknown";
    }
    return "Camel Case";
}

}  // namespace

std::string NamingStyleMetric::Name() const { return kName; }

MetricResult::ValueType NamingStyleMetric::CalculateImpl(const function::Function &f) const { return Classify(f.name); }

}  // namespace analyzer::metric::metric_impl
