#include "bscore/bsassert.h"
#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscriticalsection.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/idebugtext.h"
#include "bsmenu/idebugtextdefs.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshobstacledata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/pathfinding/obstacle/navmeshobstaclemanager.h"
#include "shared/pathfinding/obstacle/navmeshobstaclemanager.local.h"
#include "shared/pathfinding/obstacle/navmeshobstacletask.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/bsdynamictrishape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#endif

namespace { extern BSReadWriteLock UpdateLock; }
#undef BS_FILE
#define BS_FILE "..\\Shared\\Pathfinding\\Obstacle\\NavMeshObstacleManager.cpp"

SettingT<INISettingCollection> bBackgroundNavmeshUpdate("bBackgroundNavmeshUpdate:Pathfinding", true);
SettingT<INISettingCollection> fObstacleUpdateDeltaWhenMoving("fObstacleUpdateDeltaWhenMoving:Pathfinding", 1.0f);
SettingT<INISettingCollection> fObstacleUpdateDeltaWhenUnknown("fObstacleUpdateDeltaWhenUnknown:Pathfinding", 5.0f);
SettingT<INISettingCollection> bCutDoors("bCutDoors:Pathfinding", true);

namespace {

SettingT<INISettingCollection> fObstacleManagerMinHeightS("fObstacleManagerMinHeight:Pathfinding", 48.0f);
SettingT<INISettingCollection> fObstacleManagerMinWidthS("fObstacleManagerMinWidth:Pathfinding", 16.0f);
BSReadWriteLock UpdateLock;
BSCriticalSection LostCollisionSetLock;
BSSpinLock AddObstaclesLock;
BSSpinLock RemoveObstaclesLock;

}  // namespace

BSContainer::ForEachResult NavMeshObstacleManager::RemoveColObjHelper(const bhkNPCollisionObject *apKey) {
    QInstance().RemoveActivationListener(apKey);
    return BSContainer::Continue;
}

void NavMeshObstacleManager::AddObstacleForReference(TESObjectREFR *apRef) {
    if (apRef && !apRef->CheckFormFlags(0x800) && !apRef->CheckFormFlags(0x20) && apRef->GetFormID()) {
        MEM_CONTEXT saved = etMemContextS;
        etMemContextS = MC_NM_OBSTACLE;
        UpdateLock.LockForWrite();
        AddUnique(QueuedRefsToAddA, *reinterpret_cast<TESObjectREFR *const *>(&apRef));
        UpdateLock.UnlockWrite();
        etMemContextS = saved;
    }
}

void NavMeshObstacleManager::QueueUpdateAllObstacle() {
    bUpdateAllObstacles = true;
}

bool NavMeshObstacleManager::DeleteCurrentTasks() {
    unsigned int icount = ProcessedTasks.QSize();
    for (unsigned int t = 0; t < icount; ++t)
        delete (&ProcessedTasks.GetFirst())[t];
    ProcessedTasks.Clear(true);
    BackgroundTasks.Clear(true);
    return true;
}

void NavMeshObstacleManager::CheckObstaclesMotion() {}

#ifdef BETAVERSION
void NavMeshObstacleManager::RemoveBoundingBox3DNode(const NiPointer<BSNavmeshObstacleData> &aBox) {
    if (spObstacleRootNode && aBox->sp3DNode) {
        spObstacleRootNode->DetachChild(aBox->sp3DNode);
        aBox->sp3DNode = 0;
    }
}
#endif

namespace {

BSContainer::ForEachResult ValidateFormID(unsigned int auiFormID, const NiPointer<BSNavmeshReferenceObstacleArray> &arspArray) {
    BSASSERT(2205, auiFormID == arspArray->SourceFormID, "Map check failed");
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

bool NavMeshObstacleManager::IsDoorInLists(TESObjectREFR *apDoor) const {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> locker(UpdateLock);
    unsigned int found = 0xFFFFFFFF;
    for (unsigned int i = 0; i < QueuedClosedDoorA.QSize() && found == 0xFFFFFFFF; ++i) {
        if ((&QueuedClosedDoorA.GetFirst())[i] == apDoor)
            found = i;
    }
    return found != 0xFFFFFFFF;
}

NavMeshObstacleManagerAutoLock::NavMeshObstacleManagerAutoLock() {
    UpdateLock.LockForRead();
}

NavMeshObstacleManagerAutoLock::~NavMeshObstacleManagerAutoLock() {
    UpdateLock.UnlockRead();
}

void NavMeshObstacleManager::Resume() {
    switch (eState) {
    case OBSTACLE_MANAGER_BACKGROUND_STATE_PAUSE_REQUESTED:
    case OBSTACLE_MANAGER_BACKGROUND_STATE_PAUSED:
        eState = OBSTACLE_MANAGER_BACKGROUND_STATE_PROCESSING_OBSTACLES;
        break;
    }
}
