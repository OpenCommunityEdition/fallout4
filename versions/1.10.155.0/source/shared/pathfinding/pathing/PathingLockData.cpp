#include "bscore/bscrc32.h"
#include "bscore/memorymanager.h"
#include "bsmain/bspointerhandle.h"
#include "bspathfinding/bspathingdoor.h"
#include "bspathfinding/bspathinglockdata.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/pathing/pathinglockdata.h"

PathingLockData::PathingLockData() : bRespectMinUse(true) {}

PathingLockData::~PathingLockData() {}

unsigned int PathingLockData::GetClassType() {
    unsigned int icrc;
    BSCRC32::GenerateCRC(icrc, "PathingLockData", BSCRC32::FORCE_CASE_NONE, 0);
    return icrc;
}

unsigned int PathingLockData::GetType() const {
    unsigned int icrc;
    BSCRC32::GenerateCRC(icrc, "PathingLockData", BSCRC32::FORCE_CASE_NONE, 0);
    return icrc;
}

BSPathingLockData *PathingLockData::Copy() const {
    PathingLockData *pPathingLockData = new PathingLockData;
    pPathingLockData->hActor = hActor;
    pPathingLockData->LockData = LockData;
    return pPathingLockData;
}

bool PathingLockData::CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &aspDoor) const {
    float fValue = 0.0f;
    return CanTraverse(aspDoor, fValue);
}

bool PathingLockData::CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &aspDoor, float &arRetCost) const {
    bool bResult = false;
    return CanTraverse(aspDoor, arRetCost, bResult);
}
