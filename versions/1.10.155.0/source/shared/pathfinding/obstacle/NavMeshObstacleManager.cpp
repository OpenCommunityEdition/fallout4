#include "bscore/bscoretypes.h"
#include "bscore/bsreadwritelock.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/idebugtext.h"
#include "bsmenu/idebugtextdefs.h"
#include "bspathfinding/bsnavmeshobstacledata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/pathfinding/obstacle/navmeshobstaclemanager.h"
#include "shared/pathfinding/obstacle/navmeshobstaclemanager.local.h"
#include "shared/pathfinding/obstacle/navmeshobstacletask.h"

namespace { extern BSReadWriteLock UpdateLock; }

SettingT<INISettingCollection> bBackgroundNavmeshUpdate("bBackgroundNavmeshUpdate:Pathfinding", true);
SettingT<INISettingCollection> fObstacleUpdateDeltaWhenMoving("fObstacleUpdateDeltaWhenMoving:Pathfinding", 1.0f);
SettingT<INISettingCollection> fObstacleUpdateDeltaWhenUnknown("fObstacleUpdateDeltaWhenUnknown:Pathfinding", 5.0f);
SettingT<INISettingCollection> bCutDoors("bCutDoors:Pathfinding", true);

namespace {

SettingT<INISettingCollection> fObstacleManagerMinHeightS("fObstacleManagerMinHeight:Pathfinding", 48.0f);
SettingT<INISettingCollection> fObstacleManagerMinWidthS("fObstacleManagerMinWidth:Pathfinding", 16.0f);

}  // namespace

BSContainer::ForEachResult NavMeshObstacleManager::RemoveColObjHelper(const bhkNPCollisionObject *apKey) {
    QInstance().RemoveActivationListener(apKey);
    return BSContainer::Continue;
}

void NavMeshObstacleManager::QueueUpdateAllObstacle() {
    bUpdateAllObstacles = true;
}

void NavMeshObstacleManager::CheckObstaclesMotion() {}

namespace {

BSContainer::ForEachResult ValidateFormID(unsigned int auiFormID, const NiPointer<BSNavmeshReferenceObstacleArray> &arspArray) {
    return BSContainer::Continue;
}

BSContainer::ForEachResult ValidateTask(unsigned int auiValue, const NiPointer<BSNavmeshReferenceObstacleArray> &arPointer) {
    return BSContainer::Continue;
}

DebugTextPrinterFunctor::DebugTextPrinterFunctor(IDebugText *apText) {
    pText = apText;
}

BSContainer::ForEachResult DebugTextPrinterFunctor::operator()(unsigned int auiFormID, ObstacleTaskData *arspArray) {
    arspArray->PrintDebugText(DTL_LEFT, pText);
    return BSContainer::Continue;
}

}  // namespace

NavMeshObstacleManagerAutoLock::NavMeshObstacleManagerAutoLock() {
    UpdateLock.LockForRead();
}

NavMeshObstacleManagerAutoLock::~NavMeshObstacleManagerAutoLock() {
    UpdateLock.UnlockRead();
}
