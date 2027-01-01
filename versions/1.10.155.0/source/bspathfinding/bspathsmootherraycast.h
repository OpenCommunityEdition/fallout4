#pragma once
#include "bscore/bsthashmap.h"
#include "bspathfinding/bsnavmeshdef.h"
#include "bspathfinding/bspathinglockdata.h"
#include "bspathfinding/ipathsmootherraycast.h"
#include "bssystem/bstsmartpointer.h"

class EdgeFilterFunctor;
class NiPoint3;
class PathSmootherActorWidthCast;
struct AngleSinCosArc;
struct BSFastNavmeshEdgeHandle;
struct BSFastNavmeshEdgeLocation;
struct BSFastNavmeshTriLocation;
struct BSNavmeshTriangle;
struct BSPathSmootherRayCastParams;
struct IPathSmootherRayCast;
struct Sphere;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSScrapArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

struct BSPathSmootherRayCastParams {
    float fPreferredCostMultiplier;  // 0x0
    BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spActorLockData;  // 0x8
    unsigned char ucTraversalFlags;  // 0x10
    bool IgnoreLocks;  // 0x11
};

struct PathSmootherRayCastUsePreferredTris : public IPathSmootherRayCast {
    PathSmootherRayCastUsePreferredTris(const BSPathSmootherRayCastParams & arParams);
    virtual ~PathSmootherRayCastUsePreferredTris();
    virtual bool CheckSegmentAgainstNavMesh(const BSFastNavmeshEdgeLocation & arStartLocation, const NiPoint3 & arEndLocation, BSFastNavmeshEdgeLocation & arReturnLocation, float & arfRetCost);
private:
    BSPathSmootherRayCastParams Params;  // 0x8
};

struct PathSmootherRayCastUseTrianglePath : public IPathSmootherRayCast {
    PathSmootherRayCastUseTrianglePath(const BSScrapArray<BSFastNavmeshTriLocation> & arTrianglePath, const BSPathSmootherRayCastParams & arParams);
    virtual ~PathSmootherRayCastUseTrianglePath();
    virtual bool CheckSegmentAgainstNavMesh(const BSFastNavmeshEdgeLocation & arStartLocation, const NiPoint3 & arEndLocation, BSFastNavmeshEdgeLocation & arReturnLocation, float & arfRetCost);
private:
    const BSScrapArray<BSFastNavmeshTriLocation> & rTrianglePath;  // 0x8
    BSTHashMap<const BSNavmeshTriangle *, unsigned int, BSTDefaultScatterTable> TriangleToPathTriangleIndexMap;  // 0x10
    BSPathSmootherRayCastParams Params;  // 0x40
};

class EdgeFilterFunctor {
    EdgeFilterFunctor(const EdgeFilterFunctor &);
public:
    EdgeFilterFunctor(const unsigned char aucTraversalFlags, const BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> & arspActorLockData, bool aIgnoreLocks) :
        spActorLockData(arspActorLockData), ucTraversalFlags(aucTraversalFlags), IgnoreLocks(aIgnoreLocks) {}
    bool operator()(const BSFastNavmeshEdgeLocation & arSource, const BSFastNavmeshEdgeHandle & arDest, const EDGE_EXTRA_INFO_TYPE aEdgeType);
private:
    const EdgeFilterFunctor & operator=(const EdgeFilterFunctor &);
    BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spActorLockData;  // 0x0
    unsigned char ucTraversalFlags;  // 0x8
    bool IgnoreLocks;  // 0x9
};

class PathSmootherActorWidthCast {
public:
    struct ArcCastFunctor {
    private:
        ArcCastFunctor(const PathSmootherActorWidthCast::ArcCastFunctor & arActorWidthCast);
    public:
        ArcCastFunctor(const PathSmootherActorWidthCast & arActorWidthCast);
        bool operator()(const BSFastNavmeshEdgeLocation & arStartLocation, const NiPoint3 & arEndLocation, BSFastNavmeshEdgeLocation & arReturnLocation) const;
    private:
        const PathSmootherActorWidthCast::ArcCastFunctor & operator=(const PathSmootherActorWidthCast::ArcCastFunctor &);
        const PathSmootherActorWidthCast & rActorWidthCast;  // 0x0
    };
private:
    PathSmootherActorWidthCast(const PathSmootherActorWidthCast &);
public:
    PathSmootherActorWidthCast(const BSPathSmootherRayCastParams & arParams, float afRadius, IPathSmootherRayCast & arCostComputingRaycast) :
        SmoothingParams(arParams), rCostComputingRaycast(arCostComputingRaycast), fRadius(afRadius) {}
    bool CheckArcAgainstNavMesh(const BSFastNavmeshEdgeLocation & arEntryLocation, const Sphere & arSphere, const AngleSinCosArc & arArc, BSFastNavmeshEdgeLocation & arReturnLocation) const;
    bool DoubleCheckArcAgainstNavMesh(const BSFastNavmeshEdgeLocation & arEntryLocation, const Sphere & arSphere, const AngleSinCosArc & arArc) const;
    bool TripleCheckSegmentAgainstNavMesh(const BSFastNavmeshEdgeLocation & arStartLocation, const NiPoint3 & arEndLocation, BSFastNavmeshEdgeLocation & arReturnLocation, bool abStartNode, bool abGoalNode, bool abIgnoreLeft, bool abIgnoreRight, bool abAllowExtraRaycasts, float & arfRetCost) const;
private:
    bool CheckSegmentAgainstNavMeshAndComputeCost(const BSFastNavmeshEdgeLocation & arStartLocation, const NiPoint3 & arEndLocation, BSFastNavmeshEdgeLocation & arReturnLocation, float & arfRetCost) const;
    bool CheckSegmentAgainstNavMesh(const BSFastNavmeshEdgeLocation & arStartLocation, const NiPoint3 & arEndLocation, BSFastNavmeshEdgeLocation & arReturnLocation) const;
    const PathSmootherActorWidthCast & operator=(const PathSmootherActorWidthCast &);
    BSPathSmootherRayCastParams SmoothingParams;  // 0x0
    IPathSmootherRayCast & rCostComputingRaycast;  // 0x18
    float fRadius;  // 0x20
};
