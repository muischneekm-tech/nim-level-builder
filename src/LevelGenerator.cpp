#include "LevelGenerator.h"
#include <Geode/Geode.hpp>

using namespace geode;

namespace nim {

LevelGeneratorPopup* LevelGeneratorPopup::create() {
    auto ret = new LevelGeneratorPopup();
    if (ret->init()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool LevelGeneratorPopup::init() {
    if (!FLAlertLayer::create(
            nullptr,
            nullptr,
            "NIM Level Builder",
            "Close",
            "OK",
            "NVIDIA NIM Level Builder\nConfigure your API key in mod settings."
        )) {
        return false;
    }
    return true;
}

} // namespace nim