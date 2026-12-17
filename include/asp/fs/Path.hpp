#pragma once

#include <string>

namespace asp {
namespace fs {

class Path {
public:
    Path() = default;
    explicit Path(const char* str) : m_str(str) {}
    explicit Path(const std::string& str) : m_str(str) {}

    const std::string& string() const { return m_str; }
    operator std::string() const { return m_str; }

    bool empty() const { return m_str.empty(); }

private:
    std::string m_str;
};

} // namespace fs
} // namespace asp