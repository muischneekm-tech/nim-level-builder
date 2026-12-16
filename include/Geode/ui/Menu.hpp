#pragma once

namespace geode {

class Menu : public CCNode {
public:
    static Menu* create();
    void addChild(CCNode* node);
};

} // namespace geode