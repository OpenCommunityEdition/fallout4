#pragma once
#include "bspathfinding/bsnavmeshsearch.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSNavmesh;
class BSNavmeshInfo;
class PathingRequestSafeStraightLine;
struct BSFastNavmeshEdgeHandle;
struct BSFastNavmeshTriLocation;
template <class T, class U> class AStarNode;
template <class T> class BSScrapArray;

class NavMeshSearchSLPoint : public BSNavmeshSearch {
public:
    NavMeshSearchSLPoint(const PathingRequestSafeStraightLine & arRequest, const BSScrapArray<const BSNavmeshInfo *> & arHighLevelSolution, const BSScrapArray<BSFastNavmeshEdgeHandle> & arBadNodeArray);
    virtual ~NavMeshSearchSLPoint();
    bool FindStraightLinePath(BSFastNavmeshTriLocation & arStartNode, BSFastNavmeshTriLocation & arGoalNode);
    bool BuildPathToSafeStraightLine(BSFastNavmeshTriLocation & arStartNode, BSFastNavmeshTriLocation & arGoalNode, BSScrapArray<BSFastNavmeshTriLocation> & arNodesA, BSScrapArray<BSFastNavmeshEdgeHandle> & arLinksA);
    bool CheckPointOnGoalCircle(const NiPoint3 & aCheck, const NiPoint3 & aTarget, BSNavmesh * apMesh, NiPoint3 & aOutValidPoint);
    void GetGoalLocation(NiPoint3 &aOut) const {
        aOut.x = GoalLocation.x;
        aOut.y = GoalLocation.y;
        aOut.z = GoalLocation.z;
    }
    virtual bool IsGoalNode(const AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> * apNode);
private:
#ifdef BETAVERSION
public:
    BSTArray<NiPoint3, BSTArrayHeapAllocator> TestedStartLocations;  // 0x1b8
    BSTArray<NiPoint3, BSTArrayHeapAllocator> TestedEndLocations;  // 0x1d0
    BSTArray<NiPoint3, BSTArrayHeapAllocator> TriangleCenters;  // 0x1e8
    BSTArray<NiPoint3, BSTArrayHeapAllocator> UnSnappedGoalLocations;  // 0x200
    BSTArray<NiPoint3, BSTArrayHeapAllocator> FinalGoalLocations;  // 0x218
    BSTArray<NiPoint3, BSTArrayHeapAllocator> FailedStraightLinePaths;  // 0x230
    BSTArray<NiPoint3, BSTArrayHeapAllocator> TestedProjectedTriangle;  // 0x248
private:
#endif
    NiPoint3 GoalLocation;  // 0x1b8
    NiPoint3 RightUnitVector;  // 0x1c4
    NiPoint3 TestStartPoint;  // 0x1d0
    const PathingRequestSafeStraightLine & rCurrentRequest;  // 0x1e0
    const BSScrapArray<BSFastNavmeshEdgeHandle> & rBadNodes;  // 0x1e8
    const BSScrapArray<const BSNavmeshInfo *> & rHighLevelSolution;  // 0x1f0
    float fMinValidRadius;  // 0x1f8
    float fMaxValidRadius;  // 0x1fc
};
