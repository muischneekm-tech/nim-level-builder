#pragma once

#include <functional>

namespace std23 {

template<typename T>
class move_only_function;

template<typename R, typename... Args>
class move_only_function<R(Args...)> {
    std::function<R(Args...)> m_func;

public:
    move_only_function() = default;
    template<typename F>
    move_only_function(F f) : m_func(f) {}
    R operator()(Args... args) const { return m_func(args...); }
    explicit operator bool() const { return static_cast<bool>(m_func); }
};

}