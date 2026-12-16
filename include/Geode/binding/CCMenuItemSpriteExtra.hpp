#pragma once

#include <Geode/Geode.hpp>

namespace geode {

class CCMenuItemSpriteExtra : public CCObject {
public:
    static CCMenuItemSpriteExtra* create(CCObject* target, SEL_MenuHandler selector);
    static CCMenuItemSpriteExtra* create(CCNode* normalImage, CCObject* target, SEL_MenuHandler selector);
    static CCMenuItemSpriteExtra* create(CCNode* normalImage, CCNode* selectedImage, CCObject* target, SEL_MenuHandler selector);
    
    void setPosition(const CCPoint& pos);
    CCPoint getPosition() const;
    void setScale(float scale);
    float getScale() const;
    void setTarget(CCObject* target);
    void setSelector(SEL_MenuHandler selector);
};

} // namespace geode