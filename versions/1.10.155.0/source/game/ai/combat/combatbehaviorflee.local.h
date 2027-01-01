#pragma once
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatpathutilities.h"

class CombatNavmeshSearchNode;
class NiPoint3;

class CombatBehaviorTreeFlee : public CombatBehaviorTree {
public:
    CombatBehaviorTreeFlee();
    virtual void Initialize();
};

class CombatPathingGoalPolicyFlee : public CombatPathingGoalPolicyRetreat {
public:
    CombatPathingGoalPolicyFlee(const NiPoint3 & arLocation, float afMinDistance);
    CombatPathingGoalPolicyFlee() {}
    bool IsGoal(const CombatNavmeshSearchNode & arNode);
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyFlee");
        return uiclassType;
    }
};

class CombatBehaviorTreeHide : public CombatBehaviorTree {
public:
    CombatBehaviorTreeHide();
    virtual void Initialize();
};
