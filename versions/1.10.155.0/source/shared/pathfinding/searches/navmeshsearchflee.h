#pragma once
#include "bspathfinding/astarsearch.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#ifdef BETAVERSION
#include "bscore/bstarray.h"
class NiNode;
struct BSNavmeshSearchDebugData;
#endif

class BSNavmesh;
class PathingRequestFlee;
struct BSFastNavmeshEdgeHandle;
template <class T, class U> class AStarNode;
template <class T, int U> class BSTSmallArray;
template <class T> class BSScrapArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class NavMeshSearchFlee : public AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3> {
public:
    NavMeshSearchFlee();
    virtual ~NavMeshSearchFlee();
    bool BuildNodePath(const BSTSmartPointer<PathingRequestFlee, BSTSmartPointerIntrusiveRefCount> & aspRequest, const BSFastNavmeshTriLocation & arStartNode, BSScrapArray<BSFastNavmeshTriLocation> & arReturnNodeArray, BSScrapArray<BSFastNavmeshEdgeHandle> & arReturnLinkArray);
    void SetNodeData(AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> * apNode, BSNavmesh * apNavMesh, unsigned short aiTriangle) const;
    virtual bool GetNodeConnections(const AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> * apNode, BSTSmallArray<AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, 3> & aRetNodes);
    virtual bool IsGoalNode(const AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> * apNode);
private:
    BSTSmartPointer<PathingRequestFlee, BSTSmartPointerIntrusiveRefCount> spCurrentRequest;  // 0x168
    BSFastNavmeshTriLocation StartNode;  // 0x170
    NiPoint3 AvoidNodeCenter;  // 0x190
    float fDistanceUpperBound;  // 0x19c
    bool bFavorGoingTowardsGoal;  // 0x1a0
    NiPoint3 GoalLocation;  // 0x1a4
#ifdef BETAVERSION
public:
    void SetDebugData(BSTArray<BSNavmeshSearchDebugData> &aRetDebugData);
    void DrawSearch(int aiWhich, NiPointer<NiNode> &aspNode);
#endif
};
