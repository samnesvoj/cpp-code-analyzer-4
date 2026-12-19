#include "metric_accumulator_impl/categorical_accumulator.hpp"

#include <gtest/gtest.h>

#include <algorithm>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace analyzer::metric_accumulator::metric_accumulator_impl::test {

namespace {

using Frequencies = std::unordered_map<std::string, int>;

metric::MetricResult Result(const std::string &style) { return {.metric_name = "Naming style", .value = style}; }

CategoricalAccumulator Filled(const std::vector<std::string> &styles) {
    CategoricalAccumulator accumulator;
    std::ranges::for_each(styles, [&](const std::string &style) { accumulator.Accumulate(Result(style)); });
    return accumulator;
}

}  // namespace

class CategoricalAccumulatorValuesTest
    : public testing::TestWithParam<std::pair<std::vector<std::string>, Frequencies>> {};

TEST_P(CategoricalAccumulatorValuesTest, CountsEachCategory) {
    auto accumulator = Filled(GetParam().first);
    accumulator.Finalize();
    EXPECT_EQ(accumulator.Get(), GetParam().second);
}

INSTANTIATE_TEST_SUITE_P(
    Values, CategoricalAccumulatorValuesTest,
    testing::Values(std::pair{std::vector<std::string>{"Snake Case"}, Frequencies{{"Snake Case", 1}}},
                    std::pair{std::vector<std::string>{"Snake Case", "Snake Case"}, Frequencies{{"Snake Case", 2}}},
                    std::pair{std::vector<std::string>{"Camel Case", "Pascal Case"},
                              Frequencies{{"Camel Case", 1}, {"Pascal Case", 1}}},
                    std::pair{std::vector<std::string>{"Unknown", "Lower Case", "Unknown", "Unknown"},
                              Frequencies{{"Unknown", 3}, {"Lower Case", 1}}},
                    std::pair{std::vector<std::string>{"a", "b", "c", "a", "b", "a"},
                              Frequencies{{"a", 3}, {"b", 2}, {"c", 1}}}));

TEST(CategoricalAccumulatorTest, ResetClearsStateAndFinalization) {
    auto accumulator = Filled({"Snake Case", "Camel Case"});
    accumulator.Finalize();
    accumulator.Reset();
    EXPECT_THROW(accumulator.Get(), std::runtime_error);
    accumulator.Accumulate(Result("Pascal Case"));
    accumulator.Finalize();
    EXPECT_EQ(accumulator.Get(), (Frequencies{{"Pascal Case", 1}}));
}

TEST(CategoricalAccumulatorTest, IntegerValueIsRejected) {
    CategoricalAccumulator accumulator;
    EXPECT_THROW(accumulator.Accumulate({.metric_name = "Parameters count", .value = 3}), std::runtime_error);
}

}  // namespace analyzer::metric_accumulator::metric_accumulator_impl::test
