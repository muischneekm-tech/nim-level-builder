#pragma once

#include <Geode/Geode.hpp>

namespace nim {

// Popup that lets the user enter a prompt and generate a level via NVIDIA NIM.
class LevelGeneratorPopup : public geode::FLAlertLayer {
public:
    static LevelGeneratorPopup* create();

    bool init() override;

protected:
    void onGenerate(geode::CCObject* sender);
    void onClose(geode::CCObject* sender);

private:
    geode::CCTextInputNode* m_promptInput = nullptr;
    geode::CCMenuItemSpriteExtra* m_generateBtn = nullptr;
    bool m_generating = false;
};

} // namespace nim
