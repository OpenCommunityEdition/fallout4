#pragma once
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "bspathfinding/bspathingdoor.h"
#include "bspathfinding/bspathinglosgridmap.h"
#include "bspathfinding/bspathinglosmap.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatcoverutilities.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/pathfinding/pathing/pathinglockdata.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSPathingDoor;
class BSPathingLOSGridMap;
class BSPathingLOSMap;
class BSTArrayHeapAllocator;
class CombatCoverSearch;
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
class CombatPathingGoalPolicySearch;
template <class T, class U> class BSPointerHandle;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

class CombatBehaviorTreeSearch : public CombatBehaviorTree {
public:
    CombatBehaviorTreeSearch();
    virtual void Initialize();
};

class CombatPathingGoalPolicySearch : public CombatPathingGoalPolicy {
public:
    CombatPathingGoalPolicySearch(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > & arhActor, const BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount> & arspLOSGridMap, const NiPoint3 & arSearchLocation);
    CombatPathingGoalPolicySearch() {}
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode & arNode);
    float GetHeuristic(const CombatNavmeshSearchNode & arNode);
    void Setup(CombatNavmeshSearch * apSearch);
    bool GetGoalLocation(NiPoint3 & arLocation);
    void AddIgnoreLocation(const NiPoint3 & arLocation);
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    void operator=(const CombatPathingGoalPolicySearch & arPolicy);
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicySearch");
        return uiclassType;
    }
protected:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;  // 0x8
    BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount> spLOSGridMap;  // 0x10
    BSTArray<NiPoint3, BSTArrayHeapAllocator> IgnoreLocationArray;  // 0x18
    NiPoint3 SearchLocation;  // 0x30
    NiPoint3 GoalLocation;  // 0x3c
    BSTSmartPointer<BSPathingLOSMap, BSTSmartPointerIntrusiveRefCount> spLOSMap;  // 0x48
};

class CombatSearchLockData : public PathingLockData {
public:
    CombatSearchLockData(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);
    CombatSearchLockData();
    virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> & arspDoor, float & arfCost) const;
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
};

class CombatPathingGoalPolicySearchWander : public CombatPathingGoalPolicy {
public:
    CombatPathingGoalPolicySearchWander(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > & arhActor, const BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount> & arspLOSGridMap);
    CombatPathingGoalPolicySearchWander() {}
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode & arNode);
    float GetHeuristic(const CombatNavmeshSearchNode & arNode);
    void Setup(CombatNavmeshSearch * apSearch);
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicySearchWander");
        return uiclassType;
    }
protected:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;  // 0x8
    BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount> spLOSGridMap;  // 0x10
    NiPoint3 WanderLocation;  // 0x18
    BSTSmartPointer<BSPathingLOSMap, BSTSmartPointerIntrusiveRefCount> spLOSMap;  // 0x28
};

class CombatPathingGoalPolicyInvestigateLocation : public CombatPathingGoalPolicyFindCover {
public:
    CombatPathingGoalPolicyInvestigateLocation(CombatCoverSearch * apCoverSearch, float afLOSDistance);
    CombatPathingGoalPolicyInvestigateLocation() {}
    void SetData(CombatCoverSearch * apCoverSearch, float afLOSDistance);
    void Setup(CombatNavmeshSearch * apSearch);
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode & arNode) const;
    float GetGoalHeuristic(const CombatNavmeshSearchNode & arNode) const;
    float GetHeuristic(const CombatNavmeshSearchNode & arNode) const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyInvestigateLocation");
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    static const unsigned short usLOSNodeTagC;
protected:
    CombatPathingGoalPolicyLocation GoalLocation;  // 0x10
    float fLOSDistance;  // 0x38
};
