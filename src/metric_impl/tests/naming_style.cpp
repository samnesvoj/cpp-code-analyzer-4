#include "metric_impl/naming_style.hpp"

#include <gtest/gtest.h>

#include <string>
#include <utility>

#include "helpers.hpp"

namespace analyzer::metric::metric_impl::test {

namespace {

std::string StyleOf(const std::string &name) {
    function::Function function{.filename = "memory.py", .class_name = std::nullopt, .name = name, .ast = ""};
    return std::get<std::string>(NamingStyleMetric{}.Calculate(function).value);
}

}  // namespace

class NamingStyleFileTest : public testing::TestWithParam<std::pair<std::string, std::string>> {};

TEST_P(NamingStyleFileTest, StyleOfFirstFunction) {
    const auto &[filename, expected] = GetParam();
    EXPECT_EQ(StringValueOf<NamingStyleMetric>(filename), expected);
}

INSTANTIATE_TEST_SUITE_P(TestFiles, NamingStyleFileTest,
                         testing::Values(std::pair{"comments.py", "Unknown"}, std::pair{"exceptions.py", "Unknown"},
                                         std::pair{"if.py", "Camel Case"}, std::pair{"loops.py", "Pascal Case"},
                                         std::pair{"many_lines.py", "Lower Case"},
                                         std::pair{"many_parameters.py", "Snake Case"},
                                         std::pair{"match_case.py", "Unknown"},
                                         std::pair{"nested_if.py", "Pascal Case"}, std::pair{"simple.py", "Snake Case"},
                                         std::pair{"ternary.py", "Unknown"}));

class NamingStyleNameTest : public testing::TestWithParam<std::pair<std::string, std::string>> {};

TEST_P(NamingStyleNameTest, StyleOfName) {
    const auto &[name, expected] = GetParam();
    EXPECT_EQ(StyleOf(name), expected);
}

INSTANTIATE_TEST_SUITE_P(Names, NamingStyleNameTest,
                         testing::Values(std::pair{"parse_file", "Snake Case"}, std::pair{"parse_file_2", "Snake Case"},
                                         std::pair{"_private_helper", "Snake Case"},
                                         std::pair{"__init__", "Lower Case"}, std::pair{"parseFile", "Camel Case"},
                                         std::pair{"ParseFile", "Pascal Case"}, std::pair{"parse", "Lower Case"},
                                         std::pair{"x", "Lower Case"}, std::pair{"Parse_File", "Unknown"},
                                         std::pair{"parse__file", "Unknown"}, std::pair{"HTTP", "Unknown"},
                                         std::pair{"___", "Unknown"}, std::pair{"", "Unknown"}));

}  // namespace analyzer::metric::metric_impl::test
