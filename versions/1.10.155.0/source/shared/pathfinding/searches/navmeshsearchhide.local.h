#pragma once
#include "bspathfinding/bsnavmeshsearchfilters.h"

class BSNavmeshInfo;
class BSPathingRequest;
class NiPoint3;
struct BSFastNavmeshEdgeHandle;
struct NavmeshSearchHideFilter;
struct NavmeshSearchTraversalData;
template <class T> class BSScrapArray;

struct NavmeshSearchHideFilter {
private:
    NavmeshSearchHideFilter(const NavmeshSearchHideFilter & arThreatLocation);
public:
    NavmeshSearchHideFilter(const NiPoint3 & arThreatLocation);
    bool CanCrossEdge(const NavmeshSearchTraversalData & arTraversalData, float & arfInOutCost);
private:
    const NavmeshSearchHideFilter & operator=(const NavmeshSearchHideFilter &);
    static const float fMeanDistToThreatSC;
    const NiPoint3 & rThreatLocation;  // 0x0
};

struct BSNavmeshSearchHideFilter : public BSNavmeshSearchFilters {
    BSNavmeshSearchHideFilter(const BSPathingRequest & arRequest, const BSScrapArray<const BSNavmeshInfo *> & arHighLevelSolution, const BSScrapArray<BSFastNavmeshEdgeHandle> & arBadNodes, const NiPoint3 & arThreatLocation);
    virtual bool CanCrossEdge(const NavmeshSearchTraversalData & arTraversalData, float & arfInOutCost);
private:
    NavmeshSearchHideFilter HideFilter;  // 0x1c0
};
