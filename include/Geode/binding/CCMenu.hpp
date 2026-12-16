#pragma once

namespace geode {

class CCMenu {
public:
    static CCMenu* create() { return new CCMenu(); }
    void addChild(CCNode* node) {}
};

class CCMenuItemSpriteExtra : public CCNode {
public:
    static CCMenuItemSpriteExtra* create(CCNode* normalImage, CCObject* target, void* selector) { return new CCMenuItemSpriteExtra(); }
    static CCMenuItemSpriteExtra* create(CCNode* normalImage, CCNode* selectedImage, CCObject* target, void* selector) { return new CCMenuItemSpriteExtra(); }
    void setPosition(float x, float y) {}
    void setScale(float scale) {}
    void setTarget(CCObject* target) {}
    void setSelector(void* selector) {}
};

class CCMenuItemToggler : public CCMenuItemSpriteExtra {
public:
    static CCMenuItemToggler* create(CCNode* normalImage, CCObject* target, void* selector) { return new CCMenuItemToggler(); }
    void setToggled(bool toggled) {}
    bool getToggled() const { return false; }
};

} // namespace geode