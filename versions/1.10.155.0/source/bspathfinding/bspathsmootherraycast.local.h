#pragma once
#include "bspathfinding/bsnavmeshdef.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class EdgeFilterFunctor;
struct BSFastNavmeshEdgeHandle;
struct BSFastNavmeshEdgeLocation;
struct BSFastNavmeshTriHandle;
struct BSFastNavmeshTriLocation;
struct BSNavmeshTriangle;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSScrapArray;

namespace `anonymous-namespace' {

struct FlaggedPreferredTrianglesArePreferredFunctor {
    bool IsPreferred(const BSFastNavmeshTriHandle &, const BSNavmeshTriangle &) const;
};

class PathTriangleArePreferredFunctor {
    PathTriangleArePreferredFunctor(const `anonymous-namespace'::PathTriangleArePreferredFunctor &);
public:
    PathTriangleArePreferredFunctor(const BSTHashMap<const BSNavmeshTriangle *, unsigned int, BSTDefaultScatterTable> &, const BSScrapArray<BSFastNavmeshTriLocation> &);
    bool IsPreferred(const BSFastNavmeshTriHandle &, const BSNavmeshTriangle &);
private:
    const `anonymous-namespace'::PathTriangleArePreferredFunctor & operator=(const `anonymous-namespace'::PathTriangleArePreferredFunctor &);
    const BSTHashMap<const BSNavmeshTriangle *, unsigned int, BSTDefaultScatterTable> & rTriangleToPathTriIndexMap;  // 0x0
    const BSScrapArray<BSFastNavmeshTriLocation> & rPathTriangles;  // 0x8
    unsigned int uiLastTriIndex;  // 0x10
};

template <class T, class U>
class PathSmootherCountPreferredPercentFunctor {
    PathSmootherCountPreferredPercentFunctor(const `anonymous-namespace'::PathSmootherCountPreferredPercentFunctor<T, EdgeFilterFunctor> &);
    // TODO PathSmootherCountPreferredPercentFunctor: void PathSmootherCountPreferredPercentFunctor(EdgeFilterFunctor &, const BSFastNavmeshTriLocation &, DEPENDENT &, float)
public:
    bool operator()(const BSFastNavmeshEdgeLocation &, const BSFastNavmeshEdgeHandle &, const EDGE_EXTRA_INFO_TYPE);
    float GetTotalCost(const BSFastNavmeshTriLocation &);
private:
    const `anonymous-namespace'::PathSmootherCountPreferredPercentFunctor<T, EdgeFilterFunctor> & operator=(const `anonymous-namespace'::PathSmootherCountPreferredPercentFunctor<T, EdgeFilterFunctor> &);
    // TODO rDetectionFunctor: its type differs between instantiations, such as ?
    EdgeFilterFunctor & rBaseFunctor;
    NiPoint3 LastLocation;
    float fTotalCost;
    float fPreferredCostFactor;
    bool bCurrentIsPreferred;
};

}  // namespace `anonymous-namespace'
