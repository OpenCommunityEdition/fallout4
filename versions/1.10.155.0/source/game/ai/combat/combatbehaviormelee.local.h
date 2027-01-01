#pragma once
#include "game/ai/combat/combatbehaviortree.h"

class CombatBehaviorTreeMelee : public CombatBehaviorTree {
public:
    CombatBehaviorTreeMelee();
    virtual void Initialize();
};
