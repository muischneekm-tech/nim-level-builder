#pragma once

namespace geode {

class Label : public CCNode {
public:
    static Label* create(const std::string& text, const std::string& font, float width);
    void setString(const std::string& text);
};

} // namespace geode