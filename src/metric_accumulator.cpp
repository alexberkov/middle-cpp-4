#include "metric_accumulator.hpp"

#include <algorithm>
#include <array>
#include <functional>
#include <iostream>
#include <vector>

namespace analyzer::metric_accumulator {

void MetricsAccumulator::AccumulateNextFunctionResults(
    const std::vector<metric::MetricResult> &metric_results
) const {
    rs::for_each(metric_results, [&](const auto& res) {
        if (auto acc = accumulators.find(res.metric_name); acc != std::end(accumulators))
            acc->second->Accumulate(res);
    });
}

void MetricsAccumulator::ResetAccumulators() {
    rs::for_each(accumulators, [&](const auto& acc) { acc.second->Reset(); });
}

}  // namespace analyzer::metric_accumulator
