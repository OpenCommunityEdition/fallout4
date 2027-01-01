#pragma once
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
    float GetGoalHeuristic(const CombatNavmeshSearchNode &) const;
    float GetHeuristic(const CombatNavmeshSearchNode &) const;
    bool GetGoalLocation(NiPoint3 &) const;
    void Update(CombatPathingRequest *);
    void Setup(CombatNavmeshSearch * apSearch);
    void StartSearch(CombatNavmeshSearch *);
    void FinishSearch(CombatNavmeshSearch *);
    void FinishPath(CombatPathBuilder *);
    CombatNavmeshSearch & QSearch() const;
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> & QCurrentNode() const;
    CombatPathBuilder & QBuilder() const;
    CombatPathingRequest * QRequest() const;
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);
protected:
    static unsigned int GenerateClassType(const char * apString);
    CombatNavmeshSearch * pSearch;  // 0x0
};

class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy {
public:
    CombatPathingGoalPolicyLocation();
    bool IsGoal(const CombatNavmeshSearchNode & arNode) const;
    float GetHeuristic(const CombatNavmeshSearchNode & arNode) const;
    bool GetGoalLocation(NiPoint3 & arLocation) const;
    const BSFastNavmeshTriLocation & QGoal() const;
    void SetGoal(const BSFastNavmeshTriLocation & arGoal);
    void SetupGoal(CombatPathingRequest * apRequest);
    static unsigned int GetClassType();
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
    bool GetNodeConnections(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> *, BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> > &) const;
    CombatNavmeshSearch & QSearch() const;
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> & QCurrentNode() const;
    CombatPathBuilder & QBuilder() const;
    CombatPathingRequest * QRequest() const;
    void Update(CombatPathingRequest *);
    void Setup(CombatNavmeshSearch * apSearch);
    void StartSearch(CombatNavmeshSearch *);
    void FinishSearch(CombatNavmeshSearch *);
    void FinishPath(CombatPathBuilder *);
protected:
    static unsigned int GenerateClassType(const char * apString);
    CombatNavmeshSearch * pSearch;  // 0x0
};

class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
    CombatPathingSearchPolicyStandard();
    bool CanCrossEdge(const BSFastNavmeshEdgeHandle & arStartEdge, const BSFastNavmeshEdgeHandle & arEndEdge) const;
    float CalculateCost(const CombatNavmeshSearchNode &, const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float) const;
    bool QLargeActor() const;
    void SetBackwardSearch(bool abBackwardSearch);
    void Setup(Actor * apSearch);
    void Setup(CombatPathingRequest * apSearch);
    void Setup(CombatNavmeshSearch * apSearch);
    static unsigned int GetClassType();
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
