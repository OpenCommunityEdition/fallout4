#include "bssystem/bstsmartpointer.h"
#include "shared/tesforms/character/bgsscenephase.local.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

namespace {

ScenePhaseResultsCallBack::ScenePhaseResultsCallBack() : uiSceneFormID(0), uiPhaseID(0) {}

ScenePhaseResultsCallBack::ScenePhaseResultsCallBack(unsigned int auiSceneFormID, unsigned int auiPhaseID) : uiSceneFormID(auiSceneFormID), uiPhaseID(auiPhaseID) {}

}  // namespace
