#include "bsmain/xinisetting.h"
#include "bsmenu/imenu.h"
#include "game/interface/menus/gamemenubase.h"
#include "game/interface/menus/startmenubase.h"
#include "game/interface/uisaveloadmanager.h"
#include "game/misc/main.h"
#include "game/savegame/bgssaveloadmanager.h"
#include "scaleform/gfx/gfx_player.h"

extern Main *appMain;
extern BGSSaveLoadManager *pSaveLoadManager;

SettingT<INISettingCollection> sMenuOKSoundFile("sMenuOKSoundFile:General", "Sound\\FX\\UI\\General\\UI_General_OK.wav");
SettingT<INISettingCollection> sMenuCancelSoundFile("sMenuCancelSoundFile:General", "Sound\\FX\\UI\\General\\UI_General_Cancel.wav");
SettingT<INISettingCollection> sMenuFocusSoundFile("sMenuFocusSoundFile:General", "Sound\\FX\\UI\\General\\UI_General_Focus.wav");
SettingT<INISettingCollection> uMenuPreESMAttenmB("uMenuPreESMAttenmB:General", 1000u);
SettingT<INISettingCollection> uScreenshotSlowDelayTimer("uScreenshotSlowDelayTimer:General", 5000u);
SettingT<INISettingCollection> uScreenshotFastDelayTimer("uScreenshotFastDelayTimer:General", 200u);

void StartMenuBase::PreDisplay() {
    UpdateModManager_RenderLock();
}

void StartMenuBase::PopulateSaveLoadList() {
    UISaveLoadManager::QInstance().StartSaveLoadListLoading(pMenu_S->pUIMovie, pMenu_S->SaveLoadPanelObj, false);
}

void StartMenuBase::PopulateSaveLoadListForContinueCharacter() {
    UISaveLoadManager::QInstance().StartSaveLoadListLoading(pMenu_S->pUIMovie, pMenu_S->SaveLoadPanelObj, true);
}

void StartMenuBase::OnDisabledLoadPress() {}

void StartMenuBase::QuitToDesktop() {
    appMain->RequestQuitGame();
}

bool StartMenuBase::GetIsMenuReady() const {
    return true;
}

bool StartMenuBase::GetHasSavedGames() const {
    return pSaveLoadManager && pSaveLoadManager->HasSaveGames();
}
