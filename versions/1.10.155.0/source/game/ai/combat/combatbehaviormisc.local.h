#pragma once
#include "game/ai/combat/combatarea.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatArea;
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
class CombatPathingGoalPolicyReturnToCombatArea;

class CombatBehaviorTreeCheckUnreachableTarget : public CombatBehaviorTree {
public:
    CombatBehaviorTreeCheckUnreachableTarget();
    virtual void Initialize();
};

class CombatBehaviorTreeReturnToCombatArea : public CombatBehaviorTree {
public:
    CombatBehaviorTreeReturnToCombatArea();
    virtual void Initialize();
};

class CombatPathingGoalPolicyReturnToCombatArea : public CombatPathingGoalPolicyLocation {
public:
    typedef CombatPathingGoalPolicyReturnToCombatArea RepathPolicy;
    CombatPathingGoalPolicyReturnToCombatArea(CombatArea *apCombatArea = 0) : spCombatArea(apCombatArea) {}
    bool IsGoal(const CombatNavmeshSearchNode & arNode);
    bool GetGoalLocation(NiPoint3 & arLocation);
    void Setup(CombatNavmeshSearch * apSearch);
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyReturnToCombatArea");
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    NiPointer<CombatArea> spCombatArea;  // 0x28
    NiPoint3 GoalLocation;  // 0x30
};

class CombatBehaviorTreeFindValidLocation : public CombatBehaviorTree {
public:
    CombatBehaviorTreeFindValidLocation();
    virtual void Initialize();
};

class CombatPathingGoalPolicyFindValidLocation : public CombatPathingGoalPolicy {
public:
    CombatPathingGoalPolicyFindValidLocation(unsigned char aucTraversalFlags = 0)
        : GoalLocation(NiPoint3::ZERO), ucTraversalFlags(aucTraversalFlags) {}
    bool IsGoal(const CombatNavmeshSearchNode & arNode);
    bool GetGoalLocation(NiPoint3 & arLocation) const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyFindValidLocation");
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    NiPoint3 GoalLocation;  // 0x8
    unsigned char ucTraversalFlags;  // 0x14
};
