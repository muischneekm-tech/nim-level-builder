#pragma once

#include <string>
#include <format>

namespace fmt {

using std::format;

template<typename... Args>
std::string format(std::string_view fmt_str, Args&&... args) {
    return std::format(fmt_str, std::forward<Args>(args)...);
}

} // namespace fmt