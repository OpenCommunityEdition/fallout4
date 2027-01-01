#include "bssystem/bstsmartpointer.h"
#include "shared/tesforms/character/bgssceneactiontimer.local.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

namespace {

SceneActionResultsCallBack::SceneActionResultsCallBack() : uiSceneFormID(0), uiActionId(0) {}

SceneActionResultsCallBack::SceneActionResultsCallBack(unsigned int auiSceneFormID, unsigned int auiActionID) : uiSceneFormID(auiSceneFormID), uiActionId(auiActionID) {}

}  // namespace
