#include "metric_impl/parameters_count.hpp"

#include <gtest/gtest.h>

#include <string>
#include <utility>

#include "helpers.hpp"

namespace analyzer::metric::metric_impl::test {

class ParametersCountTest : public testing::TestWithParam<std::pair<std::string, int>> {};

TEST_P(ParametersCountTest, MatchesExpectedValue) {
    const auto &[filename, expected] = GetParam();
    EXPECT_EQ(IntValueOf<CountParametersMetric>(filename), expected);
}

INSTANTIATE_TEST_SUITE_P(TestFiles, ParametersCountTest,
                         testing::Values(std::pair{"comments.py", 3}, std::pair{"exceptions.py", 0},
                                         std::pair{"if.py", 1}, std::pair{"loops.py", 1}, std::pair{"many_lines.py", 0},
                                         std::pair{"many_parameters.py", 5}, std::pair{"match_case.py", 1},
                                         std::pair{"nested_if.py", 2}, std::pair{"simple.py", 0},
                                         std::pair{"ternary.py", 1}));

}  // namespace analyzer::metric::metric_impl::test
