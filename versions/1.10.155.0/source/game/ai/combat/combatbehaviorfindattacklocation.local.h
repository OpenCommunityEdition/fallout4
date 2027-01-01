#pragma once
#include "game/ai/combat/combatbehaviortree.h"

class CombatBehaviorTreeFindAttackLocation : public CombatBehaviorTree {
public:
    CombatBehaviorTreeFindAttackLocation();
    virtual void Initialize();
};
