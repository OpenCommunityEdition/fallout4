#include "game/interface/hud/hudmodes.h"
#include "game/interface/hud/hudperkvaultboy.h"

HUDPerkVaultBoy::HUDPerkVaultBoy(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes::QPerkVaultBoyModesA()), HUDShowingVaultBoy(false), QueueUnloadSwfAfterFadeOut(false) {
    AddFunction(*this, &HUDPerkVaultBoy::onLastFrame, BSFixedStringCS("onLastFrame"));
    DisableWidgetDisplay();
}

HUDPerkVaultBoy::~HUDPerkVaultBoy() {}
