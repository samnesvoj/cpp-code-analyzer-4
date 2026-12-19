#include <gtest/gtest.h>

#include <memory>
#include <stdexcept>

#include "helpers.hpp"
#include "metric_impl/metrics.hpp"

namespace analyzer::metric::metric_impl::test {

TEST(MetricExtractorTest, ReturnsResultsInRegistrationOrder) {
    MetricExtractor extractor;
    extractor.RegisterMetric(std::make_unique<CyclomaticComplexityMetric>());
    extractor.RegisterMetric(std::make_unique<CountParametersMetric>());
    extractor.RegisterMetric(std::make_unique<NamingStyleMetric>());

    const auto results = extractor.Get(LoadFunction("nested_if.py"));

    ASSERT_EQ(results.size(), 3u);
    EXPECT_EQ(results[0].metric_name, CyclomaticComplexityMetric::kName);
    EXPECT_EQ(std::get<int>(results[0].value), 5);
    EXPECT_EQ(results[1].metric_name, CountParametersMetric::kName);
    EXPECT_EQ(std::get<int>(results[1].value), 2);
    EXPECT_EQ(results[2].metric_name, NamingStyleMetric::kName);
    EXPECT_EQ(std::get<std::string>(results[2].value), "Pascal Case");
}

TEST(FileTest, MissingFileThrowsRuntimeError) { EXPECT_THROW(file::File("does_not_exist.py"), std::runtime_error); }

}  // namespace analyzer::metric::metric_impl::test
