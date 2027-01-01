#include "bscore/bscrc32.h"
#include "bsmain/bspointerhandle.h"
#include "bspathfinding/bspathingrequest.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/pathfinding/searches/pathingrequestfly.h"
#include "shared/pathfinding/searches/pathingrequestflyaction.h"

PathingRequestFlyAction::PathingRequestFlyAction(const PathingRequestFlyAction &arRequest) : PathingRequestFly(arRequest),
                                                 eActionType(arRequest.eActionType), hTarget(arRequest.hTarget),
                                                 TargetLocation(arRequest.TargetLocation), pFormEntry(arRequest.pFormEntry),
                                                 pFormAction(arRequest.pFormAction), pFormActionFailed(arRequest.pFormActionFailed),
                                                 bDisableCollisionChecks(arRequest.bDisableCollisionChecks),
                                                 uiTargetCollisionGroup(arRequest.uiTargetCollisionGroup) {}

PathingRequestFlyAction &PathingRequestFlyAction::operator=(const PathingRequestFlyAction &arRequest) {
    arRequest.CopyTo(this);
    return *this;
}

void PathingRequestFlyAction::CopyTo(BSPathingRequest *apDest) const {
    static_cast<PathingRequestFlyAction *>(apDest)->eActionType = eActionType;
    static_cast<PathingRequestFlyAction *>(apDest)->hTarget = hTarget;
    static_cast<PathingRequestFlyAction *>(apDest)->TargetLocation = TargetLocation;
    static_cast<PathingRequestFlyAction *>(apDest)->pFormEntry = pFormEntry;
    static_cast<PathingRequestFlyAction *>(apDest)->pFormAction = pFormAction;
    static_cast<PathingRequestFlyAction *>(apDest)->pFormActionFailed = pFormActionFailed;
    static_cast<PathingRequestFlyAction *>(apDest)->bDisableCollisionChecks = bDisableCollisionChecks;
    static_cast<PathingRequestFlyAction *>(apDest)->uiTargetCollisionGroup = uiTargetCollisionGroup;
    PathingRequestFly::CopyTo(apDest);
}

unsigned int PathingRequestFlyAction::GetClassType() {
    static unsigned int icrc = 0;
    if (!icrc)
        BSCRC32::GenerateCRC(icrc, "PathingRequestFlyAction", BSCRC32::FORCE_CASE_NONE, 0);
    return icrc;
}
