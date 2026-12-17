#pragma once

#include <Geode/Geode.hpp>
#include <string>
#include <vector>
#include <optional>

namespace nim {

struct LevelObject {
    int id = 1;
    int x = 0;
    int y = 0;
    int rotation = 0;
    int scale = 1;
    int color1 = 0;
    int color2 = 0;
    bool flipped = false;
};

struct LevelTrigger {
    int id = 1001;
    int x = 0;
    int y = 0;
    int targetGroup = 1;
};

struct LevelDesign {
    std::string name;
    std::string description;
    std::vector<LevelObject> objects;
    std::vector<LevelTrigger> triggers;
};

std::optional<LevelDesign> parseLevelDesign(const std::string& jsonText);
bool applyToEditor(LevelDesign const& design);

} // namespace nim