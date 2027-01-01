#include "bscore/bscrc32.h"
#include "bspathfinding/bspathingrequest.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/pathfinding/searches/pathingrequestoptimallocation.h"

PathingRequestOptimalLocation::PathingRequestOptimalLocation() : fMinDistance(128.0f), fMaxDistance(2048.0f), fAbsoluteMinDistance(128.0f),
                                                             fAbsoluteMaxDistance(2048.0f) {}

PathingRequestOptimalLocation::PathingRequestOptimalLocation(const PathingRequestOptimalLocation &aRequest) : PathingRequest(aRequest),
                                                             fMinDistance(aRequest.fMinDistance), fMaxDistance(aRequest.fMaxDistance),
                                                             fAbsoluteMinDistance(aRequest.fAbsoluteMinDistance),
                                                             fAbsoluteMaxDistance(aRequest.fAbsoluteMaxDistance) {}

PathingRequestOptimalLocation &PathingRequestOptimalLocation::operator=(const PathingRequestOptimalLocation &aRequest) {
    aRequest.CopyTo(this);
    return *this;
}

void PathingRequestOptimalLocation::CopyTo(BSPathingRequest *apDest) const {
    BSPathingRequest::CopyTo(apDest);
    static_cast<PathingRequestOptimalLocation *>(apDest)->fMinDistance = fMinDistance;
    static_cast<PathingRequestOptimalLocation *>(apDest)->fMaxDistance = fMaxDistance;
    static_cast<PathingRequestOptimalLocation *>(apDest)->fAbsoluteMinDistance = fAbsoluteMinDistance;
    static_cast<PathingRequestOptimalLocation *>(apDest)->fAbsoluteMaxDistance = fAbsoluteMaxDistance;
}

unsigned int PathingRequestOptimalLocation::GetClassType() {
    static unsigned int icrc = 0;
    if (!icrc)
        BSCRC32::GenerateCRC(icrc, "PathingRequestOptimalLocation", BSCRC32::FORCE_CASE_NONE, 0);
    return icrc;
}
