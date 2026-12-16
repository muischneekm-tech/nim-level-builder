#pragma once

namespace tulip {

class TulipHook {
public:
    template<typename T>
    static T* create(void* addr, T detour) { return nullptr; }
    void enable() {}
    void disable() {}
};

} // namespace tulip