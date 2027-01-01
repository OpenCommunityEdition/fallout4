#include "bscore/bsscraparray.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bsnavmeshsearchfilters.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/pathfinding/searches/navmeshsearchhide.h"
#include "shared/pathfinding/searches/navmeshsearchhide.local.h"
#include "shared/pathfinding/searches/pathingrequesthide.h"

NavmeshSearchHideFilter::NavmeshSearchHideFilter(const NiPoint3 &arThreatLocation) : rThreatLocation(arThreatLocation) {}

bool BSNavmeshSearchHideFilter::CanCrossEdge(const NavmeshSearchTraversalData &arTraversalData, float &arfInOutCost) {
    return BSNavmeshSearchFilters::CanCrossEdge(arTraversalData, arfInOutCost) && HideFilter.CanCrossEdge(arTraversalData, arfInOutCost);
}

NavMeshSearchHide::NavMeshSearchHide(PathingRequestHide &arRequest, const BSScrapArray<const BSNavmeshInfo *> &arHighLevelSolution,
                                     const BSScrapArray<BSFastNavmeshEdgeHandle> &arBadNodeArray) : rCurrentHideRequest(arRequest),
                                     rBadNodes(arBadNodeArray), rHighLevelSolution(arHighLevelSolution) {}

NavMeshSearchHide::~NavMeshSearchHide() {}
