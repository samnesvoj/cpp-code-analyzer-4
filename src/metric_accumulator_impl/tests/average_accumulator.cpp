#include "metric_accumulator_impl/average_accumulator.hpp"

#include <gtest/gtest.h>

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace analyzer::metric_accumulator::metric_accumulator_impl::test {

namespace {

metric::MetricResult Result(int value) { return {.metric_name = "Parameters count", .value = value}; }

AverageAccumulator Filled(const std::vector<int> &values) {
    AverageAccumulator accumulator;
    std::ranges::for_each(values, [&](int value) { accumulator.Accumulate(Result(value)); });
    return accumulator;
}

}  // namespace

class AverageAccumulatorValuesTest : public testing::TestWithParam<std::pair<std::vector<int>, double>> {};

TEST_P(AverageAccumulatorValuesTest, ComputesMean) {
    auto accumulator = Filled(GetParam().first);
    accumulator.Finalize();
    EXPECT_DOUBLE_EQ(accumulator.Get(), GetParam().second);
}

INSTANTIATE_TEST_SUITE_P(Values, AverageAccumulatorValuesTest,
                         testing::Values(std::pair{std::vector<int>{4}, 4.0}, std::pair{std::vector<int>{1, 2}, 1.5},
                                         std::pair{std::vector<int>{1, 2, 3, 4}, 2.5},
                                         std::pair{std::vector<int>{0, 0, 0}, 0.0},
                                         std::pair{std::vector<int>{-2, 2}, 0.0},
                                         std::pair{std::vector<int>{5, 5, 5, 5, 6}, 5.2}));

TEST(AverageAccumulatorTest, ResetClearsStateAndFinalization) {
    auto accumulator = Filled({10, 20});
    accumulator.Finalize();
    accumulator.Reset();
    EXPECT_THROW(accumulator.Get(), std::runtime_error);
    accumulator.Accumulate(Result(3));
    accumulator.Finalize();
    EXPECT_DOUBLE_EQ(accumulator.Get(), 3.0);
}

TEST(AverageAccumulatorTest, StringValueIsRejected) {
    AverageAccumulator accumulator;
    EXPECT_THROW(accumulator.Accumulate({.metric_name = "Naming style", .value = std::string("Snake Case")}),
                 std::runtime_error);
}

}  // namespace analyzer::metric_accumulator::metric_accumulator_impl::test
