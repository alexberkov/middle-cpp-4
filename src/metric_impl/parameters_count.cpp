#include "metric_impl/parameters_count.hpp"

#include <iostream>
#include <ranges>
#include <sstream>
#include <string>

namespace analyzer::metric::metric_impl {
std::string CountParametersMetric::Name() const { return kName; }

MetricResult::ValueType CountParametersMetric::CalculateImpl(const function::Function &f) const {
    auto &function_ast = f.ast;

    constexpr std::string parameters_marker = "(parameters";
    const size_t params_start = function_ast.find(parameters_marker);
    if (params_start == std::string::npos)
        return 0;

    size_t balance = 1;
    size_t params_end = params_start + parameters_marker.length();
    while (params_end < function_ast.size() && balance > 0) {
        if (function_ast[params_end] == '(')
            balance++;
        else if (function_ast[params_end] == ')')
            balance--;
        params_end++;
    }

    std::string_view params_block(function_ast.data() + params_start, params_end - params_start);

    int count = 0;
    size_t curr_pos = 0, prev_pos = 0;
    constexpr std::string id_marker = "(identifier", type_marker = "(type [";

    while ((curr_pos = params_block.find(id_marker, curr_pos)) != std::string_view::npos) {
        if (params_block.substr(prev_pos, curr_pos - prev_pos).find(type_marker) == std::string_view::npos)
            count++;
        curr_pos += id_marker.length();
        prev_pos = curr_pos;
    }

    return count;
}

}  // namespace analyzer::metric::metric_impl
