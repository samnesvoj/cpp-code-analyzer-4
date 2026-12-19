#include "metric_impl/cyclomatic_complexity.hpp"

#include <gtest/gtest.h>

#include <string>
#include <utility>

#include "helpers.hpp"

namespace analyzer::metric::metric_impl::test {

class CyclomaticComplexityTest : public testing::TestWithParam<std::pair<std::string, int>> {};

TEST_P(CyclomaticComplexityTest, MatchesExpectedValue) {
    const auto &[filename, expected] = GetParam();
    EXPECT_EQ(IntValueOf<CyclomaticComplexityMetric>(filename), expected);
}

INSTANTIATE_TEST_SUITE_P(TestFiles, CyclomaticComplexityTest,
                         testing::Values(std::pair{"comments.py", 1}, std::pair{"exceptions.py", 4},
                                         std::pair{"if.py", 2}, std::pair{"loops.py", 4}, std::pair{"many_lines.py", 2},
                                         std::pair{"many_parameters.py", 2}, std::pair{"match_case.py", 4},
                                         std::pair{"nested_if.py", 5}, std::pair{"simple.py", 2},
                                         std::pair{"ternary.py", 3}));

}  // namespace analyzer::metric::metric_impl::test
