#include "bscore/bscrc32.h"
#include "bspathfinding/bspathinggoal.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/imovementparameters.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/pathfinding/searches/pathingrequestclosepoint.h"

PathingRequestClosePoint::PathingRequestClosePoint() {
    fMinDistance = 128.0f;
    fMaxDistance = 2048.0f;
    bPreferredTrisOnly = false;
    NonPreferredTrisOnly = false;
    bStochastic = false;
    bSucceeded = false;
    MinDistLoc.SetUnused();
    Goal.QLocation().SetUnused();
}

PathingRequestClosePoint::PathingRequestClosePoint(const PathingRequestClosePoint &aRequest) : PathingRequest(aRequest),
                                                   spValidGoalFunc(aRequest.spValidGoalFunc), MinDistLoc(aRequest.MinDistLoc),
                                                   fMinDistance(aRequest.fMinDistance), fMaxDistance(aRequest.fMaxDistance),
                                                   bPreferredTrisOnly(aRequest.bPreferredTrisOnly),
                                                   NonPreferredTrisOnly(aRequest.NonPreferredTrisOnly), bStochastic(aRequest.bStochastic),
                                                   bSucceeded(aRequest.bSucceeded) {}

void PathingRequestClosePoint::CopyTo(BSPathingRequest *apDest) const {
    BSPathingRequest::CopyTo(apDest);
    static_cast<PathingRequestClosePoint *>(apDest)->SetValidateGoalFunctor(spValidGoalFunc);
    static_cast<PathingRequestClosePoint *>(apDest)->SetMinDistanceLocation(MinDistLoc);
    static_cast<PathingRequestClosePoint *>(apDest)->SetMinDistance(fMinDistance);
    static_cast<PathingRequestClosePoint *>(apDest)->SetMaxDistance(fMaxDistance);
    static_cast<PathingRequestClosePoint *>(apDest)->SetPreferredTrisOnly(bPreferredTrisOnly);
    static_cast<PathingRequestClosePoint *>(apDest)->SetNonPreferredTrisOnly(NonPreferredTrisOnly);
    static_cast<PathingRequestClosePoint *>(apDest)->SetStochasticGoalSearch(bStochastic);
    static_cast<PathingRequestClosePoint *>(apDest)->SetSucceeded(bSucceeded);
}

unsigned int PathingRequestClosePoint::GetClassType() {
    static unsigned int icrc = 0;
    if (!icrc)
        BSCRC32::GenerateCRC(icrc, "PathingRequestClosePoint", BSCRC32::FORCE_CASE_NONE, 0);
    return icrc;
}

bool PathingRequestClosePoint::ValidateGoal(const BSPathingLocation &arOrigin, const BSPathingLocation &arPotentialGoal) {
    if (spValidGoalFunc)
        return spValidGoalFunc->ValidateGoalCandidate(arOrigin, arPotentialGoal);
    return true;
}
