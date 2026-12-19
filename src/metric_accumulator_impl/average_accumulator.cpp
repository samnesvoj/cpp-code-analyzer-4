#include "metric_accumulator_impl/average_accumulator.hpp"

#include <stdexcept>

namespace analyzer::metric_accumulator::metric_accumulator_impl {

void AverageAccumulator::Accumulate(const metric::MetricResult &metric_result) {
    const int *value = std::get_if<int>(&metric_result.value);
    if (value == nullptr) {
        throw std::runtime_error("AverageAccumulator expects an integer value for metric '" +
                                 metric_result.metric_name + "'");
    }
    sum += *value;
    count++;
}

void AverageAccumulator::Finalize() {
    average = count == 0 ? 0.0 : static_cast<double>(sum) / count;
    is_finalized = true;
}

void AverageAccumulator::Reset() {
    is_finalized = false;
    sum = 0;
    count = 0;
    average = 0;
}

double AverageAccumulator::Get() const {
    if (!is_finalized)
        throw std::runtime_error("AverageAccumulator::Get() called before Finalize()");
    return average;
}

}  // namespace analyzer::metric_accumulator::metric_accumulator_impl
