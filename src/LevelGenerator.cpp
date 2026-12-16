#include "LevelGenerator.h"
#include "NIMClient.h"
#include "LevelBuilder.h"

#include <geode.hpp>
#include <Geode/utils/string.hpp>

using namespace geode;

namespace nim {

LevelGeneratorPopup* LevelGeneratorPopup::create() {
    auto ret = new LevelGeneratorPopup();
    if (ret->init()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool LevelGeneratorPopup::init() {
    if (!FLAlertLayer::init(
            nullptr,
            nullptr,
            "Generate Level",
            "Close",
            "Generate",
            "Create a new Geometry Dash level with NVIDIA NIM.\n"
            "Describe the level you want below, then press Generate."
        )) {
        return false;
    }

    m_promptInput = CCTextInputNode::create(360, 70, "Prompt", "bigFont.fnt");
    m_promptInput->setPosition({0, 40});
    m_promptInput->setPlaceholderText("e.g. a fiery demon-inspired level with moving platforms");
    m_promptInput->setMaxLabelScale(0.7f);
    m_mainLayer->addChild(m_promptInput);

    auto menu = CCMenu::create();
    menu->setPosition({0, -30});

    m_generateBtn = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("Generate with NIM"),
        this,
        menu_selector(LevelGeneratorPopup::onGenerate)
    );
    m_generateBtn->setPosition({0, 0});
    menu->addChild(m_generateBtn);

    m_mainLayer->addChild(menu);

    return true;
}

void LevelGeneratorPopup::onGenerate(CCObject*) {
    if (m_generating) return;

    std::string prompt = m_promptInput->getString();
    if (prompt.empty()) {
        FLAlertLayer::create("Error", "Please enter a level description.", "OK")->show();
        return;
    }

    m_generating = true;
    m_generateBtn->setString("Generating...");
    m_generateBtn->setEnabled(false);

    nim::NIMClient client;
    // The user can configure their API key via the mod settings (see main.cpp).
    // Here we read it from Geode's mod save data.
    auto mod = Mod::get();
    std::string apiKey = mod->getSavedValue<std::string>("nim-api-key", "");
    std::string baseUrl = mod->getSavedValue<std::string>("nim-base-url", "https://integrate.api.nvidia.com");
    std::string model = mod->getSavedValue<std::string>("nim-model", "nvidia/nemotron-4-340b-instruct");

    if (!apiKey.empty()) client.setApiKey(apiKey);
    client.setBaseUrl(baseUrl);
    client.setModel(model);

    // Run generation on a background thread so the game doesn't freeze.
    auto cb = [this, prompt, baseUrl, model, apiKey](nim::CompletionResult result) {
        if (!result.ok) {
            Director::get()->getScheduler()->performFunctionInMainThread([this, result]() {
                m_generating = false;
                m_generateBtn->setString("Generate with NIM");
                m_generateBtn->setEnabled(true);
                std::string msg = "NIM error: " + result.error;
                FLAlertLayer::create("Generation Failed", msg.c_str(), "OK")->show();
            });
            return;
        }

        auto design = nim::parseLevelDesign(result.text);
        if (!design) {
            Director::get()->getScheduler()->performFunctionInMainThread([this, result]() {
                m_generating = false;
                m_generateBtn->setString("Generate with NIM");
                m_generateBtn->setEnabled(true);
                std::string msg = "Could not parse level design from NIM response.\n\nRaw:\n" + result.text.substr(0, 1000);
                FLAlertLayer::create("Parse Failed", msg.c_str(), "OK")->show();
            });
            return;
        }

        bool applied = nim::applyToEditor(*design);
        Director::get()->getScheduler()->performFunctionInMainThread([this, design, applied]() {
            m_generating = false;
            m_generateBtn->setString("Generate with NIM");
            m_generateBtn->setEnabled(true);
            if (applied) {
                std::string msg = "Level \"" + design->name + "\" generated with " +
                                  std::to_string(design->objects.size()) + " objects.";
                FLAlertLayer::create("Level Built", msg.c_str(), "OK")->show();
            } else {
                FLAlertLayer::create("Build Failed", "No editor level is open. Open the level editor first.", "OK")->show();
            }
        });
    };

    // Capture by value for the background thread.
    std::thread([client = std::move(client), prompt, cb = std::move(cb)]() mutable {
        auto result = client.generateLevelDesign(prompt, 1500, 0.7);
        cb(result);
    }).detach();
}

void LevelGeneratorPopup::onClose(CCObject*) {
    this->removeFromParentAndCleanup(true);
}

} // namespace nim
