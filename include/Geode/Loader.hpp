#pragma once

namespace geode {

class Loader {
public:
    static Loader* get() { return new Loader(); }
    template<typename T> T* get() { return nullptr; }
    bool isLoaded() { return true; }
};

} // namespace geode