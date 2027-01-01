#include "bspathfinding/imovementselectidle.h"
#include "bspathfinding/ipathfollowerstate.h"
#include "bspathfinding/pathfollowerstateplayidle.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

PathFollowerStatePlayIdle::PathFollowerStatePlayIdle() {
    spIdleData = 0;
    eState = STATE_IDLE;
}

PathFollowerStatePlayIdle::~PathFollowerStatePlayIdle() {}

void PathFollowerStatePlayIdle::Init(const PathFollowerStateUpdateData &arData,
                                     const BSTSmartPointer<PathIdleData, BSTSmartPointerIntrusiveRefCount> &aspIdleData,
                                     const BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> &aspIdleResult) {
    Init(arData, aspIdleData, NiPoint3::ZERO, 0.0f, aspIdleResult);
}
