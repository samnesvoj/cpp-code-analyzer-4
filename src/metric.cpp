#include "metric.hpp"

#include <algorithm>
#include <ranges>

namespace analyzer::metric {

namespace rs = std::ranges;
namespace rv = std::ranges::views;

void MetricExtractor::RegisterMetric(std::unique_ptr<IMetric> metric) { metrics.push_back(std::move(metric)); }

MetricResults MetricExtractor::Get(const function::Function &func) const {
    return metrics | rv::transform([&](const auto &metric) { return metric->Calculate(func); }) |
           rs::to<MetricResults>();
}

}  // namespace analyzer::metric
