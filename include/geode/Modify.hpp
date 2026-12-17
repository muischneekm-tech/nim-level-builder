#pragma once

namespace geode {

template<typename T>
class Modify {
public:
    static T* apply(T* instance) { return instance; }
};

} // namespace geode