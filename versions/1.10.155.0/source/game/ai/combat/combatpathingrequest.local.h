#pragma once
#include "game/ai/combat/combatpathingpolicy.h"

class CombatNavmeshSearch;
class CombatPathingGoalPolicyStandard;

class CombatPathingGoalPolicyMultiGoal : public CombatPathingGoalPolicyLocation {
public:
    typedef CombatPathingGoalPolicyStandard RebuildPolicy;
    void Setup(CombatNavmeshSearch * apSearch);
};
