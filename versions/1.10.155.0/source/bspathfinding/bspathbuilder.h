#pragma once
#include "bspathfinding/bsnavmeshdef.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/ipathbuilder.h"
#include "bssystem/bstsmartpointer.h"

class BSNavmesh;
class BSNavmeshInfo;
class BSPathingNode;
class BSPathingRequest;
class BSPathingSolution;
class BSVirtualPathingNode;
class IPathBuilderTracker;
class NiPoint3;
class ScrapHeap;
struct BSFastNavmeshEdgeHandle;
struct BSFastNavmeshTriLocation;
struct BSNavmeshEdgeLocation;
template <class T, class U> class BSTScrapHashMap;
template <class T> class BSScrapArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class BSPathBuilder : public IPathBuilder {
public:
    enum ADD_NODES_FROM_NAVMESH_RESULT {
        ADD_NODES_FROM_NAVMESH_RESULT_INVALID = -1,
        ADD_NODES_FROM_NAVMESH_RESULT_OK,
        ADD_NODES_FROM_NAVMESH_RESULT_INCOMPLETE,
        ADD_NODES_FROM_NAVMESH_RESULT_FAILED,
    };
    struct VirtualNodeSegment {
        int iFirstVirtualNode;  // 0x0
        int iLastVirtualNode;  // 0x4
        bool bHasNavMeshes;  // 0x8
    };
    BSPathBuilder(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspSolution);
    virtual ~BSPathBuilder();
    virtual bool BuildPath();
    virtual bool CheckSearchFinished() const;
    BSPathing::UPDATE_DETAILED_PATH_RESULT UpdateDetailedPath(unsigned int aiCurrentVirtualNodeIndex, const NiPoint3 & aCurrentActorLocation);
    BSPathing::UPDATE_DETAILED_PATH_RESULT UpdatePathMoveToLow();
    BSPathing::UPDATE_DETAILED_PATH_RESULT UpdatePathMoveToHigh(unsigned int aiCurrentVirtualNodeIndex);
    void ApplyMeanderSettings();
private:
    bool BuildNavMeshInfoPath(const BSNavmeshInfo * apStartMesh, const BSNavmeshInfo * apGoalMesh);
    bool BuildTeleportDoorPath();
    bool BuildHighLevelPath(const BSNavmeshInfo * apStartMesh, const BSNavmeshInfo * apGoalMesh);
    bool FindLoadedNodeIndices(unsigned int aiFirstHighLevelNode, int & arFirstLoadedNodeIndex, int & arLastLoadedNodeIndex);
    bool BuildDetailedPath(unsigned int aiFirstHighLevelNode);
    bool BuildDetailedPathForLoadedVirtualNodes();
    bool FindVirtualNodeSegments(BSScrapArray<BSPathBuilder::VirtualNodeSegment> & aRetSegmentArray);
    bool BuildNavMeshPathForVirtualNodes(unsigned int aiFirstVirtualNodeIndex, unsigned int aiLastVirtualNodeIndex);
    BSPathBuilder::ADD_NODES_FROM_NAVMESH_RESULT AddNodesFromNavMesh(BSPathingLocation & aStartLocation, BSPathingLocation & aGoalLocation, unsigned int aiFirstVirtualNodeIndex, unsigned int aiLastVirtualNodeIndex, const BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> > & aspLoadedNavmeshes);
    bool BuildStraightPathForVirtualNodes(unsigned int aiFirstVirtualNodeIndex, unsigned int aiLastVirtualNodeIndex);
    RAYCASTPATH_RESULT BuildPathToNavMeshSearchStart(unsigned int aiFirstVirtualNodeIndex, BSScrapArray<BSPathingNode> & aRetPath, BSScrapArray<BSNavmeshEdgeLocation> & aRetEdges);
    RAYCASTPATH_RESULT BuildPathFromNavMeshSearchGoal(unsigned int aiLastVirtualNodeIndex, BSScrapArray<BSPathingNode> & aRetPath, BSScrapArray<BSNavmeshEdgeLocation> & aRetEdges);
    RAYCASTPATH_RESULT BuildPathToValidNavMeshTriangle(BSPathingLocation & aStartLocation, BSScrapArray<BSPathingNode> & aRetPath, bool abStart, BSScrapArray<BSNavmeshEdgeLocation> & aRetEdges);
    RAYCASTPATH_RESULT BuildStraightPathUsingRayCasts(BSPathingLocation & aStartLocation, BSPathingLocation & aGoalLocation, BSScrapArray<BSPathingNode> & aRetPath);
    bool GetStartLocation(BSVirtualPathingNode * apPrevNode, BSVirtualPathingNode * apCurrentNode, BSPathingLocation * apRetPathingLocation);
    bool GetEndLocation(BSVirtualPathingNode * apCurrentNode, BSVirtualPathingNode * apNextNode, BSPathingLocation * apRetPathingLocation);
    bool CheckClosestEdgeToGoal(unsigned int aiLastVirtualNodeIndex, const BSScrapArray<BSNavmeshEdgeLocation> & aEndEdges, BSScrapArray<BSPathingNode> & aEndNodes);
    bool FindEntryPoint(BSVirtualPathingNode * apPrevNode, BSVirtualPathingNode * apCurrentNode, BSPathingLocation & aRetLocation);
    bool FindExitPoint(BSVirtualPathingNode * apCurrentNode, BSVirtualPathingNode * apNextNode, BSPathingLocation & aRetLocation);
    bool FindClosestOpenEdge(BSVirtualPathingNode * apCurrentNode, const NiPoint3 & apDestLocation, BSPathingLocation * apRetPathingLocation, bool abStartingLocation);
    bool FindClosestOpenEdge(BSPathingLocation aStartLocation, BSPathingLocation & aRetLocation, bool abStart);
    bool TryBuildStraightPath(BSPathingLocation & aStartLocation, BSPathingLocation & aGoalLocation);
    bool CheckStraightPath(BSPathingLocation & aStartLocation, BSPathingLocation & aGoalLocation) const;
    bool RunNavMeshSearch(BSPathingLocation & aStartLocation, BSPathingLocation & aGoalLocation, const BSScrapArray<BSFastNavmeshEdgeHandle> & arBadNodes, BSScrapArray<BSFastNavmeshTriLocation> & aNodes, BSScrapArray<BSFastNavmeshEdgeHandle> & aLinks, const BSScrapArray<const BSNavmeshInfo *> & arDetailedPathInfos);
    bool RunPathSmoother(BSPathingLocation & aStartLocation, BSPathingLocation & aGoalLocation, BSScrapArray<BSFastNavmeshEdgeHandle> & arBadNodes, const BSScrapArray<BSFastNavmeshTriLocation> & aNodes, const BSScrapArray<BSFastNavmeshEdgeHandle> & aLinks);
    bool ValidateCurvatureOrClearTangentAtNode(BSPathingSolution & arPath, const unsigned int aNodeToCheckC, const float aRadiusC);
    IPathBuilderTracker & QTracker() const;
public:
    static bool bCreateDebugText;
    static bool bCreateDebugRendering;
private:
    BSPathingLocation StartLocation;  // 0x8
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;  // 0x38
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spSolution;  // 0x40
    ScrapHeap * pScrapHeap;  // 0x48
    bool bPathUpdate;  // 0x50
};
