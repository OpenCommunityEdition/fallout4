#pragma once
#include "bspathfinding/bsnavmeshsearch.h"

class BSNavmeshInfo;
class BSPathingLocation;
class BSPathingRequest;
class NiPoint3;
class PathingRequestOptimalLocation;
struct BSFastNavmeshEdgeHandle;
struct BSFastNavmeshTriLocation;
template <class T, class U> class AStarNode;
template <class T> class BSScrapArray;

class NavMeshSearchMaxCost : public BSNavmeshSearch {
public:
    NavMeshSearchMaxCost(PathingRequestOptimalLocation & arRequest, const BSScrapArray<const BSNavmeshInfo *> & arHighLevelSolution, const BSScrapArray<BSFastNavmeshEdgeHandle> & arBadNodeArray);
    virtual ~NavMeshSearchMaxCost();
    bool BuildNodePath(const BSFastNavmeshTriLocation & arStartNode, BSPathingLocation & arOptimalLocation, BSScrapArray<BSFastNavmeshTriLocation> & arReturnNodeArray, BSScrapArray<BSFastNavmeshEdgeHandle> & arReturnLinkArray);
    NiPoint3 FindClosestPoint(const NiPoint3 &, const BSFastNavmeshTriLocation &, const NiPoint3 &, const BSFastNavmeshTriLocation &, float);
    virtual bool IsGoalNode(const AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> * apNode);
    void SetMaxDistance(float afMaxDist) { fMaxDist = afMaxDist; }
private:
    BSPathingRequest & rCurrentRequest;  // 0x1b8
    const BSScrapArray<BSFastNavmeshEdgeHandle> & rBadNodes;  // 0x1c0
    const BSScrapArray<const BSNavmeshInfo *> & rHighLevelSolution;  // 0x1c8
    float fMaxDist;  // 0x1d0
    bool bHasGoalNode;  // 0x1d4
};
