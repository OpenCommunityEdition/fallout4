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
