#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmeshdef.h"
#include "bspathfinding/bsnavmeshhandles.h"
#include "bspathfinding/bsnavmeshraycast.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathingnodegenerator.h"
#include "bspathfinding/ipathsmootherraycast.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSNavmesh;
class BSPathingNode;
class NiPoint3;
struct BSFastNavmeshEdgeHandle;
struct BSFastNavmeshEdgeLocation;
struct BSPathSmootherRayCastParams;
template <class T> class BSScrapArray;

struct FastNavMeshEdgeLocationProxy {
    BSFastNavmeshEdgeLocation Edge;  // 0x0
    float fSqrDistToLocation;  // 0x28
    float fzDelta;  // 0x2c
};

namespace {

struct FindClosestOpenEdgeFunctor : public BSPathing::EdgeFoundVisitor {
private:
    FindClosestOpenEdgeFunctor(const FindClosestOpenEdgeFunctor &);
public:
    FindClosestOpenEdgeFunctor(const NiPoint3 &, float);
    virtual ~FindClosestOpenEdgeFunctor();
    virtual BSContainer::ForEachResult operator()(BSNavmesh *, unsigned short, int);
    bool GetClosestEdge(BSNavmeshEdgeLocation &) const;
private:
    const FindClosestOpenEdgeFunctor & operator=(const FindClosestOpenEdgeFunctor &);
    NiPoint3 Center;  // 0x8
    float fRadius;  // 0x14
    BSNavmeshEdgeLocation ClosestEdgeLocation;  // 0x18
    float fClosestEdgeDistSqr;  // 0x40
};

struct SortIntersectingEdgesFunctor : public BSPathing::EdgeFoundVisitor {
private:
    SortIntersectingEdgesFunctor(const SortIntersectingEdgesFunctor &);
public:
    SortIntersectingEdgesFunctor(const NiPoint3 &, float, float, float, BSScrapArray<BSFastNavmeshEdgeLocation> &);
    virtual ~SortIntersectingEdgesFunctor();
    virtual BSContainer::ForEachResult operator()(BSNavmesh *, unsigned short, int);
private:
    const SortIntersectingEdgesFunctor & operator=(const SortIntersectingEdgesFunctor &);
public:
    static const unsigned int uiOutEdgesPresizeSC;
private:
    BSScrapArray<float> SquareDistances;  // 0x8
    BSScrapArray<BSFastNavmeshEdgeLocation> & rOutEdges;  // 0x28
    const NiPoint3 & rCenter;  // 0x30
    float fRadiusSqr;  // 0x38
    float fHeightBelow;  // 0x3c
    float fHeightAbove;  // 0x40
};

class CheckLineOfSightFilterAdapter {
    CheckLineOfSightFilterAdapter(const CheckLineOfSightFilterAdapter &);
public:
    CheckLineOfSightFilterAdapter(BSPathing::CheckLineOfSightFilter *);
    bool operator()(const BSFastNavmeshEdgeHandle &, const BSFastNavmeshEdgeHandle &, const EDGE_EXTRA_INFO_TYPE);
private:
    const CheckLineOfSightFilterAdapter & operator=(const CheckLineOfSightFilterAdapter &);
    BSPathing::CheckLineOfSightFilter * pFilter;  // 0x0
};

}  // namespace

struct CrossedTriangle {
    CrossedTriangle(unsigned int aiTriangleIndex, char acTriangleNeighborCount);
    CrossedTriangle();
    unsigned int iTriangleIndex;  // 0x0
    char iNeighborCount;  // 0x4
};

namespace {

struct CheckSphereVisitor : public BSPathing::EdgeFoundVisitor {
private:
    CheckSphereVisitor(const CheckSphereVisitor &);
public:
    CheckSphereVisitor(const NiPoint3 &, float);
    virtual ~CheckSphereVisitor();
    virtual BSContainer::ForEachResult operator()(BSNavmesh *, unsigned short, int);
    bool QFit() const;
private:
    const CheckSphereVisitor & operator=(const CheckSphereVisitor &);
    NiPoint3 Center;  // 0x8
    float fRadius;  // 0x14
    bool bSphereFits;  // 0x18
};

struct SegmentData {
    NiPoint3A Position;  // 0x0
    NiPoint3A PrevNodeDir;  // 0x10
    NiPoint3A NextNodeDir;  // 0x20
    float fPrevNodeDist;  // 0x30
    float fNextNodeDist;  // 0x34
};

struct TangentData {
    NiPoint3A UnitTangent;  // 0x0
    float fTangentLength;  // 0x10
};

// An edge can be crossed if all three functors say so.
template <class T, class U, class V>
class EdgeTraversal3FunctorWrapper {
    EdgeTraversal3FunctorWrapper(const EdgeTraversal3FunctorWrapper<T, U, V> &);

public:
    EdgeTraversal3FunctorWrapper(T &arFunctor1, U &arFunctor2, V &arFunctor3) : rFunctor1(arFunctor1), rFunctor2(arFunctor2), rFunctor3(arFunctor3) {}

    bool operator()(const BSFastNavmeshEdgeLocation &arLocation, const BSFastNavmeshEdgeHandle &arHandle, const EDGE_EXTRA_INFO_TYPE aeType) {
        return rFunctor1(arLocation, arHandle, aeType) && rFunctor2(arLocation, arHandle, aeType) && rFunctor3(arLocation, arHandle, aeType);
    }

private:
    const EdgeTraversal3FunctorWrapper<T, U, V> &operator=(const EdgeTraversal3FunctorWrapper<T, U, V> &);

    T &rFunctor1;
    U &rFunctor2;
    V &rFunctor3;
};

class EdgeFilterFunctor_NoLedgesNoWater {
    EdgeFilterFunctor_NoLedgesNoWater(const EdgeFilterFunctor_NoLedgesNoWater &);
public:
    EdgeFilterFunctor_NoLedgesNoWater(const unsigned char);
    bool operator()(const BSFastNavmeshEdgeLocation &, const BSFastNavmeshEdgeHandle &, const EDGE_EXTRA_INFO_TYPE);
private:
    const EdgeFilterFunctor_NoLedgesNoWater & operator=(const EdgeFilterFunctor_NoLedgesNoWater &);
    unsigned char ucTraversalFlags;  // 0x0
};

struct PathSmootherRayCastBuildNodesForLargeZDelta : public IPathSmootherRayCast {
    PathSmootherRayCastBuildNodesForLargeZDelta(const BSPathSmootherRayCastParams &, BSPathing::CheckLineOfSightFilter &, BSScrapArray<BSPathingNode> &, const BSFastNavmeshEdgeLocation &, const BSFastNavmeshEdgeLocation &, const NiPoint3 &, float, float, bool);
    virtual ~PathSmootherRayCastBuildNodesForLargeZDelta();
    virtual bool CheckSegmentAgainstNavMesh(const BSFastNavmeshEdgeLocation &, const NiPoint3 &, BSFastNavmeshEdgeLocation &, float &);
private:
    FindMatchingEdgeFunctorUseHandles FindMatchingEdgeFunctor;  // 0x8
    EdgeFilterFunctor_NoLedgesNoWater EdgeFunctor;  // 0x9
    PathSmootherAddNodeForLargeZDeltaFunctor ZChangeFunctor;  // 0x10
    CheckLineOfSightFilterAdapter FilterAdapter;  // 0x60
};

struct TripleCheckRayData {
    BSFastNavmeshEdgeLocation StartLocation;  // 0x0
    NiPoint3 UnitEdgeVector;  // 0x28
    NiPoint3 UnitPerpVector;  // 0x34
    float fActorRadius;  // 0x40
};

}  // namespace
