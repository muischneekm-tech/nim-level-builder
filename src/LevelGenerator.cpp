#include <Geode/Geode.hpp>

using namespace geode;

namespace nim {

class LevelGeneratorPopup : public FLAlertLayer {
public:
    static LevelGeneratorPopup* create() {
        auto ret = new LevelGeneratorPopup();
        if (ret->init()) {
            return ret;
        }
        delete ret;
        return nullptr;
    }

    bool init() {
        if (!FLAlertLayer::init(
                nullptr,
                nullptr,
                "NIM Level Builder",
                "Close",
                "",
                "NVIDIA NIM Level Builder\nConfigure your API key in mod settings."
            )) {
            return false;
        }
        return true;
    }
};

} // namespace nim