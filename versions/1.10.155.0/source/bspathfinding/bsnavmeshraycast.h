#pragma once
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshdef.h"

class BSNavmesh;
class BSNavmeshRaycast;
class FindMatchingEdgeFunctorKeepSmartPointers;
class FindMatchingEdgeFunctorUseHandles;
class NiPoint3;
class NullEdgeTraversalFunctor;
struct BSFastNavmeshEdgeHandle;
struct BSFastNavmeshEdgeLocation;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class BSNavmeshRaycast {
    BSNavmeshRaycast(const BSNavmeshRaycast &);
public:
    BSNavmeshRaycast(const BSFastNavmeshEdgeLocation & arStartLocation, const NiPoint3 & arGoalLocation) :
        rStartLocation(arStartLocation),
        rGoalLocation(arGoalLocation) {
    }
private:
    bool FindExitEdge(BSFastNavmeshEdgeLocation & arINOUTCurrentEdge, const NiPoint3 & arRayStart, const NiPoint3 & arRayEnd) {
        arINOUTCurrentEdge.iEdgeIndex = arINOUTCurrentEdge.pNavMesh->FindExitEdge(arINOUTCurrentEdge.usTriangle, arRayStart, arRayEnd,
                                                arINOUTCurrentEdge.Location);
        return arINOUTCurrentEdge.iEdgeIndex != -1;
    }
    const BSNavmeshRaycast & operator=(const BSNavmeshRaycast &);
public:
    static const float fEpsilonSC;
private:
    const BSFastNavmeshEdgeLocation & rStartLocation;  // 0x0
    const NiPoint3 & rGoalLocation;  // 0x8
};

class FindMatchingEdgeFunctorKeepSmartPointers {
    FindMatchingEdgeFunctorKeepSmartPointers(const FindMatchingEdgeFunctorKeepSmartPointers & arKeepMeshes);
public:
    FindMatchingEdgeFunctorKeepSmartPointers(BSScrapArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> > & arKeepMeshes) :
        rKeepMeshes(arKeepMeshes) {
    }
    bool operator()(const BSFastNavmeshEdgeHandle & arSource, BSFastNavmeshEdgeHandle & arDest);
private:
    FindMatchingEdgeFunctorKeepSmartPointers & operator=(const FindMatchingEdgeFunctorKeepSmartPointers &);
    BSScrapArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> > & rKeepMeshes;  // 0x0
};

class FindMatchingEdgeFunctorUseHandles {
    FindMatchingEdgeFunctorUseHandles(const FindMatchingEdgeFunctorUseHandles &);
public:
    FindMatchingEdgeFunctorUseHandles() {}
    bool operator()(const BSFastNavmeshEdgeHandle & arSource,
                  BSFastNavmeshEdgeHandle & arDest) { return BSNavmesh::GetMatchingEdge(arSource, arDest); }
private:
    FindMatchingEdgeFunctorUseHandles & operator=(const FindMatchingEdgeFunctorUseHandles &);
};

class NullEdgeTraversalFunctor {
    NullEdgeTraversalFunctor(const NullEdgeTraversalFunctor &);
public:
    NullEdgeTraversalFunctor() {}
    bool operator()(const BSFastNavmeshEdgeLocation &, const BSFastNavmeshEdgeHandle &, const EDGE_EXTRA_INFO_TYPE) { return true; }
private:
    const NullEdgeTraversalFunctor & operator=(const NullEdgeTraversalFunctor &);
};
