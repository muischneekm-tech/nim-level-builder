#pragma once

namespace geode {

class CCLabel : public CCNode {
public:
    static CCLabel* create(const std::string& text, const std::string& font, float width);
};

} // namespace geode