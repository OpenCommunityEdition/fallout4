#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/imenu.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/playercharacter.h"
#include "game/interface/menus/pausemenu.h"
#include "game/interface/menus/pausemenu.local.h"
#include "game/interface/menus/startmenubase.h"
#include "game/interface/uimessagedata.h"
#include "game/interface/uisaveloadmanager.h"
#include "game/savegame/bgssaveloadmanager.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/ai/actorvalue.h"

#undef BS_FILE
#define BS_FILE "Interface\\Menus\\PauseMenu.cpp"
extern BGSSaveLoadManager *pSaveLoadManager;
extern SettingT<INISettingCollection> fLoadGameFadeSecs;
namespace SendUIMessage { void StartLoadingScreenFade(bool abFadeOut, float afFadeDuration, IFadeDoneCallback *apCallback, float afMinSeconds); }
namespace InterfaceStrings { const BSFixedString &QPauseMenu(); }

SettingT<INISettingCollection> fLoadGameFadeSecs("fLoadGameFadeSecs:General", 1.0f);
SettingT<INISettingCollection> bSaveGameOnQuitToMainMenu("bSaveGameOnQuitToMainMenu:General", true);

namespace nsPauseMenu {

BSFixedString TogglePauseFS("TogglePauseFS");

PopulateHelpFunctor::PopulateHelpFunctor(Scaleform::GFx::Movie &arMovie, Scaleform::GFx::Value &arHelpTopicList) : rMovie(arMovie),
                                         rHelpTopicList(arHelpTopicList), uiHelpIndex(0) {}

UserDisengagedCallback::UserDisengagedCallback() {}

}  // namespace nsPauseMenu

void PauseMenu::InitMainList() {
    AutoMemContext tempMemContext(MC_UI_SYSTEM, true, BS_FILE, 323);
    Scaleform::GFx::Value propsList[7];
    propsList[0].SetBoolean(true);
    propsList[1].SetBoolean(false);
    propsList[2].SetBoolean(false);
    propsList[3].SetBoolean(false);
    propsList[4].SetBoolean(pSaveLoadManager && pSaveLoadManager->IsSavingAllowed()
        && pPlayer->GetDifficultyLevel() != DIFFICULTY_TRUE_SURVIVAL);
    propsList[5].SetBoolean(pSaveLoadManager && pSaveLoadManager->IsLoadingAllowed());
    propsList[6].SetBoolean(true);
    if (!MenuObj.IsUndefined())
        MenuObj.Invoke("InitList", 0, propsList, 7);
}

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

void PauseMenu::OnBackOutFromLoadGame(bool aToMainState) {
    AutoMemContext tempMemContext(MC_UI_SYSTEM, true, BS_FILE, 741);
    SetMenuCanBeVisible(true);
    HideScreen3D = true;
    SendUIMessage::StartLoadingScreenFade(false, fLoadGameFadeSecs.uValue.f, 0, 0.0f);
    if (aToMainState)
        MenuObj.Invoke("ReturnToMainState", 0);
    else
        MenuObj.Invoke("BackOutFromLoadGame", 0);
}

namespace {

ExitSurvivalModeCallback::ExitSurvivalModeCallback(DifficultyLevel aeNewDifficulty) : eNewDifficulty(aeNewDifficulty) {}

}  // namespace
