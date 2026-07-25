#pragma once

#include <filesystem>
#include <fstream>
#include <ranges>
#include <string>
#include <vector>

#include "function.hpp"

namespace fs = std::filesystem;
namespace rv = std::ranges::views;
namespace rs = std::ranges;

namespace analyzer::metric {

struct MetricResult {
    using ValueType = std::size_t;
    std::string metric_name;
    ValueType value;
};

struct IMetric {
    virtual ~IMetric() = default;
    [[nodiscard]] MetricResult Calculate(const function::Function &f) const {
        return MetricResult{.metric_name = Name(), .value = CalculateImpl(f)};
    }

protected:
    [[nodiscard]] virtual MetricResult::ValueType CalculateImpl(const function::Function &f) const = 0;
    [[nodiscard]] virtual std::string Name() const = 0;
};

using MetricResults = std::vector<MetricResult>;

struct MetricExtractor {
    void RegisterMetric(std::unique_ptr<IMetric> metric);

    [[nodiscard]] MetricResults Get(const function::Function &func) const;
    std::vector<std::unique_ptr<IMetric>> metrics;
};

}  // namespace analyzer::metric
