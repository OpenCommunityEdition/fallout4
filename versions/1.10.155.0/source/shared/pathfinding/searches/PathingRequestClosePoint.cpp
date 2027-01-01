#include "bspathfinding/bspathinglocation.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/pathfinding/searches/pathingrequestclosepoint.h"

PathingRequestClosePoint::PathingRequestClosePoint(const PathingRequestClosePoint &aRequest) : PathingRequest(aRequest),
                                                   spValidGoalFunc(aRequest.spValidGoalFunc), MinDistLoc(aRequest.MinDistLoc),
                                                   fMinDistance(aRequest.fMinDistance), fMaxDistance(aRequest.fMaxDistance),
                                                   bPreferredTrisOnly(aRequest.bPreferredTrisOnly),
                                                   NonPreferredTrisOnly(aRequest.NonPreferredTrisOnly), bStochastic(aRequest.bStochastic),
                                                   bSucceeded(aRequest.bSucceeded) {}

bool PathingRequestClosePoint::ValidateGoal(const BSPathingLocation &arOrigin, const BSPathingLocation &arPotentialGoal) {
    if (spValidGoalFunc)
        return spValidGoalFunc->ValidateGoalCandidate(arOrigin, arPotentialGoal);
    return true;
}
