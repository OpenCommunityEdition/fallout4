#include "bspathfinding/bsnavmeshsearchfilters.h"
#include "shared/pathfinding/searches/navmeshsearchmaxcost.local.h"

NavmeshSearchMaxCostFilter::NavmeshSearchMaxCostFilter(float afMaxCost) : fMaxCost(afMaxCost) {}

bool NavmeshSearchMaxCostFilter::CanCrossEdge(const NavmeshSearchTraversalData &arTraversalData, float &arfInOutCost) {
    return arTraversalData.fCostUpToFromNode + arfInOutCost < fMaxCost;
}
