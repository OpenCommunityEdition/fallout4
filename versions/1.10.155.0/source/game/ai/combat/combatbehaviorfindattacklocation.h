#pragma once
#include "bscore/bsthashmap.h"
#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class Actor;
class BGSLoadFormBuffer;
class BGSLoadGameBuffer;
class BGSSaveFormBuffer;
class BGSSaveGameBuffer;
class CombatAimController;
class CombatBehaviorContextFindAttackLocation;
class CombatDebugText;
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
class CombatPath;
class CombatPathingGoalPolicyFindAttackLocation;
template <class T, class U> struct BSTDefaultScatterTable;

class CombatBehaviorContextFindAttackLocation : public CombatBehaviorContext<CombatBehaviorContextFindAttackLocation> {
public:
    void Enter();
    static bool CheckTargetVisible();
};

class CombatBehaviorFindLateralAttackLocation : public CombatBehaviorAction {
public:
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x0
    NiPointer<CombatAimController> spAimController;  // 0x8
    AITimer CheckLOSTimer;  // 0x10
};

class CombatPathingGoalPolicyFindAttackLocation : public CombatPathingGoalPolicyLocation {
public:
    enum GOAL_INDEX {
        CHECK_RANGE,
        CHECK_AIM,
    };
    CombatPathingGoalPolicyFindAttackLocation(CombatAimController * apAimController, const CombatRange & arOptimalRange, const CombatRange & arMaximumRange) :
        spAimController(apAimController),
        OptimalRange(arOptimalRange),
        MaximumRange(arMaximumRange),
        LOSLocationOffset(NiPoint3::ZERO),
        GoalLocation(NiPoint3::ZERO) {
    }
    CombatPathingGoalPolicyFindAttackLocation() 
        : OptimalRange(0.0f, 0.0f), MaximumRange(0.0f, 0.0f), LOSLocationOffset(NiPoint3::ZERO), GoalLocation(NiPoint3::ZERO) {}
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode & arNode);
    float GetGoalHeuristic(const CombatNavmeshSearchNode &) const;
    float GetHeuristic(const CombatNavmeshSearchNode & arNode) const;
    bool GetGoalLocation(NiPoint3 & arGoalLocation) {
        arGoalLocation.x = GoalLocation.x;
        arGoalLocation.y = GoalLocation.y;
        arGoalLocation.z = GoalLocation.z;
        return true;
    }
    void Setup(CombatNavmeshSearch * apSearch);
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    void operator=(const CombatPathingGoalPolicyFindAttackLocation & arPolicy);
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyFindAttackLocation");
        return uiclassType;
    }
protected:
    unsigned int CalculateKey(const NiPoint3 & arLocation);
    NiPointer<CombatAimController> spAimController;  // 0x28
    CombatRange OptimalRange;  // 0x30
    CombatRange MaximumRange;  // 0x38
    NiPointer<Actor> spAttacker;  // 0x40
    NiPointer<Actor> spTarget;  // 0x48
    NiPoint3 LOSLocationOffset;  // 0x50
    NiPoint3 GoalLocation;  // 0x5c
    BSTHashMap<unsigned int, CombatNavmeshSearchNode, BSTDefaultScatterTable> NodeMap;  // 0x68
};

class CombatBehaviorFindAttackLocation : public CombatBehaviorAction {
public:
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x0
    NiPointer<CombatAimController> spAimController;  // 0x8
    AITimer CheckLOSTimer;  // 0x10
};

class CombatBehaviorFindAllyAttackLocation : public CombatBehaviorAction {
public:
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x0
    AITimer CheckLOSTimer;  // 0x8
};

class CombatBehaviorFindHoldPositionAttackLocation : public CombatBehaviorAction {
public:
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x0
    AITimer CheckLOSTimer;  // 0x8
};
