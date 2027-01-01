// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorLowCombat.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "game/ai/combat/combatbehaviorlowcombat.h"
#include "game/ai/combat/combatbehaviorstack.h"

template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorAttackLow>();
