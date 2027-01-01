#pragma once
#include "bspathfinding/bsnavmeshsearchfilters.h"

class BSNavmeshInfo;
class BSPathingRequest;
struct BSFastNavmeshEdgeHandle;
struct NavmeshSearchTraversalData;
template <class T> class BSScrapArray;

struct NavmeshSearchMaxCostFilter {
    NavmeshSearchMaxCostFilter(float afMaxCost);
    bool CanCrossEdge(const NavmeshSearchTraversalData & arTraversalData, float & arfInOutCost);
private:
    float fMaxCost;  // 0x0
};

struct BSNavmeshSearchMaxCostFilters : public BSNavmeshSearchFilters {
    BSNavmeshSearchMaxCostFilters(const BSPathingRequest & arRequest, const BSScrapArray<const BSNavmeshInfo *> & arHighLevelSolution, const BSScrapArray<BSFastNavmeshEdgeHandle> & arBadNodes, float afMaxCost);
    virtual bool CanCrossEdge(const NavmeshSearchTraversalData & arTraversalData, float & arfInOutCost);
private:
    NavmeshSearchMaxCostFilter MaxCostFilter;  // 0x1c0
};
