#pragma once

#include <string>

#include "metric.hpp"

namespace analyzer::metric::metric_impl {

struct CyclomaticComplexityMetric: IMetric {
    static constexpr std::string kName = "Cyclomatic Complexity";

protected:
    [[nodiscard]] std::string Name() const override;
    [[nodiscard]] MetricResult::ValueType CalculateImpl(const function::Function& f) const override;};

}  // namespace analyzer::metric::metric_impl
