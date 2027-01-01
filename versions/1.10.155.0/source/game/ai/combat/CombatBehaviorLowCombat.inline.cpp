// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorLowCombat.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "game/ai/combat/combatbehaviorexpression.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreenode.h"
#include "game/ai/combat/combatstate.h"

template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>>::operator unsigned int() const;
template CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>>::operator unsigned int() const;
template CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>::operator unsigned int() const;
template CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>::operator unsigned int() const;
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>>>(char const *, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>> const &, CombatBehaviorTreeNode *);
