#pragma once
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshdef.h"
#include "bspathfinding/bsnavmeshmath.h"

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

    // Follows the ray from triangle to triangle. The first functor finds the edge on the other side of an edge, the second one says
    // whether the ray may cross there. Returns whether the ray came to its end; arOutLocation is the last place on it.
    template <class FindMatchingEdgeFunctor, class TraverseFunctor>
    bool Cast(FindMatchingEdgeFunctor &arFindMatchingEdgeFunctor, TraverseFunctor &arTraverseFunctor,
              BSFastNavmeshEdgeLocation &arOutLocation) {
        bool bRes = rStartLocation.pNavMesh != nullptr;
        if (bRes) {
            NiPoint3 RayStart(rStartLocation.Location);
            NiPoint3 RayEnd(rGoalLocation);
            BSFastNavmeshEdgeLocation hCurrentEdge(rStartLocation);
            unsigned int uiSafetyCounter = 0;

            do {
                if (!FindExitEdge(hCurrentEdge, RayStart, RayEnd))
                    break;

                uiSafetyCounter++;
                bRes = uiSafetyCounter < 1000;
                if (!bRes)
                    break;

                BSFastNavmeshEdgeHandle hMatchingEdge;
                EDGE_EXTRA_INFO_TYPE EdgeType = BSNavmesh::GetEdgeType(hCurrentEdge);
                bRes = arFindMatchingEdgeFunctor(hCurrentEdge, hMatchingEdge) && arTraverseFunctor(hCurrentEdge, hMatchingEdge, EdgeType);
                if (!bRes)
                    break;

                // The two edges of a portal or a ledge are not at the same place: go on from the other one, a little inside its triangle.
                if (EdgeType != -1) {
                    NiPoint3 EdgeVert0;
                    NiPoint3 EdgeVert1;
                    bRes = hMatchingEdge.pNavMesh->GetEdgeVertices(hMatchingEdge.usTriangle, hMatchingEdge.iEdgeIndex, &EdgeVert0,
                                                &EdgeVert1);
                    if (!bRes)
                        break;

                    float fSegmentParameter = 0.5f;
                    BSNavmeshMath::LineSegmentToLine2DIntersection(EdgeVert0, EdgeVert1, RayStart, RayEnd, fSegmentParameter);
                    BSClamp(fSegmentParameter, 0.0f, 1.0f);
                    RayStart = EdgeVert0 + fSegmentParameter * (EdgeVert1 - EdgeVert0);

                    NiPoint3 TriCenter = hMatchingEdge.pNavMesh->GetCenter(hMatchingEdge.usTriangle);
                    RayStart += (TriCenter - RayStart) * fEpsilonSC;

                    if ((EdgeVert1 - EdgeVert0).Cross(RayEnd - RayStart).z <= 0.0f)
                        RayEnd = RayStart;
                }

                hCurrentEdge.pNavMesh = hMatchingEdge.pNavMesh;
                hCurrentEdge.usTriangle = hMatchingEdge.usTriangle;
                hCurrentEdge.iEdgeIndex = hMatchingEdge.iEdgeIndex;
            } while (hCurrentEdge.iEdgeIndex != -1);

            arOutLocation = hCurrentEdge;
            if (bRes) {
                arOutLocation.iEdgeIndex = -1;
                float fTriZ = RayEnd.z;
                arOutLocation.pNavMesh->ComputeTriangleZForLocation(arOutLocation.usTriangle, RayEnd, fTriZ);
                arOutLocation.Location.x = RayEnd.x;
                arOutLocation.Location.y = RayEnd.y;
                arOutLocation.Location.z = fTriZ;
            }
        }
        return bRes;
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
