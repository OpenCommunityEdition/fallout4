#pragma once
#include "game/ai/combat/combatbehaviortree.h"

class CombatBehaviorTreeGun : public CombatBehaviorTree {
public:
    CombatBehaviorTreeGun();
    virtual void Initialize();
};
