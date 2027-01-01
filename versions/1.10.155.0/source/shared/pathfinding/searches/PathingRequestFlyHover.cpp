#include "bscore/bscrc32.h"
#include "bscore/bstarray.h"
#include "bspathfinding/bspathinggoal.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/imovementparameters.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/pathfinding/searches/pathingrequestfly.h"
#include "shared/pathfinding/searches/pathingrequestflyhover.h"
#include "shared/tesforms/world/tesobjectrefr.h"

PathingRequestFlyHover::PathingRequestFlyHover() : HoverLocation(NiPoint3::ZERO) {}

PathingRequestFlyHover::PathingRequestFlyHover(const PathingRequestFlyHover &arRequest) : PathingRequestFly(arRequest),
    HoverLocation(arRequest.HoverLocation), ProspectiveGoalsA(arRequest.ProspectiveGoalsA) {
}

PathingRequestFlyHover &PathingRequestFlyHover::operator=(const PathingRequestFlyHover &arRequest) {
    arRequest.CopyTo(this);
    return *this;
}

void PathingRequestFlyHover::CopyTo(BSPathingRequest *apDest) const {
    static_cast<PathingRequestFlyHover *>(apDest)->HoverLocation = HoverLocation;
    ProspectiveGoalsA.CopyTo(static_cast<PathingRequestFlyHover *>(apDest)->ProspectiveGoalsA);
    PathingRequestFly::CopyTo(apDest);
}

unsigned int PathingRequestFlyHover::GetClassType() {
    static unsigned int icrc = 0;
    if (!icrc)
        BSCRC32::GenerateCRC(icrc, "PathingRequestFlyHover", BSCRC32::FORCE_CASE_NONE, 0);
    return icrc;
}
