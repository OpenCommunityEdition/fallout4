#include "bsdevices/bsinputevent.h"
#include "bsdevices/controlmap.h"
#include "bsdevices/usereventdefines.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/imenu.h"
#include "bsmenu/swftocodefunctionhandler.h"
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

StartMenuBase::StartMenuBase() {
    SetFlag(0x8008A09);
    GameDataReady = false;
    bControlsChanged = false;
    ControlMap::QInstance().PushInputContext(UserEvents::ICI_VIRT_CONTROLLER);
    pMenu_S = this;
    QuittingToMainMenu = false;
}

StartMenuBase::~StartMenuBase() {
    pMenu_S = 0;
    ControlMap::QInstance().PopInputContext(UserEvents::ICI_VIRT_CONTROLLER);
    UISaveLoadManager *saveLoadManager = &UISaveLoadManager::QInstance();
    if (saveLoadManager)
        saveLoadManager->Shutdown();
}

void StartMenuBase::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("onContinuePress", 0);
    MapCodeMethodToASFunction("onNewPress", 1);
    MapCodeMethodToASFunction("ContinueGame", 2);
    MapCodeMethodToASFunction("StartNewGame", 3);
    MapCodeMethodToASFunction("RegisterSaveLoadPanel", 4);
    MapCodeMethodToASFunction("PopulateSaveList", 6);
    MapCodeMethodToASFunction("PopulateLoadList", 8);
    MapCodeMethodToASFunction("InitialPopulateLoadList", 5);
    MapCodeMethodToASFunction("FinishSaveGame", 9);
    MapCodeMethodToASFunction("ShowContinueSecondPanel", 10);
    MapCodeMethodToASFunction("FinishLoadGame", 11);
    MapCodeMethodToASFunction("PrepSaveGameScreenshot", 12);
    MapCodeMethodToASFunction("onDisabledLoadPress", 14);
    MapCodeMethodToASFunction("requestLoadGame", 13);
    MapCodeMethodToASFunction("onQuitPress", 15);
    MapCodeMethodToASFunction("PlayOKSound", 16);
    MapCodeMethodToASFunction("PlayCancelSound", 17);
    MapCodeMethodToASFunction("PlayFocusSound", 18);
    MapCodeMethodToASFunction("DeleteSave", 19);
    MapCodeMethodToASFunction("SetBackgroundVisible", 20);
    MapCodeMethodToASFunction("RequestGameplayOptions", 21);
    MapCodeMethodToASFunction("RequestDisplayOptions", 22);
    MapCodeMethodToASFunction("RequestAudioOptions", 23);
    MapCodeMethodToASFunction("RequestInputMappings", 24);
    MapCodeMethodToASFunction("ResetControlsToDefaults", 25);
    MapCodeMethodToASFunction("StartRemapMode", 26);
    MapCodeMethodToASFunction("SaveSettings", 27);
    MapCodeMethodToASFunction("onSettingsValueChange", 28);
    MapCodeMethodToASFunction("onHUDColorUpdate", 29);
    MapCodeMethodToASFunction("onPipboyColorUpdate", 30);
    MapCodeMethodToASFunction("GetShowBethesdaNetOption", 31);
    MapCodeMethodToASFunction("GetShowCreationClubOption", 32);
    MapCodeMethodToASFunction("SetToMenu", 33);
    MapCodeMethodToASFunction("PopulateCharacterList", 7);
    MapCodeMethodToASFunction("SetCurrentCharacter", 34);
    MapCodeMethodToASFunction("IsMainMenuReady", 35);
    MapCodeMethodToASFunction("GetHasSavedGames", 36);
    MapCodeMethodToASFunction("GetCurrentCharacter", 37);
    MapCodeMethodToASFunction("HasMoreThanOneCharacter", 38);
    MapCodeMethodToASFunction("onFinishInit", 39);
    MapCodeMethodToASFunction("endModMusic", 40);
    MapCodeMethodToASFunction("AreModsLoaded", 41);
    MapCodeMethodToASFunction("UseMinimalModMenu", 42);
    MapCodeMethodToASFunction("EnterCreationClub", 43);
    MapCodeMethodToASFunction("onLoginScreenOpen", 44);
    MapCodeMethodToASFunction("onLoginScreenClose", 45);
    MapCodeMethodToASFunction("startEditText", 48);
    MapCodeMethodToASFunction("endEditText", 49);
    MapCodeMethodToASFunction("attemptLogin", 46);
    MapCodeMethodToASFunction("PopulateEULA", 47);
    MapCodeMethodToASFunction("createQuickAccount", 50);
    MapCodeMethodToASFunction("AcceptLegalDoc", 51);
    ModManager_MapCodeObjectFunctions();
}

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

void StartMenuBase::PrepSaveGameScreenshot(int aiSaveIndex, Scaleform::GFx::Value &arSaveEntry) {
    if (UISaveLoadManager::QInstance().PrepSaveGameScreenshot(aiSaveIndex, arSaveEntry, UIST_SCENE))
        SaveLoadPanelObj.Invoke("ShowScreenshot", 0);
}

void StartMenuBase::QuitToDesktop() {
    appMain->RequestQuitGame();
}

bool StartMenuBase::GetIsMenuReady() const {
    return true;
}

bool StartMenuBase::GetHasSavedGames() const {
    return pSaveLoadManager && pSaveLoadManager->HasSaveGames();
}

void StartMenuBase::HandleEvent(const ThumbstickEvent *apEvent) {
    if (apEvent->QIDCode() == 12) {
        float fValue = apEvent->QXValue();
        float fOtherValue = apEvent->QYValue();
        OnRightStickInput(fValue, fOtherValue);
    }
    apEvent->SetHandled_Stop();
}
