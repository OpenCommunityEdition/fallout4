#pragma once
#include "game/ai/combat/combatbehaviortree.h"

class CombatBehaviorTreeThrow : public CombatBehaviorTree {
public:
    CombatBehaviorTreeThrow();
    virtual void Initialize();
};
