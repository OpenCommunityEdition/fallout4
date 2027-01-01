// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorRangedBow.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "game/ai/combat/combatbehaviorrangedbow.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreenode.h"

template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorBowAttack>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorBowAttack>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorBowAttack>();
