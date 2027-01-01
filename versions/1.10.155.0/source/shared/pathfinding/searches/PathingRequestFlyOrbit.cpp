#include "bscore/bscrc32.h"
#include "bspathfinding/bspathingrequest.h"
#include "shared/pathfinding/searches/pathingrequestfly.h"
#include "shared/pathfinding/searches/pathingrequestflyorbit.h"

PathingRequestFlyOrbit::PathingRequestFlyOrbit() : fRadius(0.0f), eDirection(DIR_BEST_FIT) {}

PathingRequestFlyOrbit::PathingRequestFlyOrbit(float afRadius, PathingRequestFlyOrbit::DIRECTION aeDirection) : fRadius(afRadius),
                                               eDirection(aeDirection) {}

PathingRequestFlyOrbit::PathingRequestFlyOrbit(const PathingRequestFlyOrbit &aRequest) : PathingRequestFly(aRequest),
                                               fRadius(aRequest.fRadius), eDirection(aRequest.eDirection) {}

PathingRequestFlyOrbit &PathingRequestFlyOrbit::operator=(const PathingRequestFlyOrbit &aRequest) {
    aRequest.CopyTo(this);
    return *this;
}

void PathingRequestFlyOrbit::CopyTo(BSPathingRequest *apDest) const {
    static_cast<PathingRequestFlyOrbit *>(apDest)->fRadius = fRadius;
    static_cast<PathingRequestFlyOrbit *>(apDest)->eDirection = eDirection;
    PathingRequestFly::CopyTo(apDest);
}

unsigned int PathingRequestFlyOrbit::GetClassType() {
    static unsigned int icrc = 0;
    if (!icrc)
        BSCRC32::GenerateCRC(icrc, "PathingRequestFlyOrbit", BSCRC32::FORCE_CASE_NONE, 0);
    return icrc;
}
