#include "metric_impl/code_lines_count.hpp"
#include <metric.hpp>
#include "test_metric.h"

#include <gtest/gtest.h>

namespace analyzer::metric::metric_impl {

static const std::map<std::string, MetricResult::ValueType> test_file_line_counts = {
    {"comments.py", 3}, {"exceptions.py", 7}, {"if.py", 3},
    {"loops.py", 6}, {"many_lines.py", 11}, {"many_parameters.py", 1},
    {"match_case.py", 7}, {"nested_if.py", 8}, {"simple.py", 5}, {"ternary.py", 1}
};

class TestCodeLineCount: public MetricTest {};

TEST_P(TestCodeLineCount, ValidateCodeLinesCount) {
    const auto& [file_name, metric_value] = GetParam();
    const auto metric = std::make_unique<CodeLinesCountMetric>();
    IsCorrect(file_name, metric_value, metric.get());
}

INSTANTIATE_TEST_SUITE_P(
    CodeLineCountMetric,
    TestCodeLineCount,
    ::testing::ValuesIn(test_file_line_counts)
);

}  // namespace analyzer::metric::metric_impl
