#include "bspathfinding/imovementinterface.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/imovementselectidle.h"
#include "bspathfinding/ipathfollowerstate.h"
#include "bspathfinding/movementplanneragentreturndata.h"
#include "bspathfinding/movementtweeneragentoutputdata.h"
#include "bspathfinding/pathfollowerstateplayidle.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

PathFollowerStatePlayIdle::PathFollowerStatePlayIdle() : eState(STATE_IDLE) {}

PathFollowerStatePlayIdle::~PathFollowerStatePlayIdle() {}

void PathFollowerStatePlayIdle::Init(const PathFollowerStateUpdateData &arData,
                                     const BSTSmartPointer<PathIdleData, BSTSmartPointerIntrusiveRefCount> &aspIdleData,
                                     const BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> &aspIdleResult) {
    Init(arData, aspIdleData, NiPoint3::ZERO, 0.0f, aspIdleResult);
}

IPathFollowerState::PATH_FOLLOWER_STATE_RESULT PathFollowerStatePlayIdle::Update(const PathFollowerStateUpdateData &arData,
    MovementPlannerAgentReturnDataSmallDelta &, MovementTweenerAgentOutputData &) {
    switch (eState) {
    case STATE_IDLE:
        return PATH_FOLLOWER_STATE_RESULT_CONTINUE;
    case STATE_PLAYING:
        return PATH_FOLLOWER_STATE_RESULT_CONTINUE;
    case STATE_DONE:
        return PATH_FOLLOWER_STATE_RESULT_DONE;
    case STATE_PLAYED:
        if (arData.pRegisterInterface) {
            IMovementSelectIdle *pselectIdle = static_cast<IMovementSelectIdle *>(arData.pRegisterInterface->GetInterface(IMovementSelectIdle::TypeString));
            if (pselectIdle && pselectIdle->IsWaitingForIdle())
                return PATH_FOLLOWER_STATE_RESULT_CONTINUE;
        }
        eState = STATE_DONE;
        return PATH_FOLLOWER_STATE_RESULT_DONE;
    case STATE_PLAYED_WAITING_ONE_FRAME:
        eState = STATE_PLAYED;
        return PATH_FOLLOWER_STATE_RESULT_CONTINUE;
    }
    return PATH_FOLLOWER_STATE_RESULT_CONTINUE;
}
