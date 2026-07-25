#pragma once

#include <string>

#include "metric.hpp"

namespace analyzer::metric::metric_impl {

struct CodeLinesCountMetric final: IMetric {
    static constexpr std::string kName = "Code lines count";

protected:
    [[nodiscard]] std::string Name() const override;
    [[nodiscard]] MetricResult::ValueType CalculateImpl(const function::Function& f) const override;
};

}  // namespace analyzer::metric::metric_impl
