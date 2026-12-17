#pragma once

namespace geode {

class CCMenuItemToggler : public CCMenuItemSpriteExtra {
public:
    static CCMenuItemToggler* create(CCNode* normalImage, CCObject* target, void* selector) { return new CCMenuItemToggler(); }
    void setToggled(bool toggled) {}
    bool getToggled() const { return false; }
};

} // namespace geode