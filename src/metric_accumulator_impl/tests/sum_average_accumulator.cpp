#include "metric_accumulator_impl/sum_average_accumulator.hpp"

#include <gtest/gtest.h>

#include <numeric>

namespace analyzer::metric_accumulator::metric_accumulator_impl::test {

TEST(SumAverage, EmptyArray) {
    MetricsAccumulator accumulator;
    accumulator.RegisterAccumulator("Test", std::make_unique<SumAverageAccumulator>());

    constexpr std::vector<metric::MetricResult> metrics;
    accumulator.AccumulateNextFunctionResults(metrics);
    const auto res = accumulator.GetFinalizedAccumulator<SumAverageAccumulator>("Test");

    EXPECT_EQ(res.Get().sum, 0);
    EXPECT_TRUE(std::isnan(res.Get().average));
}

TEST(SumAverage, SingleValue) {
    MetricsAccumulator accumulator;
    accumulator.RegisterAccumulator("Test", std::make_unique<SumAverageAccumulator>());

    const std::vector metrics(1, metric::MetricResult{"Test", 42});
    accumulator.AccumulateNextFunctionResults(metrics);
    const auto res = accumulator.GetFinalizedAccumulator<SumAverageAccumulator>("Test");

    EXPECT_EQ(res.Get().sum, 42);
    EXPECT_EQ(res.Get().average, 42);
}

TEST(SumAverage, MultipleValues) {
    MetricsAccumulator accumulator;
    accumulator.RegisterAccumulator("Test", std::make_unique<SumAverageAccumulator>());

    const auto vals = {42, 37, 13, 3, 7, 67};
    const auto sum = std::accumulate(vals.begin(), vals.end(), 0.0);
    const auto avg = sum / static_cast<double>(vals.size());
    const auto metrics = vals | rv::transform([](auto val) {
        return metric::MetricResult("Test", val);
    }) | rs::to<std::vector<metric::MetricResult>>();

    accumulator.AccumulateNextFunctionResults(metrics);
    const auto res = accumulator.GetFinalizedAccumulator<SumAverageAccumulator>("Test");

    EXPECT_EQ(res.Get().sum, sum);
    EXPECT_DOUBLE_EQ(res.Get().average, avg);
}

}  // namespace analyzer::metric_accumulator::metric_accumulator_impl::test
