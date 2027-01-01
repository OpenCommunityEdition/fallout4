#pragma once
#include "bscore/bstarray.h"
#include "bspathfinding/astarsearch.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSNavmesh;
class BSPathingAvoidNodeArray;
class BSPathingLocation;
class BSTArrayHeapAllocator;
struct BSFastNavmeshTriLocation;
template <class T, class U> class AStarNode;
template <class T, int U> class BSTSmallArray;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class NavMeshSearchFitSphere : public AStarSearch<BSFastNavmeshTriLocation, void *, 3> {
public:
    typedef AStarNode<BSFastNavmeshTriLocation, void *> AStarNodeType;
    NavMeshSearchFitSphere();
    virtual ~NavMeshSearchFitSphere();
    bool FindClosestLocationForSphere(BSPathingLocation & arSearchStart, float afSearchRadius, float afSphereRadius, BSPathingLocation & arOutLocation, BSPathingAvoidNodeArray * apAvoidNodeArray, unsigned char aucActorTraversalFlags, bool abAllowWaterTriangles);
    virtual bool GetNodeConnections(const AStarNode<BSFastNavmeshTriLocation, void *> * apNode, BSTSmallArray<AStarNode<BSFastNavmeshTriLocation, void *> *, 3> & arRetNodes);
    virtual bool IsGoalNode(const AStarNode<BSFastNavmeshTriLocation, void *> * apNode);
private:
    NiPoint3 SearchCenter;  // 0x168
    float fSearchRadius;  // 0x174
    float fSphereRadius;  // 0x178
    BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> keepMeshesAround;  // 0x180
    BSPathingAvoidNodeArray * pAvoidNodeArray;  // 0x198
    bool bAllowWaterTriangles;  // 0x1a0
    unsigned char ucActorTraversalFlags;  // 0x1a1
};
