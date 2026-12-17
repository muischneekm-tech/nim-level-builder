#pragma once

namespace geode {

class CCScene : public CCNode {
public:
    static CCScene* create() { return new CCScene(); }
};

} // namespace geode