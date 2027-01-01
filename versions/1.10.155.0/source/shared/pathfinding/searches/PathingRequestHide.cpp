#include "bspathfinding/bspathingrequest.h"
#include "shared/pathfinding/searches/pathingrequesthide.h"

PathingRequestHide &PathingRequestHide::operator=(const PathingRequestHide &aRequest) {
    aRequest.CopyTo(this);
    return *this;
}

void PathingRequestHide::CopyTo(BSPathingRequest *apDest) const {
    BSPathingRequest::CopyTo(apDest);
    static_cast<PathingRequestHide *>(apDest)->ThreatLocation = ThreatLocation;
    static_cast<PathingRequestHide *>(apDest)->fMinHideDistance = fMinHideDistance;
}
