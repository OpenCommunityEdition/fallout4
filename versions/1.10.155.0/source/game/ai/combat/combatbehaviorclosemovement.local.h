#pragma once
#include "game/ai/combat/combatbehaviortree.h"

class CombatBehaviorTreeCloseMovement : public CombatBehaviorTree {
public:
    CombatBehaviorTreeCloseMovement();
    virtual void Initialize();
};
