#pragma once

namespace geode {

template<typename T>
class Hook {
public:
    static T* create(void* addr, T detour) { return nullptr; }
    void enable() {}
    void disable() {}
};

} // namespace geode