#include "bscore/bsscraparray.h"
#include "bspathfinding/bspathinglocation.h"
#include "shared/pathfinding/searches/pathingrequestclosestgoal.h"

void PathingRequestClosestGoal::SetGoals(const BSScrapArray<BSPathingLocation> &arGoals) {
    arGoals.CopyTo(Goals);
}
