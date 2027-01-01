#pragma once
#include "bspathfinding/astarsearch.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bssystem/bstsmartpointer.h"

class BSNavmesh;
class BSPathingLOSMap;
class BSTArrayHeapAllocator;
class NiNode;
class PathingRequestLOS;
struct BSFastNavmeshEdgeHandle;
template <class T, class U> class AStarNode;
template <class T, class U> class BSTArray;
template <class T, int U> class BSTSmallArray;
template <class T> class NiPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class NavMeshSearchLOS : public AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3> {
public:
    NavMeshSearchLOS();
    virtual ~NavMeshSearchLOS();
    bool BuildNodePath(const BSTSmartPointer<PathingRequestLOS, BSTSmartPointerIntrusiveRefCount> & aspRequest, const BSFastNavmeshTriLocation & arStartNode, BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator> & arReturnNodeArray, BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> & arReturnLinkArray);
    void SetNodeData(AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> * apNode, BSNavmesh * apNavMesh, unsigned short aiTriangle) const;
    virtual bool GetNodeConnections(const AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> * apNode, BSTSmallArray<AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, 3> & aRetNodes);
    virtual bool IsGoalNode(const AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> * apNode);
    void DrawSearch(int aiWhich, NiPointer<NiNode> & aspNode);
    const AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *GetFirstIgnoredGoal() const { return pFirstIgnoredGoal; }
    const AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *GetLastValidNode() const { return pLastValidNode; }
    const AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *GetClosestNode() const { return pClosestNode; }
    BSPathingLOSMap *GetLOSMap() const { return spLOSMap.GetPtr(); }
private:
    BSTSmartPointer<PathingRequestLOS, BSTSmartPointerIntrusiveRefCount> spCurrentRequest;  // 0x168
    BSFastNavmeshTriLocation StartNode;  // 0x170
    BSTSmartPointer<BSPathingLOSMap, BSTSmartPointerIntrusiveRefCount> spLOSMap;  // 0x190
    bool bHasGoalNode;  // 0x198
    BSFastNavmeshTriLocation GoalNode;  // 0x1a0
    char cMinLOSScore;  // 0x1c0
    const AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> * pFirstIgnoredGoal;  // 0x1c8
    const AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> * pLastValidNode;  // 0x1d0
    const AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> * pClosestNode;  // 0x1d8
    float fClosestNodeDistanceSquared;  // 0x1e0
};
