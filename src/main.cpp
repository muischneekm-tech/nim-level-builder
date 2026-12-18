#include "main.h"
#include <Geode/Geode.hpp>

using namespace geode;

namespace nim {

NIMLevelBuilderMod::NIMLevelBuilderMod() {
}

bool NIMLevelBuilderMod::onLoad() {
    log::info("nim-level-builder loaded");
    return true;
}

GEODE_DEFINE_MODULE(NIMLevelBuilderMod)

} // namespace nim