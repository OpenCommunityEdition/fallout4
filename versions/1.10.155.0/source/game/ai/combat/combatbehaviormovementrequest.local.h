#pragma once
#include "game/ai/combat/combatbehaviortree.h"

class CombatBehaviorTreeMovementRequest : public CombatBehaviorTree {
public:
    CombatBehaviorTreeMovementRequest();
    virtual void Initialize();
};
