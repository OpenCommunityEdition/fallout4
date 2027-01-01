#include "bsmain/xinisetting.h"
#include "game/interface/menus/levelupmenu.h"
#include "game/interface/menus/levelupmenu.local.h"
#include "scaleform/gfx/gfx_player.h"

namespace nsLevelUpMenu { extern bool ShouldPlayLevelUpSound; }
namespace nsLevelUpMenu { void ShowMenu(bool); }

SettingT<INISettingCollection> fPipboyGridMoveSpeed("fPipboyGridMoveSpeed:Pipboy", 600.0f);
SettingT<INISettingCollection> fPipboyGridZoomSpeed("fPipboyGridZoomSpeed:Pipboy", 2.0f);
SettingT<INISettingCollection> fPipboyGridZoomWheelSpeed("fPipboyGridZoomWheelSpeed:Pipboy", 2.0f);
SettingT<INISettingCollection> bTEMPGridRowsByLevel("bTEMPGridRowsByLevel:Pipboy", false);

namespace nsLevelUpMenu {

void TriggerLevelUpSound() {
    ShouldPlayLevelUpSound = true;
}

void LevelUpPromptRequest::onPromptPressed() {
    ShowMenu(false);
}

}  // namespace nsLevelUpMenu

void LevelUpMenu::PreDisplay() {
    InitTextures();
}

void LevelUpMenu::StopPerkSound() {
    hPerkSound.Stop();
}

PerkAccumulatorFunc::PerkAccumulatorFunc(Scaleform::GFx::Value &arPerkArray) : rPerkObjArray(arPerkArray) {}
