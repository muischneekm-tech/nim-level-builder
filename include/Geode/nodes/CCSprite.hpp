#pragma once

namespace geode {

class CCSprite : public CCNode {
public:
    static CCSprite* create(const std::string& filename);
};

} // namespace geode