#pragma once

#include <charconv>
#include <stdexcept>
#include <string>
#include <string_view>

inline int ToInt(const std::string_view value) {
    int result{};

    if (auto [end_ptr, err_c] = std::from_chars(value.begin(), value.end(), result);
        err_c != std::errc{} || end_ptr != value.data() + value.size())
    {
        throw std::invalid_argument("Cannot convert '" + std::string(value) + "' to integral");
    }

    return result;
}
