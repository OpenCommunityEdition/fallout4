#pragma once
#include "bspathfinding/astarsearch.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#ifdef BETAVERSION
class NiNode;
#endif

class PathingRequestClosePoint;
struct BSFastNavmeshEdgeHandle;
struct BSNavmeshTriangle;
struct NavmeshSearchClosePointFilters;
template <class T, class U> class AStarNode;
template <class T, int U> class BSTSmallArray;
template <class T> class BSScrapArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class NavMeshSearchClosePoint : public AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3> {
public:
    NavMeshSearchClosePoint();
    virtual ~NavMeshSearchClosePoint();
    bool BuildNodePath(const BSTSmartPointer<PathingRequestClosePoint, BSTSmartPointerIntrusiveRefCount> & aspRequest, const BSFastNavmeshTriLocation & arStartNode, BSScrapArray<BSFastNavmeshTriLocation> & arReturnNodeArray, BSScrapArray<BSFastNavmeshEdgeHandle> & arReturnLinkArray);
    void SetNodeData(AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> * apNode, const BSFastNavmeshTriLocation & arTriLocation, const BSNavmeshTriangle * apTriangle) const;
    virtual bool GetNodeConnections(const AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> * apNode, BSTSmallArray<AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, 3> & arRetNodes);
    virtual bool IsGoalNode(const AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> * apNode);
private:
    BSTSmartPointer<PathingRequestClosePoint, BSTSmartPointerIntrusiveRefCount> spCurrentRequest;  // 0x168
    BSFastNavmeshTriLocation StartNode;  // 0x170
    float fMinDistance;  // 0x190
    NiPoint3 Origin;  // 0x194
    NiPoint3 Result;  // 0x1a0
    NiPoint3 AvoidNodeCenter;  // 0x1ac
    float fDistanceUpperBound;  // 0x1b8
    NavmeshSearchClosePointFilters * pFilters;  // 0x1c0
    bool bAllowWater;  // 0x1c8
#ifdef BETAVERSION
public:
    void DrawSearch(int aiWhich, NiPointer<NiNode> &aspNode);
#endif
};
