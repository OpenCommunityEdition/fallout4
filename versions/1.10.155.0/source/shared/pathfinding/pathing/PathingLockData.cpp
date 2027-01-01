#include "bsmain/bspointerhandle.h"
#include "bspathfinding/bspathingdoor.h"
#include "bspathfinding/bspathinglockdata.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/pathing/pathinglockdata.h"

PathingLockData::PathingLockData() : bRespectMinUse(true) {}

PathingLockData::~PathingLockData() {}

bool PathingLockData::CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &aspDoor) const {
    float fValue = 0.0f;
    return CanTraverse(aspDoor, fValue);
}

bool PathingLockData::CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &aspDoor, float &arRetCost) const {
    bool bResult = false;
    return CanTraverse(aspDoor, arRetCost, bResult);
}
