#pragma once
#include <float.h>
#include "bspathfinding/bsfastnavmeshlocation.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
class CombatPathBuilder;
class CombatPathingRequest;
class NiPoint3;
struct BSFastNavmeshEdgeHandle;
template <class T, class U> class AStarNode;
template <class T, class U> struct BSTTuple;
template <class T> class BSScrapArray;

class CombatPathingGoalPolicy {
public:
    enum RESULT {
        NONE,
        GOAL,
        ALTERNATE_GOAL,
        POTENTIAL_GOAL,
        SPLIT,
        WAYPOINT,
        RESULT_COUNT,
    };
    CombatPathingGoalPolicy();
    bool IsGoal(const CombatNavmeshSearchNode &) const;
    float GetGoalHeuristic(const CombatNavmeshSearchNode &) const { return FLT_MAX; }
    float GetHeuristic(const CombatNavmeshSearchNode &) const { return 0.0f; }
    bool GetGoalLocation(NiPoint3 &) const { return false; }
    void Update(CombatPathingRequest *) {}
    void Setup(CombatNavmeshSearch * apSearch) { pSearch = apSearch; }
    void StartSearch(CombatNavmeshSearch *) {}
    void FinishSearch(CombatNavmeshSearch *) {}
    void FinishPath(CombatPathBuilder *) {}
    CombatNavmeshSearch & QSearch() const { return *pSearch; }
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> & QCurrentNode() const;
    CombatPathBuilder & QBuilder() const;
    CombatPathingRequest * QRequest() const;
    void SaveGame(BGSSaveGameBuffer *) const {}
    void LoadGame(BGSLoadGameBuffer *) {}
protected:
    static unsigned int GenerateClassType(const char * apString);
    CombatNavmeshSearch * pSearch;  // 0x0
};

class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy {
public:
    CombatPathingGoalPolicyLocation();
    bool IsGoal(const CombatNavmeshSearchNode & arNode) const;
    float GetHeuristic(const CombatNavmeshSearchNode & arNode) const;
    bool GetGoalLocation(NiPoint3 & arLocation) const {
        arLocation.x = Goal.Location.x;
        arLocation.y = Goal.Location.y;
        arLocation.z = Goal.Location.z;
        return true;
    }
    const BSFastNavmeshTriLocation & QGoal() const { return Goal; }
    void SetGoal(const BSFastNavmeshTriLocation & arGoal) {
        Goal.pNavMesh = arGoal.pNavMesh;
        Goal.usTriangle = arGoal.usTriangle;
        Goal.Location.x = arGoal.Location.x;
        Goal.Location.y = arGoal.Location.y;
        Goal.Location.z = arGoal.Location.z;
    }
    void SetupGoal(CombatPathingRequest * apRequest);
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyLocation");
        return uiclassType;
    }
protected:
    BSFastNavmeshTriLocation Goal;  // 0x8
};

class CombatPathingGoalPolicyStandard : public CombatPathingGoalPolicyLocation {
public:
    void Setup(CombatNavmeshSearch * apSearch);
};

class CombatPathingSearchPolicy {
public:
    CombatPathingSearchPolicy();
    bool CanCrossEdge(const BSFastNavmeshEdgeHandle &, const BSFastNavmeshEdgeHandle &) const;
    float CalculateCost(const CombatNavmeshSearchNode &, const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float) const;
    unsigned int GetNodeKey(const CombatNavmeshSearchNode & arNode) const;
    bool GetNodeConnections(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> *, BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> > &) const {
        return false;
    }
    CombatNavmeshSearch & QSearch() const { return *pSearch; }
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> & QCurrentNode() const;
    CombatPathBuilder & QBuilder() const;
    CombatPathingRequest * QRequest() const;
    void Update(CombatPathingRequest *) {}
    void Setup(CombatNavmeshSearch * apSearch) { pSearch = apSearch; }
    void StartSearch(CombatNavmeshSearch *) {}
    void FinishSearch(CombatNavmeshSearch *) {}
    void FinishPath(CombatPathBuilder *) {}
protected:
    static unsigned int GenerateClassType(const char * apString);
    CombatNavmeshSearch * pSearch;  // 0x0
};

class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
    CombatPathingSearchPolicyStandard();
    bool CanCrossEdge(const BSFastNavmeshEdgeHandle & arStartEdge, const BSFastNavmeshEdgeHandle & arEndEdge) const;
    float CalculateCost(const CombatNavmeshSearchNode &, const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float) const;
    bool QLargeActor() const { return bLargeActor; }
    void SetBackwardSearch(bool abBackwardSearch) { bBackwardSearch = abBackwardSearch; }
    void Setup(Actor * apSearch);
    void Setup(CombatPathingRequest * apSearch);
    void Setup(CombatNavmeshSearch * apSearch);
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathingSearchPolicyStandard");
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    CombatPathingRequest * pRequest;  // 0x8
    bool bBackwardSearch;  // 0x10
    bool bLargeActor;  // 0x11
    bool bCanWalk;  // 0x12
    bool bCanSwim;  // 0x13
    bool bCanFloat;  // 0x14
};
