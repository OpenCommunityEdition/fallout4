#pragma once
#include "bscore/bsscraparray.h"
#include "bspathfinding/anglesincos.h"
#include "bspathfinding/astarsearch.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmeshdef.h"

class BSPathSmootherPOVSearch;
class BSPathingRequest;
class IPathSmootherTracker;
class NiPoint3;
struct AngleSinCosArc;
struct BSFastNavmeshEdgeHandle;
struct BSPathSmootherPOV;
struct BSPathSmootherPOVLink;
struct BSPathSmootherPOVNode;
struct IPathSmootherRayCast;
struct IPathingNodeGenerator;
struct ISmoothingRayValidator;
struct PathEdgeVert;
struct Sphere;
template <class T, class U> class AStarNode;
template <class T, int U> class BSTSmallArray;

struct BSPathSmootherPOVNode {
    BSPathSmootherPOVNode(const BSPathSmootherPOVNode & arPOVNode) : rPOV(arPOVNode.rPOV), eDir(arPOVNode.eDir) {}
    BSPathSmootherPOVNode(const BSPathSmootherPOV & arPOV, ANGLE_DIRECTION aeDir) : rPOV(arPOV), eDir(aeDir) {}
private:
    const BSPathSmootherPOVNode & operator=(const BSPathSmootherPOVNode &);
public:
    const BSPathSmootherPOV & rPOV;  // 0x0
    ANGLE_DIRECTION eDir;  // 0x8
};

struct BSPathSmootherPOVLink {
    AngleSinCos ExitAngle;  // 0x0
    AngleSinCos EntryAngle;  // 0x8
    BSFastNavmeshEdgeLocation ExitLocation;  // 0x10
    BSFastNavmeshEdgeLocation EntryLocation;  // 0x38
};

class BSPathSmootherPOVSearch : public AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12> {
    BSPathSmootherPOVSearch(const BSPathSmootherPOVSearch &);
public:
    BSPathSmootherPOVSearch(BSPathingRequest & arRequest, BSScrapArray<BSFastNavmeshEdgeHandle> & arBadNodes, const BSScrapArray<BSFastNavmeshTriLocation> & arTriSolution, const BSScrapArray<BSFastNavmeshEdgeHandle> & arLinks, IPathSmootherRayCast & arPreferredRayCast, ISmoothingRayValidator & arRayValidator, IPathingNodeGenerator & arNodeGenerator);
    virtual ~BSPathSmootherPOVSearch();
    bool SmoothPath(const BSFastNavmeshTriLocation & arStartTriLocation, const BSFastNavmeshTriLocation & arGoalTriLocation);
    virtual bool GetNodeConnections(const AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> * apNode, BSTSmallArray<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, 12> & arRetNodes);
    virtual bool IsGoalNode(const AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> * apNode);
private:
    void BuildPOVList();
    void ClearPOVList();
    void AddStartPOV();
    void AddPOVsFromTrianglePath();
    void AddPOVForVert(const BSScrapArray<PathEdgeVert> & arVerts, const unsigned int aiIndex, const bool abMakeLeftPOV);
    void AddPOVsFromAvoidNodes();
    void AddPOVsFromStaticAvoidNodes();
    void AddGoalPOV();
    void AddGoalPOVsForGoalsOnNavMeshEdge();
    void CreatePathingNodes(const BSScrapArray<BSPathSmootherPOVNode> & arNodes, const BSScrapArray<BSPathSmootherPOVLink> & arLinks);
    bool AddIntersectingPOVsAsBadNodes();
    bool CheckAndAddNodeConnection(const AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> * apNode, const BSPathSmootherPOV & arPOV, BSTSmallArray<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, 12> & arRetNodes);
    void CheckAndAddNodeConnections(const BSScrapArray<BSPathSmootherPOV *> & arArray, const AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> * apNode, BSTSmallArray<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *, 12> & arRetNodes);
    bool CheckSegmentAgainstAvoidNodes(const BSPathSmootherPOV & arPrevPOV, const BSPathSmootherPOV & arNextPOV, const NiPoint3 & arStart, const NiPoint3 & arGoal, float & arfRetCost);
    const BSPathSmootherPOVSearch & operator=(const BSPathSmootherPOVSearch &);
    BSPathingRequest & rRequest;  // 0x1b0
    BSFastNavmeshTriLocation StartTriLocation;  // 0x1b8
    BSFastNavmeshTriLocation GoalTriLocation;  // 0x1d8
    IPathSmootherRayCast & rPreferredRayCast;  // 0x1f8
    ISmoothingRayValidator & rRayValidator;  // 0x200
    IPathingNodeGenerator & rNodeGenerator;  // 0x208
    const BSScrapArray<BSFastNavmeshTriLocation> & rTriangles;  // 0x210
    const BSScrapArray<BSFastNavmeshEdgeHandle> & rEdges;  // 0x218
    BSScrapArray<BSFastNavmeshEdgeHandle> & rBadNodes;  // 0x220
    BSScrapArray<BSPathSmootherPOV *> LeftPOVs;  // 0x228
    BSScrapArray<BSPathSmootherPOV *> RightPOVs;  // 0x248
    BSScrapArray<BSPathSmootherPOV *> AvoidNodePOVs;  // 0x268
    BSScrapArray<BSPathSmootherPOV *> StartEdgeHelperPOVs;  // 0x288
    BSScrapArray<BSPathSmootherPOV *> GoalEdgeHelperPOVs;  // 0x2a8
    BSScrapArray<BSPathSmootherPOV *> AvoidNodeHelpers;  // 0x2c8
    BSPathSmootherPOV * pStartPov;  // 0x2e8
    BSPathSmootherPOV * pGoalPov;  // 0x2f0
    IPathSmootherTracker * pTracker;  // 0x2f8
};

class IPathSmootherTracker {
public:
    virtual ~IPathSmootherTracker();
    virtual void AddPOV(const Sphere &) = 0;
    virtual void AddRayTest(const NiPoint3 &, const NiPoint3 &, bool) = 0;
    virtual void AddArcTest(const Sphere &, const AngleSinCosArc &, bool) = 0;
private:
    IPathSmootherTracker(const IPathSmootherTracker &);
public:
    IPathSmootherTracker();
private:
    const IPathSmootherTracker & operator=(const IPathSmootherTracker &);
};
