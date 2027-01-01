#pragma once
#include "game/ai/combat/combatbehaviortree.h"

class CombatBehaviorTreeRangedMovement : public CombatBehaviorTree {
public:
    CombatBehaviorTreeRangedMovement();
    virtual void Initialize();
};
