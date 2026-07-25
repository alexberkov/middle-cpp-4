#include <algorithm>
#include <fstream>
#include <functional>
#include <iostream>
#include <print>
#include <ranges>
#include <vector>

#include "analyse.hpp"
#include "cmd_options.hpp"
#include "metric.hpp"
#include "metric_accumulator.hpp"
#include "metric_accumulator_impl/accumulators.hpp"
#include "metric_impl/metrics.hpp"

int main(int argc, char *argv[]) {
    analyzer::cmd::ProgramOptions options;
    if (!options.Parse(argc, argv))
        return 1;

    using namespace analyzer::metric::metric_impl;
    analyzer::metric::MetricExtractor metric_extractor;
    metric_extractor.RegisterMetric(std::make_unique<CyclomaticComplexityMetric>());
    metric_extractor.RegisterMetric(std::make_unique<CodeLinesCountMetric>());
    metric_extractor.RegisterMetric(std::make_unique<CountParametersMetric>());

    auto analysis = analyzer::AnalyseFunctions(options.GetFiles(), metric_extractor);

    std::println("Analysis for every function:");
    std::ranges::for_each(analysis, [&](const auto &elem) {
        const auto &[function, metrics] = elem;
        std::println(
            "  {}::{}{}: ", function.filename,
            function.class_name.has_value() ? function.class_name.value() + "::" : "", function.name
        );
        std::ranges::for_each(metrics, [&](const auto &result) {
            std::print("    {}: {}\n", result.metric_name, result.value);
        });
    });

    analyzer::metric_accumulator::MetricsAccumulator accumulator;
    using namespace analyzer::metric_accumulator::metric_accumulator_impl;
    accumulator.RegisterAccumulator(CyclomaticComplexityMetric::kName, std::make_unique<SumAverageAccumulator>());
    accumulator.RegisterAccumulator(CodeLinesCountMetric::kName, std::make_unique<SumAverageAccumulator>());
    accumulator.RegisterAccumulator(CountParametersMetric::kName, std::make_unique<AverageAccumulator>());

    auto print_accumulated_analysis = [](const auto &acc) {
        auto &cc_acc_metric =
            acc.template GetFinalizedAccumulator<SumAverageAccumulator>(CyclomaticComplexityMetric::kName);
        std::println("    Sum Cyclomatic Complexity: {}", cc_acc_metric.Get().sum);
        std::println("    Average Cyclomatic Complexity per function: {}", cc_acc_metric.Get().average);
        auto &cl_acc_metric =
            acc.template GetFinalizedAccumulator<SumAverageAccumulator>(CodeLinesCountMetric::kName);
        std::println("    Sum Code lines count: {}", cl_acc_metric.Get().sum);
        std::println("    Average Code lines count per function: {}", cl_acc_metric.Get().average);
        auto &cp_acc_metric =
            acc.template GetFinalizedAccumulator<AverageAccumulator>(CountParametersMetric::kName);
        std::println("    Average Parameters count per function: {}", cp_acc_metric.Get());
    };

    auto analysis_by_files = analyzer::SplitByFiles(analysis);

    std::ranges::for_each(
        analysis_by_files,
        [&accumulator, &print_accumulated_analysis](const auto &ann_res)
    {
        analyzer::AccumulateFunctionAnalysis(ann_res, accumulator);
        std::println();
        std::println("Accumulated Analysis for file {}:", ann_res.front().first.filename);
        print_accumulated_analysis(accumulator);
        accumulator.ResetAccumulators();
    });

    auto analysis_by_classes = analyzer::SplitByClasses(analysis);

    std::ranges::for_each(
        analysis_by_classes,
        [&accumulator, &print_accumulated_analysis](const auto &ann_res)
    {
        analyzer::AccumulateFunctionAnalysis(ann_res, accumulator);
        std::println();
        std::println("Accumulated Analysis for class {}:", ann_res.front().first.class_name.value());
        print_accumulated_analysis(accumulator);
        accumulator.ResetAccumulators();
    });

    analyzer::AccumulateFunctionAnalysis(analysis, accumulator);
    std::println();
    std::println("Accumulated Analysis for All Functions:");
    print_accumulated_analysis(accumulator);
    return 0;
}
