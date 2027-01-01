#include "bsmain/bspointerhandle.h"
#include "bspathfinding/bspathingrequest.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/pathfinding/searches/pathingrequestfly.h"
#include "shared/pathfinding/searches/pathingrequestflyland.h"
#include "shared/sharedenums.h"

PathingRequestFlyLand::PathingRequestFlyLand() : GroundLocation(NiPoint3::ZERO), eLandingType(LANDING_TYPE_DEFAULT), SearchRadius(0.0f),
                                             SphereRadius(0.0f), MaxSearchAttempts(1), bSearchOverrideGoalAngle(false) {}

PathingRequestFlyLand::PathingRequestFlyLand(const PathingRequestFlyLand &arRequest) : PathingRequestFly(arRequest),
                                             GroundLocation(arRequest.GroundLocation), eLandingType(arRequest.eLandingType),
                                             SearchRadius(arRequest.SearchRadius), SphereRadius(arRequest.SphereRadius),
                                             MaxSearchAttempts(arRequest.MaxSearchAttempts),
                                             bSearchOverrideGoalAngle(arRequest.bSearchOverrideGoalAngle) {}

PathingRequestFlyLand &PathingRequestFlyLand::operator=(const PathingRequestFlyLand &arRequest) {
    arRequest.CopyTo(this);
    return *this;
}

void PathingRequestFlyLand::CopyTo(BSPathingRequest *apDest) const {
    static_cast<PathingRequestFlyLand *>(apDest)->GroundLocation = GroundLocation;
    static_cast<PathingRequestFlyLand *>(apDest)->eLandingType = eLandingType;
    static_cast<PathingRequestFlyLand *>(apDest)->SearchRadius = SearchRadius;
    static_cast<PathingRequestFlyLand *>(apDest)->SphereRadius = SphereRadius;
    static_cast<PathingRequestFlyLand *>(apDest)->MaxSearchAttempts = MaxSearchAttempts;
    static_cast<PathingRequestFlyLand *>(apDest)->bSearchOverrideGoalAngle = bSearchOverrideGoalAngle;
    PathingRequestFly::CopyTo(apDest);
}
