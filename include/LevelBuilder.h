#pragma once

#include <Geode/Geode.hpp>
#include <string>
#include <vector>
#include <optional>

namespace nim {

// A single parsed level object from NIM's design.
struct LevelObject {
    int id = 1;            // GD object id
    int x = 0;
    int y = 0;
    int rotation = 0;
    int scale = 1;
    int color1 = 0;        // primary color id
    int color2 = 0;        // secondary color id
    bool flipped = false;
};

// A parsed trigger.
struct LevelTrigger {
    int id = 1001;         // trigger object id
    int x = 0;
    int y = 0;
    int targetGroup = 1;   // group id this trigger affects
};

// The full level design returned by NIM.
struct LevelDesign {
    std::string name;
    std::string description;
    std::vector<LevelObject> objects;
    std::vector<LevelTrigger> triggers;
};

// Parses NIM's raw JSON text into a LevelDesign. Returns nullopt on failure.
std::optional<LevelDesign> parseLevelDesign(const std::string& jsonText);

// Applies a parsed LevelDesign to the currently open editor level.
// Requires Geode's editor layer to be active.
bool applyToEditor(LevelDesign const& design);

} // namespace nim
