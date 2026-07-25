#include "metric_impl/parameters_count.hpp"
#include <metric.hpp>
#include "test_metric.h"

#include <gtest/gtest.h>

namespace analyzer::metric::metric_impl {

static const std::map<std::string, MetricResult::ValueType> test_file_param_counts = {
    {"comments.py", 3}, {"exceptions.py", 0}, {"if.py", 1},
    {"loops.py", 1}, {"many_lines.py", 0}, {"many_parameters.py", 5},
    {"match_case.py", 1}, {"nested_if.py", 2}, {"simple.py", 0}, {"ternary.py", 1}
};

class TestParameterCounts: public MetricTest {};

TEST_P(TestParameterCounts, ValidateComplexities) {
    const auto& [file_name, metric_value] = GetParam();
    const auto metric = std::make_unique<CountParametersMetric>();
    IsCorrect(file_name, metric_value, metric.get());
}

INSTANTIATE_TEST_SUITE_P(
    CyclomaticComplexityMetric,
    TestParameterCounts,
    ::testing::ValuesIn(test_file_param_counts)
);

}  // namespace analyzer::metric::metric_impl
