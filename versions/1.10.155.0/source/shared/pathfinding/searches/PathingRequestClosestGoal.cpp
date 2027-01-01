#include "bscore/bscrc32.h"
#include "bscore/bsscraparray.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingrequest.h"
#include "shared/pathfinding/searches/pathingrequestclosestgoal.h"

PathingRequestClosestGoal::PathingRequestClosestGoal() : uiClosestGoal(0xFFFFFFFF) {}

void PathingRequestClosestGoal::CopyTo(BSPathingRequest *apDest) const {
    BSPathingRequest::CopyTo(apDest);
    Goals.CopyTo(static_cast<PathingRequestClosestGoal *>(apDest)->Goals);
    static_cast<PathingRequestClosestGoal *>(apDest)->uiClosestGoal = uiClosestGoal;
}

void PathingRequestClosestGoal::SetGoals(const BSScrapArray<BSPathingLocation> &arGoals) {
    arGoals.CopyTo(Goals);
}

unsigned int PathingRequestClosestGoal::GetClassType() {
    static unsigned int icrc = 0;
    if (!icrc)
        BSCRC32::GenerateCRC(icrc, "PathingRequestClosestGoal", BSCRC32::FORCE_CASE_NONE, 0);
    return icrc;
}
