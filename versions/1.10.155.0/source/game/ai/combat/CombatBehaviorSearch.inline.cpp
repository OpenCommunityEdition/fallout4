// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorSearch.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatGroup;
class __declspec(dllexport) TESObjectDOOR;

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/actorstate.h"
#include "game/ai/combat/combatbehaviorexpression.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreenode.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatutilities.h"
#include "shared/tesforms/objects/tesobjectdoor.h"
#include "shared/tesforms/world/bgsworldlocation.h"

template CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>>::operator bool() const;
template CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc1<CombatGroup, bool (CombatGroup::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>>::operator bool() const;
template CombatBehaviorMemberFunc1<CombatGroup, bool (CombatGroup::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorTarget>::operator bool() const;
template CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>::operator bool() const;
template CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc1<CombatGroup, bool (CombatGroup::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>::operator bool() const;
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorIdle, CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>>>(CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>> const &);
template float CombatUtilities::CalculateDistance<CombatHandlePtr<Actor>, BGSWorldLocation>(CombatHandlePtr<Actor> const &, BGSWorldLocation const &);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>>>(CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>> const &, bool);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc1<CombatGroup, bool (CombatGroup::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>>>(CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc1<CombatGroup, bool (CombatGroup::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>> const &, bool);
template CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatGroup, bool (CombatGroup::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorTarget>> CombatBehaviorTree::CreateExpression<CombatGroup, bool (CombatGroup::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorTarget>(bool (CombatGroup::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorTarget const &);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorIdle, CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>>>(CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatGroup, bool (CombatGroup::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorTarget>>::CombatBehaviorExpression(CombatBehaviorMemberFunc1<CombatGroup, bool (CombatGroup::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorTarget> const &);
template CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc1<CombatGroup, bool (CombatGroup::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>>::CombatBehaviorExpression(CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc1<CombatGroup, bool (CombatGroup::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorTarget>, OpNot> const &);
template CombatBehaviorMemberFunc1<CombatGroup, bool (CombatGroup::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorTarget>::CombatBehaviorMemberFunc1(bool (CombatGroup::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorTarget const &);
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>>>::CombatBehaviorTreeConditionalNode(CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>> const &, bool);
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc1<CombatGroup, bool (CombatGroup::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>>>::CombatBehaviorTreeConditionalNode(CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc1<CombatGroup, bool (CombatGroup::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>> const &, bool);
template CombatBehaviorTreeNodeObject1<CombatBehaviorIdle, CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>>>::CombatBehaviorTreeNodeObject1(CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>> const &);
template CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc1<CombatGroup, bool (CombatGroup::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>::CombatBehaviorUnaryExpression(CombatBehaviorMemberFunc1<CombatGroup, bool (CombatGroup::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorTarget> const &);
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>>>::~CombatBehaviorTreeConditionalNode();
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc1<CombatGroup, bool (CombatGroup::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>>>::~CombatBehaviorTreeConditionalNode();
template CombatBehaviorTreeNodeObject1<CombatBehaviorIdle, CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>>>::~CombatBehaviorTreeNodeObject1();
template void CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc1<CombatGroup, bool (CombatGroup::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>>>::Enter(CombatBehaviorThread *) const;
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc1<CombatGroup, bool (CombatGroup::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc1<CombatGroup, bool (CombatGroup::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>>>::GetType() const;
template bool CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>>>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc1<CombatGroup, bool (CombatGroup::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>>>::Validate(CombatBehaviorTreeNode const *) const;
