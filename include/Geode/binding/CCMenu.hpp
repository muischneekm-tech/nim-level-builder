#pragma once

#include <Geode/Geode.hpp>

namespace geode {

class CCMenu : public CCNode {
public:
    static CCMenu* create();
    void addChild(CCNode* node);
};

} // namespace geode