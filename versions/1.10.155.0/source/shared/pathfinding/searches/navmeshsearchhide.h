#pragma once
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmeshsearch.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSNavmeshInfo;
class PathingRequestHide;
struct BSFastNavmeshEdgeHandle;
template <class T, class U> class AStarNode;
template <class T> class BSScrapArray;

class NavMeshSearchHide : public BSNavmeshSearch {
public:
    NavMeshSearchHide(PathingRequestHide & arRequest, const BSScrapArray<const BSNavmeshInfo *> & arHighLevelSolution, const BSScrapArray<BSFastNavmeshEdgeHandle> & arBadNodeArray);
    virtual ~NavMeshSearchHide();
    bool BuildNodePath(const BSFastNavmeshTriLocation & arStartNode, BSScrapArray<BSFastNavmeshTriLocation> & arReturnNodeArray, BSScrapArray<BSFastNavmeshEdgeHandle> & arReturnLinkArray);
    virtual bool IsGoalNode(const AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> * apNode);
private:
    PathingRequestHide & rCurrentHideRequest;  // 0x1b8
    BSFastNavmeshTriLocation StartNode;  // 0x1c0
    const BSScrapArray<BSFastNavmeshEdgeHandle> & rBadNodes;  // 0x1e0
    const BSScrapArray<const BSNavmeshInfo *> & rHighLevelSolution;  // 0x1e8
    NiPoint3 AvoidNodeCenter;  // 0x1f0
    float fDistanceUpperBound;  // 0x1fc
    NiPoint3 ThreatLocation;  // 0x200
};
