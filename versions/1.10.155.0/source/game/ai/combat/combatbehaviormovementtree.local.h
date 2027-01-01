#pragma once
#include "game/ai/combat/combatbehaviortree.h"

class CombatBehaviorTreeMovement : public CombatBehaviorTree {
public:
    CombatBehaviorTreeMovement();
    virtual void Initialize();
};
