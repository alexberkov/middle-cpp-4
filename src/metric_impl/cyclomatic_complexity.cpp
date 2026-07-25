#include "metric_impl/cyclomatic_complexity.hpp"

#include <algorithm>
#include <array>
#include <functional>
#include <iostream>
#include <ranges>
#include <sstream>
#include <string>

namespace analyzer::metric::metric_impl {

namespace rv = std::ranges::views;
namespace rs = std::ranges;

std::string CyclomaticComplexityMetric::Name() const { return kName; }
MetricResult::ValueType CyclomaticComplexityMetric::CalculateImpl(const function::Function &f) const {
    auto &function_ast = f.ast;

    constexpr std::array<std::string_view, 9> complexity_nodes = {
        "if_statement", "elif_statement", "for_statement",
        "while_statement", "try_statement", "finally_clause",
        "case_clause", "assert", "conditional_expression",
    };

    const auto complexity_count = [&](const std::string_view node) {
        size_t count = 0, pos = 0;
        while ((pos = function_ast.find(node, pos)) != std::string::npos) {
            ++count;
            pos += node.size();
        }
        return count;
    };

    return rs::fold_left(complexity_nodes | rv::transform(complexity_count), 1, std::plus{});
}

}  // namespace analyzer::metric::metric_impl
