#pragma once
#include "bscore/bscrc32.h"
#include "bscore/bsscraparray.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "gamebryo/corelibs/nimain/nimath.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
class CombatPathBuilder;
class CombatPathingRequest;
struct BSFastNavmeshEdgeHandle;
template <class T, class U> class AStarNode;
template <class T, class U> struct BSTTuple;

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
    CombatPathingGoalPolicy() : pSearch(0) {}
    bool IsGoal(const CombatNavmeshSearchNode &) const;
    float GetGoalHeuristic(const CombatNavmeshSearchNode &) const { return NI_INFINITY; }
    float GetHeuristic(const CombatNavmeshSearchNode &) const { return 0.0f; }
    bool GetGoalLocation(NiPoint3 &) const { return false; }
    void Update(CombatPathingRequest *) {}
    void Setup(CombatNavmeshSearch *apSearch) { pSearch = apSearch; }
    void StartSearch(CombatNavmeshSearch *) {}
    void FinishSearch(CombatNavmeshSearch *) {}
    void FinishPath(CombatPathBuilder *) {}
    CombatNavmeshSearch &QSearch() const { return *pSearch; }
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> &QCurrentNode() const;
    CombatPathBuilder &QBuilder() const;
    CombatPathingRequest *QRequest() const;
    void SaveGame(BGSSaveGameBuffer *) const {}
    void LoadGame(BGSLoadGameBuffer *) {}
protected:
    static unsigned int GenerateClassType(const char *apString) {
        unsigned int uicrc = 0;
        BSCRC32::GenerateCRC(uicrc, apString);
        return uicrc;
    }
    CombatNavmeshSearch *pSearch;
};

class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy {
public:
    CombatPathingGoalPolicyLocation() {}
    bool IsGoal(const CombatNavmeshSearchNode &arNode) const;
    float GetHeuristic(const CombatNavmeshSearchNode &arNode) const;
    bool GetGoalLocation(NiPoint3 &arLocation) const {
        arLocation = Goal.Location;
        return true;
    }
    const BSFastNavmeshTriLocation &QGoal() const { return Goal; }
    void SetGoal(const BSFastNavmeshTriLocation &arGoal) { Goal = arGoal; }
    void SetupGoal(CombatPathingRequest *apRequest);
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyLocation");
        return uiclassType;
    }
protected:
    BSFastNavmeshTriLocation Goal;
};

class CombatPathingGoalPolicyStandard : public CombatPathingGoalPolicyLocation {
public:
    void Setup(CombatNavmeshSearch *apSearch);
};

class CombatPathingSearchPolicy {
public:
    CombatPathingSearchPolicy() : pSearch(0) {}
    bool CanCrossEdge(const BSFastNavmeshEdgeHandle &, const BSFastNavmeshEdgeHandle &) const;
    float CalculateCost(const CombatNavmeshSearchNode &, const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float) const;
    unsigned int GetNodeKey(const CombatNavmeshSearchNode &arNode) const;
    bool GetNodeConnections(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> *,
                            BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> > &) const {
        return false;
    }
    CombatNavmeshSearch &QSearch() const { return *pSearch; }
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> &QCurrentNode() const;
    CombatPathBuilder &QBuilder() const;
    CombatPathingRequest *QRequest() const;
    void Update(CombatPathingRequest *) {}
    void Setup(CombatNavmeshSearch *apSearch) { pSearch = apSearch; }
    void StartSearch(CombatNavmeshSearch *) {}
    void FinishSearch(CombatNavmeshSearch *) {}
    void FinishPath(CombatPathBuilder *) {}
protected:
    static unsigned int GenerateClassType(const char *apString) {
        unsigned int uicrc = 0;
        BSCRC32::GenerateCRC(uicrc, apString);
        return uicrc;
    }
    CombatNavmeshSearch *pSearch;
};

class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
    CombatPathingSearchPolicyStandard()
        : pRequest(0), bBackwardSearch(false), bLargeActor(false), bCanWalk(true), bCanSwim(false), bCanFloat(false) {}
    bool CanCrossEdge(const BSFastNavmeshEdgeHandle &arStartEdge, const BSFastNavmeshEdgeHandle &arEndEdge) const;
    float CalculateCost(const CombatNavmeshSearchNode &, const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float) const;
    bool QLargeActor() const { return bLargeActor; }
    void SetBackwardSearch(bool abBackwardSearch) { bBackwardSearch = abBackwardSearch; }
    void Setup(Actor *apSearch);
    void Setup(CombatPathingRequest *apSearch);
    void Setup(CombatNavmeshSearch *apSearch);
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathingSearchPolicyStandard");
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
protected:
    CombatPathingRequest *pRequest;
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

#include "game/ai/combat/combatpathbuilder.h"
#include "game/ai/combat/combatpathingpolicy.inl"
