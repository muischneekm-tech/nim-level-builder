#pragma once

#include <functional>
#include <type_traits>

namespace std23 {

template<typename T>
class function_ref;

template<typename R, typename... Args>
class function_ref<R(Args...)> {
    using FuncPtr = R(*)(void*, Args...);
    void* m_obj;
    FuncPtr m_func;

    template<typename F>
    static R invoke(void* obj, Args... args) {
        return (*static_cast<F*>(obj))(args...);
    }

public:
    template<typename F>
    function_ref(F& f) : m_obj(&f), m_func(&invoke<F>) {}

    R operator()(Args... args) const {
        return m_func(m_obj, args...);
    }
};

}