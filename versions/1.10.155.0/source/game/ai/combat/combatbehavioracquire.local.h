#pragma once
#include "game/ai/combat/combatbehaviortree.h"

class CombatBehaviorTreeAcquireObject : public CombatBehaviorTree {
public:
    CombatBehaviorTreeAcquireObject();
    virtual void Initialize();
};
