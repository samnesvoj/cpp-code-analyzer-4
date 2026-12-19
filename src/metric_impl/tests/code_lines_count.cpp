#include "metric_impl/code_lines_count.hpp"

#include <gtest/gtest.h>

#include <string>
#include <utility>

#include "helpers.hpp"

namespace analyzer::metric::metric_impl::test {

class CodeLinesCountTest : public testing::TestWithParam<std::pair<std::string, int>> {};

TEST_P(CodeLinesCountTest, MatchesExpectedValue) {
    const auto &[filename, expected] = GetParam();
    EXPECT_EQ(IntValueOf<CodeLinesCountMetric>(filename), expected);
}

INSTANTIATE_TEST_SUITE_P(TestFiles, CodeLinesCountTest,
                         testing::Values(std::pair{"comments.py", 3}, std::pair{"exceptions.py", 7},
                                         std::pair{"if.py", 3}, std::pair{"loops.py", 6},
                                         std::pair{"many_lines.py", 11}, std::pair{"many_parameters.py", 1},
                                         std::pair{"match_case.py", 7}, std::pair{"nested_if.py", 8},
                                         std::pair{"simple.py", 5}, std::pair{"ternary.py", 1}));

}  // namespace analyzer::metric::metric_impl::test
