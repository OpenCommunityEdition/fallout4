#include "bsmain/xinisetting.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/menus/pausemenu.h"
#include "game/interface/menus/pausemenu.local.h"
#include "game/interface/menus/startmenubase.h"
#include "game/interface/uimessagedata.h"
#include "game/interface/uisaveloadmanager.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/ai/actorvalue.h"

namespace InterfaceStrings { const BSFixedString &QPauseMenu(); }

SettingT<INISettingCollection> fLoadGameFadeSecs("fLoadGameFadeSecs:General", 1.0f);
SettingT<INISettingCollection> bSaveGameOnQuitToMainMenu("bSaveGameOnQuitToMainMenu:General", true);

namespace nsPauseMenu {

PopulateHelpFunctor::PopulateHelpFunctor(Scaleform::GFx::Movie &arMovie, Scaleform::GFx::Value &arHelpTopicList) : rMovie(arMovie),
                                         rHelpTopicList(arHelpTopicList), uiHelpIndex(0) {}

UserDisengagedCallback::UserDisengagedCallback() {}

}  // namespace nsPauseMenu

void PauseMenu::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("PopulateHelpTopics", 53);
    MapCodeMethodToASFunction("RequestHelpTitle", 54);
    MapCodeMethodToASFunction("RequestHelpText", 55);
    MapCodeMethodToASFunction("DoQuicksave", 56);
    MapCodeMethodToASFunction("onQuitToDesktopPress", 57);
    StartMenuBase::MapCodeObjectFunctions();
}

void PauseMenu::DoSaveGame(int aiSaveIndex) {
    if (aiSaveIndex == 0)
        UISaveLoadManager::QInstance().SaveNewGame();
    else
        UISaveLoadManager::QInstance().OverwriteSave(aiSaveIndex - 1);
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QPauseMenu(), UIMT_HIDE);
}

void PauseMenu::DoLoadGame(int aiSaveIndex) {
    HideScreen3D = false;
    SetMenuCanBeVisible(false);
    UISaveLoadManager::QInstance().LoadSavedGame(aiSaveIndex);
}

namespace {

ExitSurvivalModeCallback::ExitSurvivalModeCallback(DifficultyLevel aeNewDifficulty) : eNewDifficulty(aeNewDifficulty) {}

}  // namespace
