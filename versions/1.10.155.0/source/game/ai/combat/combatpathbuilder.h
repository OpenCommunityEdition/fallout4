#pragma once
#include <limits.h>
#include "bscore/bsassert.h"
#include "bscore/bstarray.h"
#include "bspathfinding/astarsearch.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmeshdef.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/ipathbuilder.h"
#include "bssystem/bstsmartpointer.h"
#include "bsmain/setting.h"
#include "bspathfinding/bspathingnode.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatpathingrequest.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\ai\\combat\\CombatPathBuilder.h"

class BSPathingLocation;
class BSPathingNode;
class BSPathingRequest;
class BSPathingSolution;
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
class CombatPathBuilder;
class CombatPathingGoalPolicy;
class CombatPathingRequest;
class CombatPathingSearchPolicy;
struct BSFastNavmeshEdgeHandle;
struct BSFastNavmeshTriLocation;
struct BSNavmeshEdgeLocation;
struct BSRayCastPathRequest;
struct BSScrapNavmeshInfoPath;
template <class T, class U> class AStarNode;
template <class T, class U> struct BSTTuple;

class CombatRayCastPath {
public:
    typedef BSScrapArray<BSNavmeshEdgeLocation> EdgeScrapArray;
    typedef BSTArray<BSPathingNode> NodeArray;
    CombatRayCastPath() : eResult(RCP_SUCCESS) {}
protected:
    void BuildPath(BSRayCastPathRequest &arRequest);
public:
    bool BuildPath(const BSScrapArray<BSNavmeshEdgeLocation> &arStart, const BSPathingLocation &arEnd);
    bool BuildPath(const BSPathingLocation &arStart, const BSScrapArray<BSNavmeshEdgeLocation> &arEnd);
    bool BuildPath(const BSPathingLocation &arStart, const BSPathingLocation &arEnd);
    bool GetResult();
    bool GetResult(BSPathingLocation &arLocation);
    void ClearPath() { PathNodeArray.Clear(); }
    void CopyToPath(const BSTSmartPointer<BSPathingSolution> &arspPath);
    void SetRequest(const BSTSmartPointer<CombatPathingRequest> &arspRequest) { spRequest = arspRequest; }
protected:
    BSTSmartPointer<CombatPathingRequest> spRequest;
    BSPathingLocation StartLocation;
    BSPathingLocation EndLocation;
    RAYCASTPATH_RESULT eResult;
    BSTArray<BSPathingNode> PathNodeArray;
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
    virtual CombatNavmeshSearch *CreateNavmeshSearch() = 0;
public:
    CombatPathBuilder(const BSTSmartPointer<CombatPathingRequest> &arspRequest, const BSTSmartPointer<BSPathingSolution> &arspSolution);
    virtual ~CombatPathBuilder();
    virtual bool BuildPath();
    const BSTSmartPointer<CombatPathingRequest> &QRequest() const { return spRequest; }
    const BSTSmartPointer<BSPathingSolution> &QPath() const { return spSolution; }
    const BSTSmartPointer<CombatNavmeshSearch> &QSearch() const;
    bool QWaiting() const;
    bool QFailed() const { return eState == FAILURE; }
    bool FindCloseEdges(BSPathingLocation &arLocation, float afRadius, BSScrapArray<BSNavmeshEdgeLocation> &arEdgeArray) const;
    bool FindCloseLocation(const NiPoint3 &arLocation, float afRadius, const NiPoint3 &arStartLocation,
                           const BSScrapArray<BSNavmeshEdgeLocation> &arEdgeArray, BSPathingLocation &arCloseLocation) const;
    bool FindCloseLocation(BSPathingLocation &arLocation, float afRadius, const NiPoint3 &arStartLocation,
                           BSPathingLocation &arCloseLocation) const;
    bool CheckPathingDistance(const NiPoint3 &arLocation1, const NiPoint3 &arLocation2, float afDistance) const;
    bool CheckStraightPath(BSPathingLocation &arStartLocation, BSPathingLocation &arEndLocation, bool abIgnoreAvoidNodes);
    bool CheckStraightPath(BSPathingLocation &, bool);
    bool CheckNavmeshPath(BSPathingLocation &arStartLocation, BSPathingLocation &arEndLocation);
    bool CheckNavmeshPath(BSPathingLocation &arEndLocation) { return CheckNavmeshPath(StartLocation, arEndLocation); }
    bool ResolvePathingLocation(BSPathingLocation &arLocation, bool abResolveHeight) const;
    const BSPathingLocation &QStartLocation() const { return StartLocation; }
    BSTArray<BSFastNavmeshEdgeHandle> &QBadLinkArray() { return BadLinkArray; }
    static void SetupPath(const BSPathingRequest &arRequest, BSPathingSolution &arPath);
    static bool SetupIncompletePath(BSPathingSolution &arPath);
protected:
    bool CheckValid() const;
    virtual bool CheckSearchFinished() const;
    bool ConstructPath(const CombatNavmeshSearch *apSearch);
    bool ConstructVirtualPath(const BSScrapNavmeshInfoPath &arInfoPath, const BSPathingLocation &arGoalLocation);
    bool CreateStartNodeArray(BSScrapArray<BSFastNavmeshTriLocation> &arStartNodeArray) const;
    bool CreateSearch();
    void RetryPathSearch(unsigned int auiStage);
    float GetTargetRadius() const;
    float GetTargetHeight() const;
    void AdvanceStage();
    BSTSmartPointer<CombatPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spSolution;
    BSPathingLocation StartLocation;
    CombatPathBuilder::STATE eState;
    unsigned int uiStage;
    BSTSmartPointer<CombatNavmeshSearch> spSearch;
    ExpiredNavmeshesReadLock NavmeshLock;
    BSTArray<BSFastNavmeshEdgeHandle> BadLinkArray;
    unsigned int uiRetryCount;
};

// A builder of class T whose searches use the policies.
template <class T, class U, class V>
class CombatPathBuilderT : public T {
public:
    CombatPathBuilderT(const BSTSmartPointer<CombatPathingRequest> &arspRequest, const BSTSmartPointer<BSPathingSolution> &arspSolution)
        : T(arspRequest, arspSolution) {}
    virtual CombatNavmeshSearch *CreateNavmeshSearch();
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
    CombatPathBuilderStandard(const BSTSmartPointer<CombatPathingRequest> &arspRequest,
                              const BSTSmartPointer<BSPathingSolution> &arspSolution);
    const BSPathingLocation &QGoalLocation() { return GoalLocation; }
    virtual float GetGoalRadius() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = BSCRC32::CRC("CombatPathBuilderStandard");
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
    bool CheckGoalRadius(const NiPoint3 &arLocation) const;
    BSPathingLocation GoalLocation;
    NiPoint3 GoalRadiusLocation;
    float fGoalRadiusOverride;
    CombatRayCastPath RayCastPathArray[2];
};

class CombatPathBuilderOpen : public CombatPathBuilder {
public:
    enum STAGE {
        VALIDATE_START,
        BUILD_DETAILED_PATH,
        CONSTRUCT_DETAILED_PATH,
        STAGE_COUNT,
    };
    CombatPathBuilderOpen(const BSTSmartPointer<CombatPathingRequest> &arspRequest, const BSTSmartPointer<BSPathingSolution> &arspSolution);
    static unsigned int GetClassType() {
        static unsigned int uiclassType = BSCRC32::CRC("CombatPathBuilderOpen");
        return uiclassType;
    }
protected:
    virtual void BuildPathStep();
    void ValidateStart();
    void BuildDetailedPath();
    void ConstructDetailedPath();
    CombatRayCastPath RayCastPath;
    NiPoint3 Destination;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
    template <class T, class U> friend class AStarNode;

public:
    enum FLAGS {
        PROCESSED = 1,
        GOAL,
        PREFERRED = 4,
    };
    static CombatNavmeshSearchNode CreateNode(const BSFastNavmeshTriLocation &arSearchNode, float afDistance, unsigned short ausUserData,
                                              unsigned char aucGoalIndex, CombatFlagsT<char> aFlags) {
        return CombatNavmeshSearchNode(arSearchNode, afDistance, ausUserData, aucGoalIndex, aFlags);
    }
    bool QFlag(char aFlags) const { return Flags.Check(aFlags); }
    unsigned char QFlags() const { return Flags.QFlags(); }
    bool QFlags(char aFlags) const { return Flags.CheckAll(aFlags); }
    void SetFlag(char aFlags, bool abValue) { Flags.Set(aFlags, abValue); }
    float QDistance() const { return fDistance; }
    void SetDistance(float afDistance) { fDistance = afDistance; }
    unsigned short QUserData() const { return usUserData; }
    void SetUserData(unsigned short ausUserData) { usUserData = ausUserData; }
    unsigned char QGoalIndex() const { return ucGoalIndex; }
    void IncrementGoalIndex() {
        BSASSERT(276, ucGoalIndex < UCHAR_MAX, "Combat Path Goal Index is invalid");
        ++ucGoalIndex;
    }
protected:
    CombatNavmeshSearchNode() : fDistance(0.0f), usUserData(0), ucGoalIndex(0), Flags(0) {}
    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation &arSearchNode, float afDistance, unsigned short ausUserData,
                            unsigned char aucGoalIndex, CombatFlagsT<char> aFlags)
        : BSFastNavmeshTriLocation(arSearchNode), fDistance(afDistance), usUserData(ausUserData), ucGoalIndex(aucGoalIndex),
                                   Flags(aFlags) {}
    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex;
    CombatFlagsT<char> Flags;
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        NONE,
        FINISHED,
        FAILED,
    };
    typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> Node;
    typedef BSTArray<CombatNavmeshSearchNode> SearchNodeArray;
    typedef BSTArray<BSFastNavmeshEdgeHandle> SearchLinkArray;
    typedef BSScrapArray<CombatNavmeshSearchNode> SearchNodeScrapArray;
    typedef BSScrapArray<BSFastNavmeshEdgeHandle> SearchLinkScrapArray;
    typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> > SearchConnectionScrapArray;
    typedef BSTSmallArray<Node *, 3> NodeConnectionArray;
    virtual Node *AddStartNode(const BSFastNavmeshTriLocation &, float) = 0;
    virtual void AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation> &) = 0;
    virtual Node *AddNode(const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, Node *, float) = 0;
    virtual Node *AddGoalNode(Node &, const NiPoint3 &, unsigned short) = 0;
    virtual CombatNavmeshSearch::STATE Search() = 0;
    virtual CombatPathingGoalPolicy *GetGoalPolicy(unsigned int) = 0;
    virtual CombatPathingSearchPolicy *GetSearchPolicy(unsigned int) = 0;
    CombatNavmeshSearch(CombatPathBuilder *apBuilder, const BSTSmartPointer<CombatPathingRequest> &arspRequest);
    Node *GetOrAddNode(const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink, Node *apParentNode, float afCostMult);
    CombatNavmeshSearchNode CreateSearchNode(const BSPathingLocation &arLocation) {
        return CreateSearchNode(BSFastNavmeshTriLocation(arLocation.GetNavMesh(), arLocation.GetTriangle(), arLocation.GetLocation()),
                                0.0f, 0,
                                0, 0);
    }
    CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation &arSearchNode, float afDistance, unsigned short ausUserData,
                                             unsigned char aucGoalIndex, CombatFlagsT<char> aFlags);
    template <class T> T *GetGoalPolicy() { return static_cast<T *>(GetGoalPolicy(T::GetClassType())); }
    template <class T> T *GetSearchPolicy() { return static_cast<T *>(GetSearchPolicy(T::GetClassType())); }
    const BSTSmartPointer<CombatPathingRequest> &QRequest() const { return spRequest; }
    CombatPathBuilder &QBuilder() const { return *pBuilder; }
    const BSTArray<CombatNavmeshSearchNode> &QNodeArray() const { return NodeArray; }
    BSTArray<CombatNavmeshSearchNode> &QNodeArray() { return NodeArray; }
    const BSTArray<BSFastNavmeshEdgeHandle> &QLinkArray() const { return LinkArray; }
    BSTArray<BSFastNavmeshEdgeHandle> &QLinkArray() { return LinkArray; }
    const BSTArray<CombatNavmeshSearchNode> &QWaypointArray() const { return WaypointArray; }
    Node &QCurrentNode() const { return *QLastAStarNodeSearched(); }
    bool QHasAlternateGoal() const { return pAlternateGoalNode != 0; }
    CombatNavmeshSearch::STATE QState() const { return eState; }
    void SetState(CombatNavmeshSearch::STATE aeState) { eState = aeState; }
protected:
    Node *AddWaypoint(const Node *apNode);
    void SetupSearch();
    CombatPathBuilder *pBuilder;
    BSTSmartPointer<CombatPathingRequest> spRequest;
    BSTArray<CombatNavmeshSearchNode> NodeArray;
    BSTArray<BSFastNavmeshEdgeHandle> LinkArray;
    BSTArray<CombatNavmeshSearchNode> WaypointArray;
    const Node *pAlternateGoalNode;
    CombatNavmeshSearch::STATE eState;
};

// A search for the goal of policy T with the costs of policy U.
template <class T, class U>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public T, public U {
public:
    CombatNavmeshSearchT(CombatPathBuilder *apBuilder, const BSTSmartPointer<CombatPathingRequest> &arspRequest);
    virtual Node *AddStartNode(const BSFastNavmeshTriLocation &arStartNode, float afCost);
    virtual void AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation> &arStartNodeArray);
    virtual Node *AddNode(const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink, Node *apParentNode,
                          float afCostMult);
    virtual Node *AddGoalNode(Node &arNode, const NiPoint3 &arLocation, unsigned short ausUserData);
    virtual CombatNavmeshSearch::STATE Search();
    T &QGoalPolicy() { return *static_cast<T *>(this); }
    U &QSearchPolicy() { return *static_cast<U *>(this); }
    virtual CombatPathingGoalPolicy *GetGoalPolicy(unsigned int auiType);
    virtual CombatPathingSearchPolicy *GetSearchPolicy(unsigned int auiType);
    Node &QCurrentNode() const { return CombatNavmeshSearch::QCurrentNode(); }
protected:
    bool StartSearch();
    void FinishSearch();
    Node *CreateNode(const Node *apParentNode, const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink);
    virtual bool GetNodeConnections(const Node *apNode, BSTSmallArray<Node *, 3> &arNodes);
    virtual bool IsGoalNode(const Node *apNode);
};

namespace CombatPathBuilderUtilities {

template <class Functor>
bool ForEachNavmeshEdgeLocation(const BSFastNavmeshTriLocation &arStart, const BSFastNavmeshTriLocation &arEnd, int &ariLastEdge,
                                const Functor &arFunctor);

template <class Functor>
bool ForEachNavmeshEdgeLocation(const BSFastNavmeshTriLocation &arStart, const BSFastNavmeshTriLocation &arEnd, const Functor &arFunctor) {
    int ilastEdge = -1;
    return ForEachNavmeshEdgeLocation(arStart, arEnd, ilastEdge, arFunctor);
}

}  // namespace CombatPathBuilderUtilities

#include "game/ai/combat/combatpathbuilder.inl"
