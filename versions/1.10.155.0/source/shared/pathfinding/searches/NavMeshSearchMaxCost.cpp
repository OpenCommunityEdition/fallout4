#include "bscore/bsscraparray.h"
#include "bspathfinding/astarnode.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bsnavmeshsearch.h"
#include "bspathfinding/bsnavmeshsearchfilters.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/pathfinding/searches/navmeshsearchmaxcost.h"
#include "shared/pathfinding/searches/navmeshsearchmaxcost.local.h"
#include "shared/pathfinding/searches/pathingrequestoptimallocation.h"

NavmeshSearchMaxCostFilter::NavmeshSearchMaxCostFilter(float afMaxCost) : fMaxCost(afMaxCost) {}

bool NavmeshSearchMaxCostFilter::CanCrossEdge(const NavmeshSearchTraversalData &arTraversalData, float &arfInOutCost) {
    return arTraversalData.fCostUpToFromNode + arfInOutCost < fMaxCost;
}

NavMeshSearchMaxCost::NavMeshSearchMaxCost(PathingRequestOptimalLocation &arRequest,
                                           const BSScrapArray<const BSNavmeshInfo *> &arHighLevelSolution,
                                           const BSScrapArray<BSFastNavmeshEdgeHandle> &arBadNodeArray) : rCurrentRequest(arRequest),
                                           rBadNodes(arBadNodeArray), rHighLevelSolution(arHighLevelSolution), fMaxDist(0.0f),
                                           bHasGoalNode(false) {}

NavMeshSearchMaxCost::~NavMeshSearchMaxCost() {}

bool NavMeshSearchMaxCost::IsGoalNode(const AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *apNode) {
    if (!bHasGoalNode)
        return false;
    return BSNavmeshSearch::IsGoalNode(apNode);
}
