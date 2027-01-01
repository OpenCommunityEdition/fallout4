#include "bscore/bscoretypes.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/idebugtext.h"
#include "bspathfinding/bsnavmeshobstacledata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/pathfinding/obstacle/navmeshobstaclemanager.h"
#include "shared/pathfinding/obstacle/navmeshobstaclemanager.local.h"

SettingT<INISettingCollection> bBackgroundNavmeshUpdate("bBackgroundNavmeshUpdate:Pathfinding", true);
SettingT<INISettingCollection> fObstacleUpdateDeltaWhenMoving("fObstacleUpdateDeltaWhenMoving:Pathfinding", 1.0f);
SettingT<INISettingCollection> fObstacleUpdateDeltaWhenUnknown("fObstacleUpdateDeltaWhenUnknown:Pathfinding", 5.0f);
SettingT<INISettingCollection> bCutDoors("bCutDoors:Pathfinding", true);

namespace {

SettingT<INISettingCollection> fObstacleManagerMinHeightS("fObstacleManagerMinHeight:Pathfinding", 48.0f);
SettingT<INISettingCollection> fObstacleManagerMinWidthS("fObstacleManagerMinWidth:Pathfinding", 16.0f);

}  // namespace

void NavMeshObstacleManager::CheckObstaclesMotion() {}

namespace {

BSContainer::ForEachResult ValidateFormID(unsigned int auiFormID, const NiPointer<BSNavmeshReferenceObstacleArray> &arspArray) {
    return BSContainer::Continue;
}

DebugTextPrinterFunctor::DebugTextPrinterFunctor(IDebugText *apText) {
    pText = apText;
}

}  // namespace
