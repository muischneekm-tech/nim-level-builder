#pragma once

namespace geode {

class CCNode : public CCObject {
public:
    static CCNode* create() { return new CCNode(); }
    void setPosition(float x, float y) {}
    void setRotation(float r) {}
    void setScale(float s) {}
    void setColor(float r, float g, float b) {}
    void setOpacity(float a) {}
    void setVisible(bool v) {}
    void setAnchorPoint(float x, float y) {}
    void addChild(CCNode* child) {}
    void removeFromParent() {}
};

} // namespace geode