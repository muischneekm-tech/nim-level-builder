#pragma once

namespace geode {

class Button : public CCNode {
public:
    static Button* create(const std::string& text, CCObject* target, void* selector);
};

} // namespace geode