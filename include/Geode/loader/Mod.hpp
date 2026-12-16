#pragma once

namespace geode {

class Mod {
public:
    static Mod* get();
    template<typename T> T getSavedValue(const std::string& key, T defaultValue) { return defaultValue; }
    template<typename T> void setSavedValue(const std::string& key, T value) {}
};

} // namespace geode