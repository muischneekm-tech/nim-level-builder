#pragma once

namespace cocos {

class CCObject {
public:
    virtual ~CCObject() {}
};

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

class CCScene : public CCNode {
public:
    static CCScene* create() { return new CCScene(); }
};

class CCDirector {
public:
    static CCDirector* sharedDirector() { return new CCDirector(); }
    CCScene* getRunningScene() { return new CCScene(); }
    CCSize getWinSize() { return CCSize(0, 0); }
    void runWithScene(CCScene* scene) {}
    void pushScene(CCScene* scene) {}
    void replaceScene(CCScene* scene) {}
    void popScene() {}
};

class CCSize {
public:
    float width = 0, height = 0;
    CCSize(float w = 0, float h = 0) : width(w), height(h) {}
};

} // namespace cocos