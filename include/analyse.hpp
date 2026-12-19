#pragma once

#include <algorithm>
#include <ranges>
#include <string>
#include <utility>
#include <vector>

#include "file.hpp"
#include "function.hpp"
#include "metric.hpp"
#include "metric_accumulator.hpp"

namespace analyzer {

namespace rv = std::ranges::views;
namespace rs = std::ranges;

inline auto AnalyseFunctions(const std::vector<std::string> &files,
                             const analyzer::metric::MetricExtractor &metric_extractor) {
    return files | rv::transform([](const std::string &name) { return file::File(name); }) |
           rv::transform([](const file::File &file) { return function::FunctionExtractor{}.Get(file); }) | rv::join |
           rv::transform([&](const function::Function &function) {
               return std::pair{function, metric_extractor.Get(function)};
           }) |
           rs::to<std::vector>();
}

auto SplitByClasses(const auto &analysis) {
    return analysis | rv::filter([](const auto &elem) { return elem.first.class_name.has_value(); }) |
           rv::chunk_by([](const auto &lhs, const auto &rhs) {
               return lhs.first.filename == rhs.first.filename && lhs.first.class_name == rhs.first.class_name;
           });
}

auto SplitByFiles(const auto &analysis) {
    return analysis |
           rv::chunk_by([](const auto &lhs, const auto &rhs) { return lhs.first.filename == rhs.first.filename; });
}

void AccumulateFunctionAnalysis(const auto &analysis,
                                const analyzer::metric_accumulator::MetricsAccumulator &accumulator) {
    rs::for_each(analysis | rv::elements<1>,
                 [&](const auto &results) { accumulator.AccumulateNextFunctionResults(results); });
}

}  // namespace analyzer
