#include "bsmain/xinisetting.h"
#include "game/interface/menus/startmenubase.h"

SettingT<INISettingCollection> sMenuOKSoundFile("sMenuOKSoundFile:General", "Sound\\FX\\UI\\General\\UI_General_OK.wav");
SettingT<INISettingCollection> sMenuCancelSoundFile("sMenuCancelSoundFile:General", "Sound\\FX\\UI\\General\\UI_General_Cancel.wav");
SettingT<INISettingCollection> sMenuFocusSoundFile("sMenuFocusSoundFile:General", "Sound\\FX\\UI\\General\\UI_General_Focus.wav");
SettingT<INISettingCollection> uMenuPreESMAttenmB("uMenuPreESMAttenmB:General", 1000u);
SettingT<INISettingCollection> uScreenshotSlowDelayTimer("uScreenshotSlowDelayTimer:General", 5000u);
SettingT<INISettingCollection> uScreenshotFastDelayTimer("uScreenshotFastDelayTimer:General", 200u);

void StartMenuBase::OnDisabledLoadPress() {}
