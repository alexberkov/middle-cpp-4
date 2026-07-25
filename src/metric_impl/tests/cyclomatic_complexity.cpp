#include "metric_impl/cyclomatic_complexity.hpp"
#include <metric.hpp>
#include "test_metric.h"

#include <gtest/gtest.h>

namespace analyzer::metric::metric_impl {

static const std::map<std::string, MetricResult::ValueType> test_file_complexities = {
    {"comments.py", 1}, {"exceptions.py", 4}, {"if.py", 2},
    {"loops.py", 4}, {"many_lines.py", 2}, {"many_parameters.py", 2},
    {"match_case.py", 4}, {"nested_if.py", 4}, {"simple.py", 2}, {"ternary.py", 3}
};

class TestCyclomaticComplexity: public MetricTest {};

TEST_P(TestCyclomaticComplexity, ValidateComplexities) {
    const auto& [file_name, metric_value] = GetParam();
    const auto metric = std::make_unique<CyclomaticComplexityMetric>();
    IsCorrect(file_name, metric_value, metric.get());
}

INSTANTIATE_TEST_SUITE_P(
    CyclomaticComplexityMetric,
    TestCyclomaticComplexity,
    ::testing::ValuesIn(test_file_complexities)
);

}  // namespace analyzer::metric::metric_impl
