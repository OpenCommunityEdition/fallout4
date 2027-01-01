// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorChargingMovement.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehaviorexpression.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreenode.h"

template CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>>::operator float() const;
template CombatBehaviorFunc<float (*)()>::operator float() const;
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNode<int>(char const *, int const &, CombatBehaviorTreeNode *);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorFallbackSelector<NextChildSelector>>();
