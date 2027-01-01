#pragma once
#include "bscore/bstarray.h"
#include "bspathfinding/astarsearch.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmeshdef.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/ipathbuilder.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/combat/combatdefs.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSPathingLocation;
class BSPathingNode;
class BSPathingRequest;
class BSPathingSolution;
class BSTArrayHeapAllocator;
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
class CombatPathBuilder;
class CombatPathingGoalPolicy;
class CombatPathingRequest;
class CombatPathingSearchPolicy;
class NiPoint3;
struct BSFastNavmeshEdgeHandle;
struct BSFastNavmeshTriLocation;
struct BSNavmeshEdgeLocation;
struct BSRayCastPathRequest;
struct BSScrapNavmeshInfoPath;
template <class T, class U> class AStarNode;
template <class T, class U> struct BSTTuple;
template <class T, int U> class BSTSmallArray;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class CombatFlagsT;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class CombatRayCastPath {
public:
    typedef BSScrapArray<BSNavmeshEdgeLocation> EdgeScrapArray;
    typedef BSTArray<BSPathingNode, BSTArrayHeapAllocator> NodeArray;
    CombatRayCastPath();
protected:
    void BuildPath(BSRayCastPathRequest & arRequest);
public:
    bool BuildPath(const BSScrapArray<BSNavmeshEdgeLocation> & arStart, const BSPathingLocation & arEnd);
    bool BuildPath(const BSPathingLocation & arStart, const BSScrapArray<BSNavmeshEdgeLocation> & arEnd);
    bool BuildPath(const BSPathingLocation & arStart, const BSPathingLocation & arEnd);
    bool GetResult();
    bool GetResult(BSPathingLocation & arLocation);
    void ClearPath();
    void CopyToPath(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & arspPath);
    void SetRequest(const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> & arspRequest);
protected:
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;  // 0x0
    BSPathingLocation StartLocation;  // 0x8
    BSPathingLocation EndLocation;  // 0x38
    RAYCASTPATH_RESULT eResult;  // 0x68
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> PathNodeArray;  // 0x70
};

class CombatPathBuilder : public IPathBuilder {
public:
    enum STATE {
        NORMAL,
        RESUMING,
        RETRYING,
        WAITING,
        SUCCESS,
        FAILURE,
    };
    typedef BSScrapArray<BSNavmeshEdgeLocation> EdgeScrapArray;
    typedef BSScrapArray<BSFastNavmeshTriLocation> StartNodeScrapArray;
    virtual float GetGoalRadius() const { return GetTargetRadius(); }
protected:
    virtual void BuildPathStep() = 0;
    virtual void FinishPath();
    virtual CombatNavmeshSearch * CreateNavmeshSearch() = 0;
public:
    CombatPathBuilder(const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> & arspRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & arspSolution);
    virtual ~CombatPathBuilder();
    virtual bool BuildPath();
    const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> & QRequest() const { return spRequest; }
    const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & QPath() const { return spSolution; }
    const BSTSmartPointer<CombatNavmeshSearch, BSTSmartPointerIntrusiveRefCount> & QSearch() const;
    bool QWaiting() const;
    bool QFailed() const { return eState == FAILURE; }
    bool FindCloseEdges(BSPathingLocation & arLocation, float afRadius, BSScrapArray<BSNavmeshEdgeLocation> & arEdgeArray) const;
    bool FindCloseLocation(const NiPoint3 & arLocation, float afRadius, const NiPoint3 & arStartLocation, const BSScrapArray<BSNavmeshEdgeLocation> & arEdgeArray, BSPathingLocation & arCloseLocation) const;
    bool FindCloseLocation(BSPathingLocation & arLocation, float afRadius, const NiPoint3 & arStartLocation, BSPathingLocation & arCloseLocation) const;
    bool CheckPathingDistance(const NiPoint3 & arLocation1, const NiPoint3 & arLocation2, float afDistance) const;
    bool CheckStraightPath(BSPathingLocation & arStartLocation, BSPathingLocation & arEndLocation, bool abIgnoreAvoidNodes);
    bool CheckStraightPath(BSPathingLocation &, bool);
    bool CheckNavmeshPath(BSPathingLocation & arStartLocation, BSPathingLocation & arEndLocation);
    bool CheckNavmeshPath(BSPathingLocation & arEndLocation) { return CheckNavmeshPath(StartLocation, arEndLocation); }
    bool ResolvePathingLocation(BSPathingLocation & arLocation, bool abResolveHeight) const;
    const BSPathingLocation & QStartLocation() const { return StartLocation; }
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> & QBadLinkArray() { return BadLinkArray; }
    static void SetupPath(const BSPathingRequest & arRequest, BSPathingSolution & arPath);
    static bool SetupIncompletePath(BSPathingSolution & arPath);
protected:
    bool CheckValid() const;
    virtual bool CheckSearchFinished() const;
    bool ConstructPath(const CombatNavmeshSearch * apSearch);
    bool ConstructVirtualPath(const BSScrapNavmeshInfoPath & arInfoPath, const BSPathingLocation & arGoalLocation);
    bool CreateStartNodeArray(BSScrapArray<BSFastNavmeshTriLocation> & arStartNodeArray) const;
    bool CreateSearch();
    void RetryPathSearch(unsigned int auiStage);
    float GetTargetRadius() const;
    float GetTargetHeight() const;
    void AdvanceStage();
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;  // 0x8
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spSolution;  // 0x10
    BSPathingLocation StartLocation;  // 0x18
    CombatPathBuilder::STATE eState;  // 0x48
    unsigned int uiStage;  // 0x4c
    BSTSmartPointer<CombatNavmeshSearch, BSTSmartPointerIntrusiveRefCount> spSearch;  // 0x50
    ExpiredNavmeshesReadLock NavmeshLock;  // 0x58
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> BadLinkArray;  // 0x60
    unsigned int uiRetryCount;  // 0x78
};

template <class T, class U, class V>
class CombatPathBuilderT : public T {
public:
    CombatPathBuilderT(const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> & arspRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & arspSolution);
    virtual CombatNavmeshSearch * CreateNavmeshSearch();
};

class CombatPathBuilderStandard : public CombatPathBuilder {
public:
    enum STAGE {
        BUILD_HIGH_LEVEL_PATH,
        BUILD_STRAIGHT_RAYCAST_PATH,
        VALIDATE_START_AND_GOAL,
        BUILD_STRAIGHT_PATH,
        BUILD_DETAILED_PATH,
        CONSTRUCT_DETAILED_PATH,
        STAGE_COUNT,
    };
    CombatPathBuilderStandard(const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> & arspRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & arspSolution);
    const BSPathingLocation & QGoalLocation() { return GoalLocation; }
    virtual float GetGoalRadius() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathBuilderStandard");
        return uiclassType;
    }
protected:
    virtual void BuildPathStep();
    virtual void FinishPath();
    void BuildHighLevelPath();
    void BuildStraightRaycastPath();
    void ValidateStartAndGoal();
    void BuildStraightPath();
    void BuildDetailedPath();
    void ConstructDetailedPath();
    bool CheckGoalRadius(const NiPoint3 & arLocation) const;
    BSPathingLocation GoalLocation;  // 0x80
    NiPoint3 GoalRadiusLocation;  // 0xb0
    float fGoalRadiusOverride;  // 0xbc
    CombatRayCastPath RayCastPathArray[2];  // 0xc0
};

class CombatPathBuilderOpen : public CombatPathBuilder {
public:
    enum STAGE {
        VALIDATE_START,
        BUILD_DETAILED_PATH,
        CONSTRUCT_DETAILED_PATH,
        STAGE_COUNT,
    };
    CombatPathBuilderOpen(const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> & arspRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & arspSolution);
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathBuilderOpen");
        return uiclassType;
    }
protected:
    virtual void BuildPathStep();
    void ValidateStart();
    void BuildDetailedPath();
    void ConstructDetailedPath();
    CombatRayCastPath RayCastPath;  // 0x80
    NiPoint3 Destination;  // 0x108
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
    template <class T, class U> friend class AStarNode;

public:
    enum FLAGS {
        PROCESSED = 1,
        GOAL,
        PREFERRED = 4,
    };
    static CombatNavmeshSearchNode CreateNode(const BSFastNavmeshTriLocation & arSearchNode, float afDistance, unsigned short ausUserData, unsigned char aucGoalIndex, CombatFlagsT<char> aFlags);
    bool QFlag(char aFlags) const;
    unsigned char QFlags() const;
    bool QFlags(char) const;
    void SetFlag(char aFlags, bool abValue);
    float QDistance() const { return fDistance; }
    void SetDistance(float afDistance) { fDistance = afDistance; }
    unsigned short QUserData() const { return usUserData; }
    void SetUserData(unsigned short ausUserData) { usUserData = ausUserData; }
    unsigned char QGoalIndex() const { return ucGoalIndex; }
    void IncrementGoalIndex() { ++ucGoalIndex; }
protected:
    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation & arSearchNode, float afDistance, unsigned short ausUserData, unsigned char aucGoalIndex, CombatFlagsT<char> aFlags);
    CombatNavmeshSearchNode();
    float fDistance;  // 0x20
    unsigned short usUserData;  // 0x24
    unsigned char ucGoalIndex;  // 0x26
    CombatFlagsT<char> Flags;  // 0x27
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        NONE,
        FINISHED,
        FAILED,
    };
    typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> Node;
    typedef BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> SearchNodeArray;
    typedef BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> SearchLinkArray;
    typedef BSScrapArray<CombatNavmeshSearchNode> SearchNodeScrapArray;
    typedef BSScrapArray<BSFastNavmeshEdgeHandle> SearchLinkScrapArray;
    typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> > SearchConnectionScrapArray;
    typedef BSTSmallArray<AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> *, 3> NodeConnectionArray;
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * AddStartNode(const BSFastNavmeshTriLocation &, float) = 0;
    virtual void AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation> &) = 0;
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * AddNode(const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> *, float) = 0;
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * AddGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> &, const NiPoint3 &, unsigned short) = 0;
    virtual CombatNavmeshSearch::STATE Search() = 0;
    virtual CombatPathingGoalPolicy * GetGoalPolicy(unsigned int) = 0;
    virtual CombatPathingSearchPolicy * GetSearchPolicy(unsigned int) = 0;
    CombatNavmeshSearch(CombatPathBuilder * apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> & arspRequest);
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * GetOrAddNode(const CombatNavmeshSearchNode & arNode, const BSFastNavmeshEdgeHandle & arLink, AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * apParentNode, float afCostMult);
    CombatNavmeshSearchNode CreateSearchNode(const BSPathingLocation & arLocation);
    CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation & arSearchNode, float afDistance, unsigned short ausUserData, unsigned char aucGoalIndex, CombatFlagsT<char> aFlags);
    const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> & QRequest() const { return spRequest; }
    CombatPathBuilder & QBuilder() const { return *pBuilder; }
    const BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> & QNodeArray() const { return NodeArray; }
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> & QNodeArray() { return NodeArray; }
    const BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> & QLinkArray() const { return LinkArray; }
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> & QLinkArray() { return LinkArray; }
    const BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> & QWaypointArray() const { return WaypointArray; }
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> & QCurrentNode() const;
    bool QHasAlternateGoal() const { return pAlternateGoalNode != 0; }
    CombatNavmeshSearch::STATE QState() const { return eState; }
    void SetState(CombatNavmeshSearch::STATE aeState) { eState = aeState; }
protected:
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * AddWaypoint(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * apNode);
    void SetupSearch();
    CombatPathBuilder * pBuilder;  // 0x168
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;  // 0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // 0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // 0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray;  // 0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * pAlternateGoalNode;  // 0x1c0
    CombatNavmeshSearch::STATE eState;  // 0x1c8
};

template <class T, class U>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public T, public U {
public:
    CombatNavmeshSearchT(CombatPathBuilder * apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> & arspRequest);
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * AddStartNode(const BSFastNavmeshTriLocation & arStartNode, float afCost);
    virtual void AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation> & arStartNodeArray);
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * AddNode(const CombatNavmeshSearchNode & arNode, const BSFastNavmeshEdgeHandle & arLink, AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * apParentNode, float afCostMult);
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * AddGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> & arNode, const NiPoint3 & arLocation, unsigned short ausUserData);
    virtual CombatNavmeshSearch::STATE Search();
    T & QGoalPolicy();
    U & QSearchPolicy();
    virtual CombatPathingGoalPolicy * GetGoalPolicy(unsigned int auiType);
    virtual CombatPathingSearchPolicy * GetSearchPolicy(unsigned int auiType);
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> & QCurrentNode() const;
protected:
    bool StartSearch();
    void FinishSearch();
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CreateNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * apParentNode, const CombatNavmeshSearchNode & arNode, const BSFastNavmeshEdgeHandle & arLink);
    virtual bool GetNodeConnections(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * apNode, BSTSmallArray<AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> *, 3> & arNodes);
    virtual bool IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * apNode);
};
