#pragma once

#include <string>
#include <vector>
#include <map>
#include <format>

namespace fmt {

using std::format;

template<typename... Args>
std::string format(std::string_view fmt_str, Args&&... args) {
    return std::format(fmt_str, std::forward<Args>(args)...);
}

template<typename T>
std::string format(const T& value) {
    return std::format("{}", value);
}

} // namespace fmt