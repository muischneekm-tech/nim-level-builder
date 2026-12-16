#include "LevelBuilder.h"
#include <Geode/Geode.hpp>

using namespace geode;

namespace nim {

std::optional<LevelDesign> parseLevelDesign(const std::string& jsonText) {
    (void)jsonText;
    return std::nullopt;
}

bool applyToEditor(LevelDesign const& design) {
    (void)design;
    log::info("nim-level-builder: Editor integration not yet implemented");
    return false;
}

} // namespace nim
