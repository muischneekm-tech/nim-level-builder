#pragma once

namespace geode {

class CCDirector {
public:
    static CCDirector* sharedDirector() { return new CCDirector(); }
    CCScene* getRunningScene() { return new CCScene(); }
    CCSize getWinSize() { return CCSize(0, 0); }
};

class CCSize {
public:
    float width = 0, height = 0;
    CCSize(float w = 0, float h = 0) : width(w), height(h) {}
};

} // namespace geode