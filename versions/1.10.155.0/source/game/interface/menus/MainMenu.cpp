#include "bscore/bsstring.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/bsuimessagedata.h"
#include "bsmovie/movieplayer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/gameenums.h"
#include "game/interface/menus/mainmenu.h"
#include "game/interface/menus/mainmenu.local.h"
#include "game/interface/uimessagedata.h"
#include "game/interface/uisaveloadmanager.h"
#include "game/misc/main.h"

extern MoviePlayer *pMoviePlayer;
namespace LoginFunctions { extern int iAuthResult; }
namespace AppResourceCaching { void Pause(); }
namespace nsMainMenu { extern bool MenuReadyForInput; }
namespace InterfaceStrings { const BSFixedString &QMainMenu(); }
namespace LoginFunctions { extern BSStringT<char, -1, DynamicMemoryManagementPol> strEnteredText; }
namespace LoginFunctions { extern bool bUsingVirtualKeyboard; }
namespace LoginFunctions { void PopulateEmail(const char *); }
namespace LoginFunctions { void RequestEulaDocs(); }
namespace LoginFunctions { extern bool bNeedEula; }
namespace LoginFunctions { extern bool bIsAccountLinked; }
namespace LoginFunctions { void PopulateEULA(); }
namespace LoginFunctions { extern bool bAutoAcceptEula; }
namespace LoginFunctions { void DoLinkedLogin(); }

SettingT<INISettingCollection> sCharGenQuest_G("sCharGenQuest:General", "0001ED86");
SettingT<INISettingCollection> bPlayMainMenuMusic("bPlayMainMenuMusic:General", true);
SettingT<INISettingCollection> sMainMenuMusic("sMainMenuMusic:General", "\\Data\\Music\\Special\\MUS_MainTheme.xwm");
SettingT<INISettingCollection> uMainMenuMusicFadeTimeMS("uMainMenuMusicFadeTimeMS:General", 1500u);
SettingT<INISettingCollection> uMainMenuMusicAttnmB("uMainMenuMusicAttnmB:General", 300u);
SettingT<INISettingCollection> uModMenuMusicAttnmB("uMainMenuMusicAttnmB:General", 2000u);
SettingT<INISettingCollection> uMainMenuDelayBeforeAllowSkip("uMainMenuDelayBeforeAllowSkip:General", 5000u);
SettingT<INISettingCollection> bTEMPEnableMainMenuBink("bEnableMainMenuBink:General", true);
SettingT<INISettingCollection> bShowCrewOnMainMenu("bShowCrewOnMainMenu", true);
SettingT<INISettingCollection> sGamerIconTextureName("sGamerIconTextureName:General", "BGSUserIcon");
SettingT<INISettingCollection> sMenuStartSoundFile("sMenuNewGameSoundFile:General", "Sound\\FX\\UI\\UI_Start_01.wav");
SettingT<INISettingCollection> sMenuNewGameSoundFile("sMenuNewGameSoundFile:General", "Sound\\FX\\UI\\UI_Start_NewGame_01.wav");
SettingT<INISettingCollection> sBNetDeveloperEmail("sDeveloperEmail:Bethesda.net", "");
SettingT<INISettingCollection> bAutoSkipMainMenuLogin("bAutoSkipMainMenuLogin:Bethesda.net", true);

namespace nsMainMenu {

void DeviceSelectCallback::operator()(char acValue) {}

NoDurangoUserSignedInCallback::NoDurangoUserSignedInCallback() {}

DLCChanged_ConfirmResetCallback::DLCChanged_ConfirmResetCallback(MainMenu *apThisMenu) : pThisMenu(apThisMenu) {}

}  // namespace nsMainMenu

namespace LoginFunctions {

void PopulateEmailCallback(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestId, const char *apString1, const char *apString2) {
    if (aeResult == BSPlatform::BNET_SUCCESS)
        PopulateEmail(apString1);
    RequestEulaDocs();
}

bool ProcessAuthResult() {
    return (iAuthResult == 0) ? true : false;
}

void FirstPartyLinkCallback(BSPlatform::BNetResult aeBNetResult, unsigned __int64 aiValue) {
    if (aeBNetResult == BSPlatform::BNET_SUCCESS) {
        bIsAccountLinked = true;
        if (bNeedEula != static_cast<unsigned char>(aeBNetResult))
            PopulateEULA();
        else if (bAutoAcceptEula)
            DoLinkedLogin();
    }
}

void VirtualKeyboardDone(void *apBuffer, const char *apString) {
    strEnteredText.Set(apString, 0);
    bUsingVirtualKeyboard = true;
}

}  // namespace LoginFunctions

void MainMenu::CloseMenuBink() {
    if (pMoviePlayer)
        pMoviePlayer->Stop();
}

void MainMenu::UserValidatedCB(bool abOperationResult) {
    BSUIMessageData::SendUIStringBoolMessage(InterfaceStrings::QMainMenu(), UIMT_USER_EVENT, ValidateUserFinishedFS, abOperationResult);
}

void MainMenu::LoadSavesCB(bool abOperationResult) {
    BSUIMessageData::SendUIStringBoolMessage(InterfaceStrings::QMainMenu(), UIMT_USER_EVENT, LoadSaveListFinishedFS, abOperationResult);
}

void MainMenu::OnNewUser() {}

void MainMenu::OnUserRemoved() {}

void MainMenu::WarnMinimumDiskSpaceNotMet() {}

void MainMenu::OnNewPress() {
    NotifyMenuOfNewGame();
}

void MainMenu::DoLoadGame(int aiSaveIndex) {
    AppResourceCaching::Pause();
    eMainMenuExitCondition = MMEC_LOAD_GAME;
    Main::DoBeforeNewOrLoad();
    UISaveLoadManager::QInstance().LoadSavedGame(aiSaveIndex);
}

bool MainMenu::GetIsMenuReady() const {
    return nsMainMenu::MenuReadyForInput;
}
