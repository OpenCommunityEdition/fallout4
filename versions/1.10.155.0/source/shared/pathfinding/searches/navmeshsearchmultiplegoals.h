#pragma once
#include "bscore/bsscraparray.h"
#include "bspathfinding/bsnavmeshsearch.h"

class BSPathingLocation;
struct BSFastNavmeshEdgeHandle;
struct BSFastNavmeshTriLocation;
struct INavmeshSearchFilterSet;
template <class T, class U> class AStarNode;

class NavMeshSearchMultipleGoals : public BSNavmeshSearch {
public:
    NavMeshSearchMultipleGoals();
    virtual ~NavMeshSearchMultipleGoals();
    unsigned int BuildNodePath(const BSFastNavmeshTriLocation & arStartNode, BSScrapArray<BSPathingLocation> & arGoalLocations, BSScrapArray<BSFastNavmeshTriLocation> & arReturnNodeArray, BSScrapArray<BSFastNavmeshEdgeHandle> & arReturnLinkArray, INavmeshSearchFilterSet & arFilters);
    virtual bool IsGoalNode(const AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> * apNode);
private:
    BSScrapArray<unsigned int> GoalNodeKeys;  // 0x1b8
    unsigned int iFirstGoalNodeFound;  // 0x1d8
};
