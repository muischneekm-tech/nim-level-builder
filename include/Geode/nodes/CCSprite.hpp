#pragma once

namespace geode {

class CCSprite : public CCNode {
public:
    static CCSprite* create() { return new CCSprite(); }
    static CCSprite* create(const std::string& filename) { return new CCSprite(); }
};

} // namespace geode