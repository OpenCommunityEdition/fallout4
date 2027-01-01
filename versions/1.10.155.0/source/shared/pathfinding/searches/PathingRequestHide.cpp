#include "bscore/bscrc32.h"
#include "bspathfinding/bspathinggoal.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/imovementparameters.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/pathfinding/searches/pathingrequesthide.h"

PathingRequestHide::PathingRequestHide() {
    fMinHideDistance = 128.0f;
    Goal.QLocation().SetUnused();
}

PathingRequestHide &PathingRequestHide::operator=(const PathingRequestHide &aRequest) {
    aRequest.CopyTo(this);
    return *this;
}

void PathingRequestHide::CopyTo(BSPathingRequest *apDest) const {
    BSPathingRequest::CopyTo(apDest);
    static_cast<PathingRequestHide *>(apDest)->ThreatLocation = ThreatLocation;
    static_cast<PathingRequestHide *>(apDest)->fMinHideDistance = fMinHideDistance;
}

unsigned int PathingRequestHide::GetClassType() {
    static unsigned int icrc = 0;
    if (!icrc)
        BSCRC32::GenerateCRC(icrc, "PathingRequestHide", BSCRC32::FORCE_CASE_NONE, 0);
    return icrc;
}
