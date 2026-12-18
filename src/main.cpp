#include <geode/geode.hpp>

using namespace geode;

namespace nim {

class NIMLevelBuilderMod : public geode::Mod {
public:
    bool onLoad() override {
        log::info("nim-level-builder loaded");
        return true;
    }
};

GEODE_DEFINE_MODULE(NIMLevelBuilderMod)

} // namespace nim