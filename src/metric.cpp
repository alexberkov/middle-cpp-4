#include "metric.hpp"

#include <algorithm>
#include <any>
#include <functional>
#include <ranges>
#include <vector>

#include "function.hpp"

namespace analyzer::metric {
void MetricExtractor::RegisterMetric(std::unique_ptr<IMetric> metric) {
    metrics.push_back(std::move(metric));
}

MetricResults MetricExtractor::Get(const function::Function &func) const {
    return metrics | rv::transform([&](const auto &metric) {
            return metric->Calculate(func);
    }) | rs::to<std::vector<MetricResult>>();
}

}  // namespace analyzer::metric
