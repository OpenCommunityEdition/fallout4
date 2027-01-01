#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/imovementpathmanageragent.h"
#include "bspathfinding/imovementquerypathfollowing.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/imovementsetpathfollowing.h"
#include "bspathfinding/movementagentpathfollowervirtual.h"
#include "bspathfinding/movementpathmanagerupdatedata.h"
#include "bspathfinding/movementplanneragentreturndata.h"
#include "bspathfinding/movementplannerupdatedata.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

MovementAgentPathFollowerVirtual::MovementAgentPathFollowerVirtual() : eState(PATH_FOLLOWER_STATE_IDLE), pRegisterInterface(0) {}

void MovementAgentPathFollowerVirtual::Activate() {}

void MovementAgentPathFollowerVirtual::Init(BSPathingStreamRead &arPathingStreamRead) {}

void MovementAgentPathFollowerVirtual::UnregisterWithController() {
    if (pRegisterInterface) {
        pRegisterInterface->UnregisterInterface(IMovementQueryPathFollowing::TypeString);
        pRegisterInterface->UnregisterInterface(IMovementSetPathFollowing::TypeString);
        pRegisterInterface = 0;
    }
}

const BSFixedString &MovementAgentPathFollowerVirtual::GetAgentType() const {
    static BSFixedString typeString("Virtual Path Follower");
    return typeString;
}

const BSFixedString &MovementAgentPathFollowerVirtual::QClassAgentType() {
    static BSFixedString typeString("Virtual Path Follower");
    return typeString;
}

unsigned char MovementAgentPathFollowerVirtual::GetAgentSaveType() const {
    return 14;
}

unsigned char MovementAgentPathFollowerVirtual::QClassAgentSaveType() {
    return 14;
}

const BSFixedString &MovementAgentPathFollowerVirtual::GetPlannerAgentType() const {
    return GetAgentType();
}

const BSFixedString &MovementAgentPathFollowerVirtual::GetPathManagerAgentType() const {
    return GetAgentType();
}

void MovementAgentPathFollowerVirtual::UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta &arMovementPlannerUpdateDataSmallDelta,
                                                        MovementPlannerAgentReturnDataSmallDelta &arMovementPlannerAgentReturnDataSmallDelta) {}

void MovementAgentPathFollowerVirtual::PathManagerUpdate(const MovementPathManagerUpdateData &arMovementPathManagerUpdateData,
                                                         MovementPathManagerAgentReturnData &arMovementPathManagerAgentReturnData) {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> autoLock(Lock);
    arMovementPathManagerAgentReturnData.eResult = MovementPathManagerAgentReturnData::CONTINUE_PATHING;
    if (eState == PATH_FOLLOWER_STATE_PATH_INTERRUPTED)
        arMovementPathManagerAgentReturnData.eResult = MovementPathManagerAgentReturnData::SHOULD_FAIL;
}

void MovementAgentPathFollowerVirtual::AddRestrictionsForRepath(const BSTSmartPointer<BSPathingRequest,
                                                                BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) {}

float MovementAgentPathFollowerVirtual::QCurrentPathParameter() const {
    return 0.0f;
}

bool MovementAgentPathFollowerVirtual::IsMoving() const {
    return IsPathing();
}

bool MovementAgentPathFollowerVirtual::GetCurrentGoalAndRadius(NiPoint3 &arPoint3, float &arValue) const {
    return false;
}

bool MovementAgentPathFollowerVirtual::GetDistanceToCurrentGoal(float &arValue) const {
    return false;
}
