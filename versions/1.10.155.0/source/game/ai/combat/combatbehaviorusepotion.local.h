#pragma once
#include "game/ai/combat/combatbehaviortree.h"

class CombatBehaviorTreeUsePotion : public CombatBehaviorTree {
public:
    CombatBehaviorTreeUsePotion();
    virtual void Initialize();
};
