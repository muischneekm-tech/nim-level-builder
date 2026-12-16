#pragma once

namespace geode {

class ButtonSprite : public CCNode {
public:
    static ButtonSprite* create(const std::string& text);
};

} // namespace geode