#include "metric_accumulator_impl/sum_average_accumulator.hpp"

#include <gtest/gtest.h>

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <string>
#include <tuple>
#include <vector>

namespace analyzer::metric_accumulator::metric_accumulator_impl::test {

namespace {

metric::MetricResult Result(int value) { return {.metric_name = "Code lines count", .value = value}; }

SumAverageAccumulator Filled(const std::vector<int> &values) {
    SumAverageAccumulator accumulator;
    std::ranges::for_each(values, [&](int value) { accumulator.Accumulate(Result(value)); });
    return accumulator;
}

}  // namespace

class SumAverageAccumulatorValuesTest : public testing::TestWithParam<std::tuple<std::vector<int>, int, double>> {};

TEST_P(SumAverageAccumulatorValuesTest, ComputesSumAndMean) {
    const auto &[values, expected_sum, expected_average] = GetParam();
    auto accumulator = Filled(values);
    accumulator.Finalize();
    const auto result = accumulator.Get();
    EXPECT_EQ(result.sum, expected_sum);
    EXPECT_DOUBLE_EQ(result.average, expected_average);
}

INSTANTIATE_TEST_SUITE_P(
    Values, SumAverageAccumulatorValuesTest,
    testing::Values(std::tuple{std::vector<int>{7}, 7, 7.0}, std::tuple{std::vector<int>{1, 2}, 3, 1.5},
                    std::tuple{std::vector<int>{3, 3, 3}, 9, 3.0}, std::tuple{std::vector<int>{10, 0, 5, 5}, 20, 5.0},
                    std::tuple{std::vector<int>{-4, 4}, 0, 0.0}, std::tuple{std::vector<int>{1, 1, 1, 1, 2}, 6, 1.2}));

TEST(SumAverageAccumulatorTest, ResetClearsStateAndFinalization) {
    auto accumulator = Filled({6, 8});
    accumulator.Finalize();
    accumulator.Reset();
    EXPECT_THROW(accumulator.Get(), std::runtime_error);
    accumulator.Accumulate(Result(2));
    accumulator.Finalize();
    EXPECT_EQ(accumulator.Get(), (SumAverageAccumulator::SumAverage{2, 2.0}));
}

TEST(SumAverageAccumulatorTest, StringValueIsRejected) {
    SumAverageAccumulator accumulator;
    EXPECT_THROW(accumulator.Accumulate({.metric_name = "Naming style", .value = std::string("Camel Case")}),
                 std::runtime_error);
}

}  // namespace analyzer::metric_accumulator::metric_accumulator_impl::test
