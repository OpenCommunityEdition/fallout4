#include "bsmain/xinisetting.h"
#include "game/interface/hud/hudmodes.h"
#include "game/interface/hud/hudquestnotifications.h"

extern SettingT<INISettingCollection> fQuestFadePerSecond;

HUDQuestVaultBoy::HUDQuestVaultBoy(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes::QQuestUpdateModesA()), QueueUnloadSwfAfterFadeOut(false) {
    DisableWidgetDisplay();
    SetFadePerSecond(fQuestFadePerSecond.Float());
}

HUDQuestVaultBoy::~HUDQuestVaultBoy() {}

HUDObjectiveUpdates::~HUDObjectiveUpdates() {}

HUDQuestUpdates::~HUDQuestUpdates() {}
