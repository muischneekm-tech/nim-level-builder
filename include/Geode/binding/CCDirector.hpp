#pragma once

namespace geode {

class CCDirector {
public:
    static CCDirector* sharedDirector();
    CCScene* getRunningScene();
    CCSize getWinSize();
};

} // namespace geode