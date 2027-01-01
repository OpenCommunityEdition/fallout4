// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorLowCombat.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "game/ai/actor.h"
#include "game/ai/combat/combatbehaviorexpression.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatstate.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template CombatBehaviorBinaryExpression<CombatBehaviorFunc2<float (*)(TESObjectREFR const *, TESObjectREFR const *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, float, OpLessThan>::operator unsigned int() const;
template CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorFunc2<float (*)(TESObjectREFR const *, TESObjectREFR const *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, float, OpLessThan>>::operator unsigned int() const;
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatGroup, bool (CombatGroup::*)() const>>::operator unsigned int() const;
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>>::operator unsigned int() const;
template CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc1<CombatController, bool (CombatController::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorAttacker>, OpNot>>::operator unsigned int() const;
template CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>>::operator unsigned int() const;
template CombatBehaviorMemberFunc1<CombatController, bool (CombatController::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorAttacker>::operator unsigned int() const;
template CombatBehaviorMemberFunc<CombatGroup, bool (CombatGroup::*)() const>::operator unsigned int() const;
template CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>::operator unsigned int() const;
template CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc1<CombatController, bool (CombatController::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorAttacker>, OpNot>::operator unsigned int() const;
template CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>::operator unsigned int() const;
template CombatBehaviorFunc2<float (*)(TESObjectREFR const *, TESObjectREFR const *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>::operator float() const;
