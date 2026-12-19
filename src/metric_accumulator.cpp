#include "metric_accumulator.hpp"

#include <algorithm>
#include <ranges>
#include <stdexcept>

namespace analyzer::metric_accumulator {

namespace rs = std::ranges;
namespace rv = std::ranges::views;

void MetricsAccumulator::AccumulateNextFunctionResults(const std::vector<metric::MetricResult> &metric_results) const {
    rs::for_each(metric_results, [&](const metric::MetricResult &result) {
        const auto found = accumulators.find(result.metric_name);
        if (found == accumulators.end()) {
            throw std::runtime_error("No accumulator registered for metric '" + result.metric_name + "'");
        }
        found->second->Accumulate(result);
    });
}

void MetricsAccumulator::ResetAccumulators() {
    rs::for_each(accumulators | rv::values, [](const auto &accumulator) { accumulator->Reset(); });
}

}  // namespace analyzer::metric_accumulator
