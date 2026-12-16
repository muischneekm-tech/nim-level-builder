#pragma once

#include <Geode/Geode.hpp>

namespace geode {

class CCMenuItemToggler : public CCMenuItemSpriteExtra {
public:
    static CCMenuItemToggler* create(CCNode* normalImage, CCObject* target, void* selector);
    void setToggled(bool toggled);
    bool getToggled() const;
};

} // namespace geode