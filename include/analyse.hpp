#pragma once

#include <algorithm>
#include <functional>
#include <ranges>
#include <string>
#include <vector>

#include "file.hpp"
#include "function.hpp"
#include "metric.hpp"
#include "metric_accumulator.hpp"

namespace analyzer {

namespace rv = std::ranges::views;
namespace rs = std::ranges;

inline auto AnalyseFunctions(
    const std::vector<std::string> &files, const metric::MetricExtractor &metric_extractor
) {
    return files | rv::transform([&](const auto &file_name) {
        return function::FunctionExtractor::Get(file::File(file_name));
    }) | std::views::join | rv::transform([&](const auto &func) {
        return std::pair<function::Function,metric::MetricResults>(func, metric_extractor.Get(func));
    }) | rs::to<std::vector>();
}

auto SplitByClasses(const auto &analysis) {
    return analysis | rv::filter([&](const auto &func) {
        return func.first.class_name.has_value();
    }) | rv::chunk_by([&](const auto &func1, const auto &func2) {
        return func1.first.class_name == func2.first.class_name;
    });
}

auto SplitByFiles(const auto &analysis) {
    return analysis | rv::chunk_by([&](const auto &func1, const auto &func2) {
        return func1.first.filename == func2.first.filename;
    });
}

void AccumulateFunctionAnalysis(
    const auto &analysis, const metric_accumulator::MetricsAccumulator &accumulator
) {
    rs::for_each(analysis, [&](const auto &elem) {
        accumulator.AccumulateNextFunctionResults(elem.second);
    });
}

}  // namespace analyzer
