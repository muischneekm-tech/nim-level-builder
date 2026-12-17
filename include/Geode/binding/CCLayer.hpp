#pragma once

namespace geode {

class CCLayer : public CCNode {
public:
    static CCLayer* create() { return new CCLayer(); }
};

} // namespace geode