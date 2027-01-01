#pragma once
#include "bspathfinding/bsnavmeshsearchfilters.h"

class BSNavmeshInfo;
class BSPathingRequest;
struct NavmeshSearchTraversalData;
template <class T> class BSScrapArray;

struct NavmeshSearchClosePointFilters {
    NavmeshSearchClosePointFilters(const BSPathingRequest & arRequest, const BSScrapArray<const BSNavmeshInfo *> & arHighLevelSolution);
    bool CanCrossEdge(const NavmeshSearchTraversalData & arTraversalData, float & arfInOutCost);
private:
    NavmeshSearchHighLevelSolutionFilter HighLevelSolutionFilter;  // 0x0
    NavmeshSearchTriangleFlagFilter TriangleFlagsFilter;  // 0x118
    NavmeshSearchLedgeFilter LedgeFilter;  // 0x170
    NavmeshSearchDoorFilter DoorFilter;  // 0x178
};
