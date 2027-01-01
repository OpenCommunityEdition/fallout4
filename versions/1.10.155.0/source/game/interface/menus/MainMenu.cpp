#include "bsmain/xinisetting.h"
#include "bsmovie/movieplayer.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/menus/mainmenu.h"
#include "game/interface/menus/mainmenu.local.h"
#include "game/interface/uimessagedata.h"

extern MoviePlayer *pMoviePlayer;
namespace LoginFunctions { extern int iAuthResult; }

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

NoDurangoUserSignedInCallback::NoDurangoUserSignedInCallback() {}

DLCChanged_ConfirmResetCallback::DLCChanged_ConfirmResetCallback(MainMenu *apThisMenu) : pThisMenu(apThisMenu) {}

}  // namespace nsMainMenu

namespace LoginFunctions {

bool ProcessAuthResult() {
    return (iAuthResult == 0) ? true : false;
}

}  // namespace LoginFunctions

void MainMenu::CloseMenuBink() {
    if (pMoviePlayer)
        pMoviePlayer->Stop();
}

void MainMenu::OnNewUser() {}

void MainMenu::OnUserRemoved() {}

void MainMenu::WarnMinimumDiskSpaceNotMet() {}

void MainMenu::OnNewPress() {
    NotifyMenuOfNewGame();
}
