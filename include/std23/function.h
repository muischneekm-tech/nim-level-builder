#pragma once

#include <functional>

namespace std23 {

template<typename T>
class function;

template<typename R, typename... Args>
class function<R(Args...)> {
    std::function<R(Args...)> m_func;

public:
    function() = default;
    template<typename F>
    function(F f) : m_func(f) {}
    R operator()(Args... args) const { return m_func(args...); }
    explicit operator bool() const { return static_cast<bool>(m_func); }
};

}