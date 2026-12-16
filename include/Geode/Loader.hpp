#pragma once

namespace geode {

class Loader {
public:
    static Loader* get();
    template<typename T> T* get() { return nullptr; }
};

} // namespace geode