#include <Geode/Geode.hpp>

using namespace geode;

class NIMLevelBuilderMod : public geode::Mod {
public:
    bool onLoad() override {
        log::info("nim-level-builder loaded");
        return true;
    }
};

GEODE_DEFINE_MODULE(NIMLevelBuilderMod)
