#include "metric_accumulator_impl/average_accumulator.hpp"

#include <gtest/gtest.h>

#include <numeric>

namespace analyzer::metric_accumulator::metric_accumulator_impl::test {

TEST(Average, EmptyArray) {
    MetricsAccumulator accumulator;
    accumulator.RegisterAccumulator("Test", std::make_unique<AverageAccumulator>());

    constexpr std::vector<metric::MetricResult> metrics;
    accumulator.AccumulateNextFunctionResults(metrics);
    const auto res = accumulator.GetFinalizedAccumulator<AverageAccumulator>("Test");

    EXPECT_TRUE(std::isnan(res.Get()));
}

TEST(Average, SingleValue) {
    MetricsAccumulator accumulator;
    accumulator.RegisterAccumulator("Test", std::make_unique<AverageAccumulator>());

    const std::vector metrics(1, metric::MetricResult{"Test", 42});
    accumulator.AccumulateNextFunctionResults(metrics);
    const auto res = accumulator.GetFinalizedAccumulator<AverageAccumulator>("Test");

    EXPECT_EQ(res.Get(), 42);
}

TEST(Average, MultipleValues) {
    MetricsAccumulator accumulator;
    accumulator.RegisterAccumulator("Test", std::make_unique<AverageAccumulator>());

    const auto vals = {42, 37, 13, 3, 7, 67};
    const auto avg = std::accumulate(vals.begin(), vals.end(), 0.0) / static_cast<double>(vals.size());
    const auto metrics = vals | rv::transform([](auto val) {
        return metric::MetricResult("Test", val);
    }) | rs::to<std::vector<metric::MetricResult>>();

    accumulator.AccumulateNextFunctionResults(metrics);
    const auto res = accumulator.GetFinalizedAccumulator<AverageAccumulator>("Test");

    EXPECT_DOUBLE_EQ(res.Get(), avg);
}

}  // namespace analyzer::metric_accumulator::metric_accumulator_impl::test
