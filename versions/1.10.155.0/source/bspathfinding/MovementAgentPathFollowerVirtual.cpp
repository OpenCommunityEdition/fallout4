#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/imovementquerypathfollowing.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/imovementsetpathfollowing.h"
#include "bspathfinding/movementagentpathfollowervirtual.h"
#include "bspathfinding/movementplanneragentreturndata.h"
#include "bspathfinding/movementplannerupdatedata.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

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

void MovementAgentPathFollowerVirtual::UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta &arMovementPlannerUpdateDataSmallDelta,
                                                        MovementPlannerAgentReturnDataSmallDelta &arMovementPlannerAgentReturnDataSmallDelta) {}

void MovementAgentPathFollowerVirtual::AddRestrictionsForRepath(const BSTSmartPointer<BSPathingRequest,
                                                                BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) {}

float MovementAgentPathFollowerVirtual::QCurrentPathParameter() const {
    return 0.0f;
}

bool MovementAgentPathFollowerVirtual::GetCurrentGoalAndRadius(NiPoint3 &arPoint3, float &arValue) const {
    return false;
}

bool MovementAgentPathFollowerVirtual::GetDistanceToCurrentGoal(float &arValue) const {
    return false;
}
