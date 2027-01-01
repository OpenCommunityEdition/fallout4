#include "bscore/bscrc32.h"
#include "bspathfinding/bspathingactorattributes.h"
#include "bspathfinding/bspathingfacetarget.h"
#include "bspathfinding/bspathingrequest.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/pathfinding/searches/pathingrequestrotate.h"

PathingRequestRotate::PathingRequestRotate() {
    ActorAttributes.SetSkipRepathRestrictions(true);
}

PathingRequestRotate::PathingRequestRotate(const PathingRequestRotate &arFaceTarget) : PathingRequest(arFaceTarget) {}

PathingRequestRotate::PathingRequestRotate(const BSPathingFaceTarget &arFaceTarget) {
    Goal.SetFaceTarget(arFaceTarget);
}

unsigned int PathingRequestRotate::GetClassType() {
    static unsigned int icrc = 0;
    if (!icrc)
        BSCRC32::GenerateCRC(icrc, "PathingRequestRotate", BSCRC32::FORCE_CASE_NONE, 0);
    return icrc;
}
