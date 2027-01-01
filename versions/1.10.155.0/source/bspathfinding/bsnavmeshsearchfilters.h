#pragma once
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsnavmeshflagfilters.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bsnavmeshtriangle.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/bspathinglockdata.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSNavmeshInfo;
class BSPathingRequest;
class NiPoint3;
struct BSFastNavmeshEdgeHandle;
struct INavmeshSearchFilterSet;
struct NavmeshSearchAvoidNodeFilter;
struct NavmeshSearchBadNodeFilter;
struct NavmeshSearchDistFromCenterFilter;
struct NavmeshSearchHighLevelSolutionFilter;
struct NavmeshSearchTraversalData;
struct NavmeshSearchTriangleFlagFilter;
template <class T> class BSScrapArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

struct NavmeshSearchTraversalData {
    NiPoint3 FromNodeCenter;  // 0x0
    NiPoint3 ToNodeCenter;  // 0xc
    BSFastNavmeshEdgeHandle hFromTriAndEdge;  // 0x18
    BSFastNavmeshTriHandle hToTri;  // 0x30
    BSNavmeshTriangle * pFromTriangle;  // 0x40
    BSNavmeshTriangle * pToTriangle;  // 0x48
    float fCostUpToFromNode;  // 0x50
};

struct NavmeshSearchHighLevelSolutionFilter {
private:
    NavmeshSearchHighLevelSolutionFilter(const NavmeshSearchHighLevelSolutionFilter & arHighLevelSolution);
public:
    NavmeshSearchHighLevelSolutionFilter(const BSScrapArray<const BSNavmeshInfo *> & arHighLevelSolution);
    bool CanCrossEdge(const NavmeshSearchTraversalData &, float &);
private:
    const NavmeshSearchHighLevelSolutionFilter & operator=(const NavmeshSearchHighLevelSolutionFilter &);
    const BSScrapArray<const BSNavmeshInfo *> & rHighLevelSolution;  // 0x0
    BSNavmeshArrayLock LockMeshes;  // 0x8
};

struct NavmeshSearchLedgeFilter {
    bool CanCrossEdge(const NavmeshSearchTraversalData &, float &);
};

struct NavmeshSearchDistFromCenterFilter {
private:
    NavmeshSearchDistFromCenterFilter(const NavmeshSearchDistFromCenterFilter &);
public:
    NavmeshSearchDistFromCenterFilter(const NiPoint3 &arCenter, float afRadius) : rCenter(arCenter), fSqrRadius(afRadius * afRadius) {}
    bool CanCrossEdge(const NavmeshSearchTraversalData &arTraversalData, float &) {
        if (fSqrRadius > 0.0f)
            return (arTraversalData.ToNodeCenter - rCenter).SqrLength() <= fSqrRadius;
        return true;
    }
private:
    const NavmeshSearchDistFromCenterFilter & operator=(const NavmeshSearchDistFromCenterFilter &);
    const NiPoint3 & rCenter;  // 0x0
    const float fSqrRadius;  // 0x8
};

struct NavmeshSearchDoorFilter {
    NavmeshSearchDoorFilter(bool abCanOpenDoors, const BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> & aspLockData, bool aIgnoreLocks) :
        spActorLockData(aspLockData), bCanOpenDoors(abCanOpenDoors), IgnoreLocks(aIgnoreLocks) {}
    bool CanCrossEdge(const NavmeshSearchTraversalData & arTraversalData, float & arfInOutCost) const;
private:
    BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spActorLockData;  // 0x0
    bool bCanOpenDoors;  // 0x8
    bool IgnoreLocks;  // 0x9
};

struct NavmeshSearchBadNodeFilter {
private:
    NavmeshSearchBadNodeFilter(const NavmeshSearchBadNodeFilter &);
public:
    NavmeshSearchBadNodeFilter(const BSScrapArray<BSFastNavmeshEdgeHandle> & arBadEdges, float afBadEdgeCostMultiplier) :
        rBadNodes(arBadEdges),
        fBadNodeCostMultiplier(afBadEdgeCostMultiplier) {
    }
    bool CanCrossEdge(const NavmeshSearchTraversalData & arTraversalData, float & arfInOutCost);
private:
    const NavmeshSearchBadNodeFilter & operator=(const NavmeshSearchBadNodeFilter &);
    const BSScrapArray<BSFastNavmeshEdgeHandle> & rBadNodes;  // 0x0
    float fBadNodeCostMultiplier;  // 0x8
};

struct NavmeshSearchTriangleFlagFilter {
private:
    NavmeshSearchTriangleFlagFilter(const NavmeshSearchTriangleFlagFilter &);
public:
    NavmeshSearchTriangleFlagFilter(float afPreferredCostMultiplier, float afPreferredCostCrossingMultiplier, bool abCanWalk, bool abCanSwim, bool abCanFloat, bool abCanFly, float afWaterCostMultiplier, float afWaterCrossingCostMultiplier, bool abLargeActor);
    bool CanCrossEdge(const NavmeshSearchTraversalData & arTraversalData, float & arfInOutCost) {
        return FlagFilters.CanTraverse(arTraversalData.pFromTriangle->GetTraversalFlags(), arTraversalData.pToTriangle->GetTraversalFlags(), arfInOutCost);
    }
private:
    const NavmeshSearchTriangleFlagFilter & operator=(const NavmeshSearchTriangleFlagFilter &);
    BSNavmeshFlagFilters FlagFilters;  // 0x0
};

struct NavmeshSearchAvoidNodeFilter {
private:
    NavmeshSearchAvoidNodeFilter(const NavmeshSearchAvoidNodeFilter & aspAvoidNodes);
public:
    NavmeshSearchAvoidNodeFilter(const NiPointer<BSPathingAvoidNodeArray> & aspAvoidNodes) : spAvoidNodes(aspAvoidNodes) {}
    bool CanCrossEdge(const NavmeshSearchTraversalData & arTraversalData, float & arfInOutCost);
private:
    const NavmeshSearchAvoidNodeFilter & operator=(const NavmeshSearchAvoidNodeFilter &);
    NiPointer<BSPathingAvoidNodeArray> spAvoidNodes;  // 0x0
};

struct NavmeshSearchEdgeLengthFilter {
    NavmeshSearchEdgeLengthFilter(float afMaxEdgeLength) : fMaxEdgeLength(afMaxEdgeLength) {}
    bool CanCrossEdge(const NavmeshSearchTraversalData & arTraversalData, float & arfInOutCost);
private:
    float fMaxEdgeLength;  // 0x0
};

struct INavmeshSearchFilterSet {
    virtual ~INavmeshSearchFilterSet();
    virtual bool CanCrossEdge(const NavmeshSearchTraversalData &, float &) = 0;
private:
    INavmeshSearchFilterSet(const INavmeshSearchFilterSet &);
public:
    INavmeshSearchFilterSet() {}
private:
    const INavmeshSearchFilterSet & operator=(const INavmeshSearchFilterSet &);
};

struct BSNavmeshSearchFilters : public INavmeshSearchFilterSet {
    BSNavmeshSearchFilters(const BSPathingRequest & arRequest, const BSScrapArray<const BSNavmeshInfo *> & arHighLevelSolution, const BSScrapArray<BSFastNavmeshEdgeHandle> & arBadNodes);
    virtual bool CanCrossEdge(const NavmeshSearchTraversalData & arTraversalData, float & arfInOutCost);
private:
    NavmeshSearchHighLevelSolutionFilter HighLevelSolutionFilter;  // 0x8
    NavmeshSearchLedgeFilter LedgeFilter;  // 0x120
    NavmeshSearchDistFromCenterFilter DistFromCenterFilter;  // 0x128
    NavmeshSearchDoorFilter DoorFilter;  // 0x138
    NavmeshSearchBadNodeFilter BadNodeFilter;  // 0x148
    NavmeshSearchTriangleFlagFilter TriangleFlagsFilter;  // 0x158
    NavmeshSearchAvoidNodeFilter AvoidNodeFilter;  // 0x1b0
    NavmeshSearchEdgeLengthFilter EdgeLengthFilter;  // 0x1b8
};
