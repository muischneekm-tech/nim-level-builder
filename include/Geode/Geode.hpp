#pragma once

#include <string>
#include <functional>
#include <vector>
#include <map>

namespace geode {

// Logging
namespace log {
    inline void info(const std::string& msg) {}
    inline void warn(const std::string& msg) {}
    inline void error(const std::string& msg) {}
}

// Base classes
class CCObject {
public:
    virtual ~CCObject() {}
};

class CCNode : public CCObject {
public:
    static CCNode* create() { return new CCNode(); }
    void setPosition(float x, float y) {}
    void setScale(float s) {}
    void addChild(CCNode* child) {}
    void setVisible(bool v) {}
    bool isVisible() const { return true; }
};

class CCSize {
public:
    float width = 0, height = 0;
    CCSize(float w = 0, float h = 0) : width(w), height(h) {}
};

class CCPoint {
public:
    float x = 0, y = 0;
    CCPoint(float x = 0, float y = 0) : x(x), y(y) {}
};

class CCScene : public CCNode {
public:
    static CCScene* create() { return new CCScene(); }
};

class CCDirector {
public:
    static CCDirector* sharedDirector() { return new CCDirector(); }
    CCScene* getRunningScene() { return new CCScene(); }
    CCSize getWinSize() { return CCSize(800, 600); }
    void pushScene(CCScene* scene) {}
};

class CCMenu : public CCNode {
public:
    static CCMenu* create() { return new CCMenu(); }
    static CCMenu* create(CCNode* item) { return new CCMenu(); }
    void addChild(CCNode* child) {}
};

class CCMenuItem : public CCNode {
public:
    static CCMenuItem* create(CCObject* target, void* selector) { return new CCMenuItem(); }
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

class ButtonSprite : public CCNode {
public:
    static ButtonSprite* create(const std::string& text) { return new ButtonSprite(); }
    static ButtonSprite* create(const std::string& text, float scale) { return new ButtonSprite(); }
};

class Button : public CCNode {
public:
    static Button* create(const std::string& text, CCObject* target, void* selector) { return new Button(); }
};

class FLAlertLayer : public CCNode {
public:
    static FLAlertLayer* create(CCObject* target, void* selector, const std::string& title, const std::string& button1, const std::string& button2, const std::string& text) { return new FLAlertLayer(); }
    bool init(CCObject* target, void* selector, const std::string& title, const std::string& button1, const std::string& button2, const std::string& text) { return true; }
};

class CCTextInputNode : public CCNode {
public:
    static CCTextInputNode* create(int width, int height, const std::string& font, const std::string& placeholder) { return new CCTextInputNode(); }
    void setPosition(float x, float y) {}
    void setPlaceholderText(const std::string& text) {}
    void setMaxLabelScale(float scale) {}
    std::string getString() const { return ""; }
};

class Menu : public CCNode {
public:
    static Menu* create() { return new Menu(); }
    void addChild(CCNode* child) {}
};

class Layer : public CCNode {
public:
    static Layer* create() { return new Layer(); }
};

class Scene : public Layer {
public:
    static Scene* create() { return new Scene(); }
};

class Loader {
public:
    static Loader* get() { return new Loader(); }
    template<typename T> T* get() { return nullptr; }
};

template<typename T>
class Hook {
public:
    static T* create(void* addr, T detour) { return nullptr; }
    void enable() {}
    void disable() {}
};

template<typename T>
class Modify {
public:
    static T* apply(T* instance) { return instance; }
};

template<typename T>
using Ref = T*;

class Mod {
public:
    virtual ~Mod() {}
    virtual bool onLoad() { return false; }
    template<typename T> T getSavedValue(const std::string& key, T defaultValue) { return defaultValue; }
    template<typename T> void setSavedValue(const std::string& key, T value) {}
};

#define GEODE_DEFINE_MODULE(CLASS) \
    namespace geode { \
        inline Mod* createMod() { return new CLASS(); } \
    }

} // namespace geode