#include <Geode/Geode.hpp>

using namespace geode;

namespace nim {

class LevelGeneratorPopup : public FLAlertLayer {
public:
    static LevelGeneratorPopup* create() {
        auto ret = new LevelGeneratorPopup();
        if (ret->init()) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }

    bool init() override {
        if (!FLAlertLayer::init(
                nullptr,
                nullptr,
                "NIM Level Builder",
                "Close",
                nullptr,
                "NVIDIA NIM Level Builder\nConfigure your API key in mod settings."
            )) {
            return false;
        }
        return true;
    }
};

} // namespace nim
