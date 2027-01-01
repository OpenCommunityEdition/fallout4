#include "bscore/bscrc32.h"
#include "bspathfinding/bspathingrequest.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/pathfinding/searches/pathingrequestflee.h"

PathingRequestFlee::PathingRequestFlee() : fMinFleeDistance(128.0f) {}

PathingRequestFlee::PathingRequestFlee(const PathingRequestFlee &aRequest) : PathingRequest(aRequest),
                                       fMinFleeDistance(aRequest.fMinFleeDistance) {}

PathingRequestFlee &PathingRequestFlee::operator=(const PathingRequestFlee &aRequest) {
    aRequest.CopyTo(this);
    return *this;
}

void PathingRequestFlee::CopyTo(BSPathingRequest *apDest) const {
    BSPathingRequest::CopyTo(apDest);
    static_cast<PathingRequestFlee *>(apDest)->fMinFleeDistance = fMinFleeDistance;
}

unsigned int PathingRequestFlee::GetClassType() {
    static unsigned int icrc = 0;
    if (!icrc)
        BSCRC32::GenerateCRC(icrc, "PathingRequestFlee", BSCRC32::FORCE_CASE_NONE, 0);
    return icrc;
}
