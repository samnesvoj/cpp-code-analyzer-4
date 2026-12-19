#include "metric_accumulator_impl/categorical_accumulator.hpp"

#include <stdexcept>

namespace analyzer::metric_accumulator::metric_accumulator_impl {

void CategoricalAccumulator::Accumulate(const metric::MetricResult &metric_result) {
    const std::string *category = std::get_if<std::string>(&metric_result.value);
    if (category == nullptr) {
        throw std::runtime_error("CategoricalAccumulator expects a string value for metric '" +
                                 metric_result.metric_name + "'");
    }
    categories_freq[*category]++;
}

void CategoricalAccumulator::Finalize() { is_finalized = true; }

void CategoricalAccumulator::Reset() {
    is_finalized = false;
    categories_freq.clear();
}

const std::unordered_map<std::string, int> &CategoricalAccumulator::Get() const {
    if (!is_finalized)
        throw std::runtime_error("CategoricalAccumulator::Get() called before Finalize()");
    return categories_freq;
}

}  // namespace analyzer::metric_accumulator::metric_accumulator_impl
