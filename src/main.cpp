#include <Geode/Geode.hpp>
#include <Geode/loader/Event.hpp>

#include "NIMClient.h"
#include "LevelGenerator.h"

using namespace geode;

namespace nim {

class NIMLevelBuilderMod : public geode::Mod {
public:
    // Called once when the mod loads.
    bool onLoad() override {
        log::info("nim-level-builder loaded");

        // Hook the main menu to add a "Generate Level" button.
        auto menu = CCDirector::sharedDirector()->getRunningScene();
        if (auto* mainLayer = typeinfo_cast<MainLayer*>(menu)) {
            this->addMainMenuButton(mainLayer);
        }

        return true;
    }

private:
    void addMainMenuButton(MainLayer* layer) {
        // Find a good anchor point near the bottom-right of the main menu.
        auto winSize = CCDirector::sharedDirector()->getWinSize();

        auto btn = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("NIM: Build Level"),
            this,
            menu_selector(NIMLevelBuilderMod::onOpenGenerator)
        );
        btn->setPosition({winSize.width - 110.f, 40.f});

        auto menu = CCMenu::create();
        menu->setPosition({0, 0});
        menu->addChild(btn);
        layer->addChild(menu, 10);
    }

    void onOpenGenerator(CCObject*) {
        LevelGeneratorPopup::create()->show();
    }
};

}

GEODE_DEFINE_MODULE(nim::NIMLevelBuilderMod)
