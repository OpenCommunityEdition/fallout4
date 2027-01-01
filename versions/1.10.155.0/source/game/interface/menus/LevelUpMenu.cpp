#include "bsmain/xinisetting.h"
#include "game/interface/menus/levelupmenu.h"

SettingT<INISettingCollection> fPipboyGridMoveSpeed("fPipboyGridMoveSpeed:Pipboy", 600.0f);
SettingT<INISettingCollection> fPipboyGridZoomSpeed("fPipboyGridZoomSpeed:Pipboy", 2.0f);
SettingT<INISettingCollection> fPipboyGridZoomWheelSpeed("fPipboyGridZoomWheelSpeed:Pipboy", 2.0f);
SettingT<INISettingCollection> bTEMPGridRowsByLevel("bTEMPGridRowsByLevel:Pipboy", false);

void LevelUpMenu::StopPerkSound() {
    hPerkSound.Stop();
}
