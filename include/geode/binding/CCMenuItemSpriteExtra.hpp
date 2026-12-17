#pragma once

namespace geode {

class CCMenuItemSpriteExtra : public CCNode {
public:
    static CCMenuItemSpriteExtra* create(CCNode* normalImage, CCObject* target, void* selector) { return new CCMenuItemSpriteExtra(); }
    static CCMenuItemSpriteExtra* create(CCNode* normalImage, CCNode* selectedImage, CCObject* target, void* selector) { return new CCMenuItemSpriteExtra(); }
    void setPosition(float x, float y) {}
    void setScale(float scale) {}
    void setTarget(CCObject* target) {}
    void setSelector(void* selector) {}
};

} // namespace geode