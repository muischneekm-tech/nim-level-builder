#pragma once

#include <Geode/Geode.hpp>

namespace nim {

class LevelGeneratorPopup : public geode::FLAlertLayer {
public:
    static LevelGeneratorPopup* create();
    bool init() override;
};

} // namespace nim
