#pragma once
#include "game/ai/combat/combatbehaviortree.h"

class CombatBehaviorTreeAction : public CombatBehaviorTree {
public:
    CombatBehaviorTreeAction();
    virtual void Initialize();
};

class CombatBehaviorTreeActionEquipmentSelector : public CombatBehaviorTree {
public:
    CombatBehaviorTreeActionEquipmentSelector();
    virtual void Initialize();
};
