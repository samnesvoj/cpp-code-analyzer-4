#pragma once

#include <stdexcept>
#include <string>

#include "file.hpp"
#include "function.hpp"
#include "metric.hpp"

namespace analyzer::metric::metric_impl::test {

inline function::Function LoadFunction(const std::string &filename) {
    const file::File file(filename);
    auto functions = function::FunctionExtractor{}.Get(file);
    if (functions.empty()) {
        throw std::runtime_error("No functions found in " + filename);
    }
    return functions.front();
}

template <typename Metric>
int IntValueOf(const std::string &filename) {
    return std::get<int>(Metric{}.Calculate(LoadFunction(filename)).value);
}

template <typename Metric>
std::string StringValueOf(const std::string &filename) {
    return std::get<std::string>(Metric{}.Calculate(LoadFunction(filename)).value);
}

}  // namespace analyzer::metric::metric_impl::test
