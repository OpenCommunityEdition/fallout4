#include "bspathfinding/bspathingrequest.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/pathfinding/searches/pathingrequestfly.h"
#include "shared/pathfinding/searches/pathingrequestflyhover.h"

PathingRequestFlyHover::PathingRequestFlyHover() : HoverLocation(NiPoint3::ZERO) {}

PathingRequestFlyHover &PathingRequestFlyHover::operator=(const PathingRequestFlyHover &arRequest) {
    arRequest.CopyTo(this);
    return *this;
}

void PathingRequestFlyHover::CopyTo(BSPathingRequest *apDest) const {
    static_cast<PathingRequestFlyHover *>(apDest)->HoverLocation = HoverLocation;
    ProspectiveGoalsA.CopyTo(static_cast<PathingRequestFlyHover *>(apDest)->ProspectiveGoalsA);
    PathingRequestFly::CopyTo(apDest);
}
