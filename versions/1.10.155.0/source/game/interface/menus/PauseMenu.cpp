#include "bsmain/xinisetting.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/menus/pausemenu.local.h"
#include "game/interface/uimessagedata.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/ai/actorvalue.h"

SettingT<INISettingCollection> fLoadGameFadeSecs("fLoadGameFadeSecs:General", 1.0f);
SettingT<INISettingCollection> bSaveGameOnQuitToMainMenu("bSaveGameOnQuitToMainMenu:General", true);

namespace nsPauseMenu {

PopulateHelpFunctor::PopulateHelpFunctor(Scaleform::GFx::Movie &arMovie, Scaleform::GFx::Value &arHelpTopicList) : rMovie(arMovie), rHelpTopicList(arHelpTopicList), uiHelpIndex(0) {}

UserDisengagedCallback::UserDisengagedCallback() {}

}  // namespace nsPauseMenu

namespace {

ExitSurvivalModeCallback::ExitSurvivalModeCallback(DifficultyLevel aeNewDifficulty) : eNewDifficulty(aeNewDifficulty) {}

}  // namespace
