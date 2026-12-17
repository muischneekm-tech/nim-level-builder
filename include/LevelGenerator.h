#pragma once

#include <Geode/Geode.hpp>

namespace nim {

class LevelGeneratorPopup : public FLAlertLayer {
public:
    static LevelGeneratorPopup* create();
    bool init();
};

} // namespace nim