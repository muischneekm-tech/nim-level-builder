#pragma once

namespace geode {

class CCLabel : public CCNode {
public:
    static CCLabel* create() { return new CCLabel(); }
    static CCLabel* create(const std::string& text, const std::string& font) { return new CCLabel(); }
};

} // namespace geode