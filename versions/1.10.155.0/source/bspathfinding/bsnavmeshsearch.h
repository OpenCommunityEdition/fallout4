#pragma once
#include "bspathfinding/astarsearch.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#ifdef BETAVERSION
#include "bscore/bstarray.h"
struct BSNavmeshSearchDebugData;
#endif

class NiNode;
struct BSFastNavmeshEdgeHandle;
struct BSFastNavmeshTriHandle;
struct INavmeshSearchFilterSet;
template <class T, class U> class AStarNode;
template <class T, int U> class BSTSmallArray;
template <class T> class BSScrapArray;
template <class T> class NiPointer;

class BSNavmeshSearch : public AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3> {
public:
    BSNavmeshSearch();
    virtual ~BSNavmeshSearch();
    bool BuildNodePath(const BSFastNavmeshTriLocation & arStartNode, const BSFastNavmeshTriLocation & arGoalNode, BSScrapArray<BSFastNavmeshTriLocation> & arReturnNodeArray, BSScrapArray<BSFastNavmeshEdgeHandle> & arReturnLinkArray, INavmeshSearchFilterSet & arFilters, const BSScrapArray<BSFastNavmeshTriLocation> * apOptionalStartsArray);
    void SetNodeData(AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> * apNode, const BSFastNavmeshTriLocation & arTriLocation) const;
    virtual bool GetNodeConnections(const AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> * apNode, BSTSmallArray<AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> *, 3> & arRetNodes);
    virtual bool IsGoalNode(const AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> * apNode);
    bool GetSearchedTriangles(BSScrapArray<BSFastNavmeshTriHandle> & arRetTriangles);
    void DrawSearch(int aiWhich, NiPointer<NiNode> & aspNode);
protected:
    BSFastNavmeshTriLocation StartNode;  // 0x168
    BSFastNavmeshTriLocation GoalNode;  // 0x188
    INavmeshSearchFilterSet * pFilters;  // 0x1a8
    float fPreferredTriangleMultiplier;  // 0x1b0
#ifdef BETAVERSION
public:
    void SetDebugData(BSTArray<BSNavmeshSearchDebugData> &aRetDebugData);
#endif
};
