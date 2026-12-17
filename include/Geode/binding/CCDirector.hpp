#pragma once

namespace geode {

class CCDirector {
public:
    static CCDirector* sharedDirector() { return new CCDirector(); }
};

} // namespace geode