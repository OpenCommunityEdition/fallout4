#include "bsmain/bspointerhandle.h"
#include "bspathfinding/bspathingrequest.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/pathfinding/searches/pathingrequestfly.h"

PathingRequestFly::PathingRequestFly(const PathingRequestFly &aRequest) : PathingRequest(aRequest), hRef(aRequest.hRef),
                                     pIdle(aRequest.pIdle), fIdleTargetSpeed(aRequest.fIdleTargetSpeed),
                                     fHeightOffsetMin(aRequest.fHeightOffsetMin), fHeightOffsetMax(aRequest.fHeightOffsetMax),
                                     bUseHeightOffset(aRequest.bUseHeightOffset) {}

PathingRequestFly &PathingRequestFly::operator=(const PathingRequestFly &aRequest) {
    aRequest.CopyTo(this);
    return *this;
}

void PathingRequestFly::CopyTo(BSPathingRequest *apDest) const {
    static_cast<PathingRequestFly *>(apDest)->hRef = hRef;
    static_cast<PathingRequestFly *>(apDest)->pIdle = pIdle;
    static_cast<PathingRequestFly *>(apDest)->fIdleTargetSpeed = fIdleTargetSpeed;
    static_cast<PathingRequestFly *>(apDest)->bUseHeightOffset = bUseHeightOffset;
    static_cast<PathingRequestFly *>(apDest)->fHeightOffsetMin = fHeightOffsetMin;
    static_cast<PathingRequestFly *>(apDest)->fHeightOffsetMax = fHeightOffsetMax;
    BSPathingRequest::CopyTo(apDest);
}
