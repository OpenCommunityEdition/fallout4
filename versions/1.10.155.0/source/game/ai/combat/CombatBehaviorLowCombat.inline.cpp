// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorLowCombat.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatbehaviorexpression.h"
#include "game/ai/combat/combatbehaviorlowcombat.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreenode.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatpathingrequest.h"
#include "game/ai/combat/combatstate.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template struct EmitConversion<CombatBehaviorBinaryExpression<CombatBehaviorFunc2<float (*)(TESObjectREFR const *, TESObjectREFR const *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, float, OpLessThan>, unsigned int>;
template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorFunc2<float (*)(TESObjectREFR const *, TESObjectREFR const *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, float, OpLessThan>>, unsigned int>;
template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatGroup, bool (CombatGroup::*)() const>>, unsigned int>;
template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>>, unsigned int>;
template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc1<CombatController, bool (CombatController::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorAttacker>, OpNot>>, unsigned int>;
template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>>, unsigned int>;
template struct EmitConversion<CombatBehaviorMemberFunc1<CombatController, bool (CombatController::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorAttacker>, unsigned int>;
template struct EmitConversion<CombatBehaviorMemberFunc<CombatGroup, bool (CombatGroup::*)() const>, unsigned int>;
template struct EmitConversion<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, unsigned int>;
template struct EmitConversion<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc1<CombatController, bool (CombatController::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorAttacker>, OpNot>, unsigned int>;
template struct EmitConversion<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>, unsigned int>;
template struct EmitConversion<CombatBehaviorFunc2<float (*)(TESObjectREFR const *, TESObjectREFR const *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, float>;
template CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorFunc2<float (*)(TESObjectREFR const *, TESObjectREFR const *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, float, OpLessThan>>, OpAnd>> CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>>::operator&&<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorFunc2<float (*)(TESObjectREFR const *, TESObjectREFR const *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, float, OpLessThan>>>(CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorFunc2<float (*)(TESObjectREFR const *, TESObjectREFR const *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, float, OpLessThan>> const &);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorFunc2<float (*)(TESObjectREFR const *, TESObjectREFR const *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, float, OpLessThan>>, OpAnd>>>(char const *, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorFunc2<float (*)(TESObjectREFR const *, TESObjectREFR const *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, float, OpLessThan>>, OpAnd>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatGroup, bool (CombatGroup::*)() const>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatGroup, bool (CombatGroup::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc1<CombatController, bool (CombatController::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorAttacker>, OpNot>>>(char const *, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc1<CombatController, bool (CombatController::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorAttacker>, OpNot>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>>>(char const *, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorFunc2<float (*)(TESObjectREFR const *, TESObjectREFR const *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, float, OpLessThan>>, OpAnd>>>(char const *, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorFunc2<float (*)(TESObjectREFR const *, TESObjectREFR const *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, float, OpLessThan>>, OpAnd>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatGroup, bool (CombatGroup::*)() const>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatGroup, bool (CombatGroup::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc1<CombatController, bool (CombatController::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorAttacker>, OpNot>>>(char const *, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc1<CombatController, bool (CombatController::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorAttacker>, OpNot>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>>>(char const *, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorAttackLow>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorPursueTarget>();
template bool OpLessThan::Apply<unsigned int, CombatBehaviorFunc2<float (*)(TESObjectREFR const *, TESObjectREFR const *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, float>(CombatBehaviorFunc2<float (*)(TESObjectREFR const *, TESObjectREFR const *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget> const &, float const &);
template bool OpAnd::Apply<unsigned int, CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorFunc2<float (*)(TESObjectREFR const *, TESObjectREFR const *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, float, OpLessThan>>>(CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot> const &, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorFunc2<float (*)(TESObjectREFR const *, TESObjectREFR const *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, float, OpLessThan>> const &);
template CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(TESObjectREFR const *, TESObjectREFR const *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>> CombatBehaviorTree::CreateExpression<float (*)(TESObjectREFR const *, TESObjectREFR const *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>(float (*)(TESObjectREFR const *, TESObjectREFR const *), CombatBehaviorTree::CombatBehaviorAttacker const &, CombatBehaviorTree::CombatBehaviorTarget const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatController, bool (CombatController::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorAttacker>> CombatBehaviorTree::CreateExpression<CombatController, bool (CombatController::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorAttacker>(bool (CombatController::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorAttacker const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatGroup, bool (CombatGroup::*)() const>> CombatBehaviorTree::CreateExpression<CombatGroup, bool (CombatGroup::*)() const>(bool (CombatGroup::*)() const);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>> CombatBehaviorTree::CreateExpression<CombatState, bool (CombatState::*)() const>(bool (CombatState::*)() const);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorAttackLow>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorPursueTarget>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorAttackLow>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorPursueTarget>();
template struct Emit<CombatController * (*)(), &CombatBehaviorController::GetClass<class CombatController>>;
template struct Emit<CombatGroup * (*)(), &CombatBehaviorController::GetClass<class CombatGroup>>;
template CombatBehaviorAttackLow * CombatBehaviorStack::GetObjectA<CombatBehaviorAttackLow>(unsigned int) const;
template CombatBehaviorPursueTarget * CombatBehaviorStack::GetObjectA<CombatBehaviorPursueTarget>(unsigned int) const;
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorAttackLow>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorAttackLow>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorPursueTarget>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorPursueTarget>();
template CombatBehaviorBinaryExpression<CombatBehaviorFunc2<float (*)(TESObjectREFR const *, TESObjectREFR const *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, float, OpLessThan>::CombatBehaviorBinaryExpression(CombatBehaviorFunc2<float (*)(TESObjectREFR const *, TESObjectREFR const *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget> const &, float const &);
template CombatBehaviorBinaryExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorFunc2<float (*)(TESObjectREFR const *, TESObjectREFR const *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, float, OpLessThan>>, OpAnd>::CombatBehaviorBinaryExpression(CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot> const &, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorFunc2<float (*)(TESObjectREFR const *, TESObjectREFR const *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, float, OpLessThan>> const &);
template CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorFunc2<float (*)(TESObjectREFR const *, TESObjectREFR const *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, float, OpLessThan>>::CombatBehaviorExpression(CombatBehaviorBinaryExpression<CombatBehaviorFunc2<float (*)(TESObjectREFR const *, TESObjectREFR const *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, float, OpLessThan> const &);
template CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorFunc2<float (*)(TESObjectREFR const *, TESObjectREFR const *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, float, OpLessThan>>, OpAnd>>::CombatBehaviorExpression(CombatBehaviorBinaryExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorFunc2<float (*)(TESObjectREFR const *, TESObjectREFR const *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, float, OpLessThan>>, OpAnd> const &);
template CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(TESObjectREFR const *, TESObjectREFR const *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>>::CombatBehaviorExpression(CombatBehaviorFunc2<float (*)(TESObjectREFR const *, TESObjectREFR const *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatController, bool (CombatController::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorAttacker>>::CombatBehaviorExpression(CombatBehaviorMemberFunc1<CombatController, bool (CombatController::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorAttacker> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatGroup, bool (CombatGroup::*)() const>>::CombatBehaviorExpression(CombatBehaviorMemberFunc<CombatGroup, bool (CombatGroup::*)() const> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>>::CombatBehaviorExpression(CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const> const &);
template CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc1<CombatController, bool (CombatController::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorAttacker>, OpNot>>::CombatBehaviorExpression(CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc1<CombatController, bool (CombatController::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorAttacker>, OpNot> const &);
template CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>>::CombatBehaviorExpression(CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot> const &);
template CombatBehaviorFunc2<float (*)(TESObjectREFR const *, TESObjectREFR const *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>::CombatBehaviorFunc2(float (*const)(TESObjectREFR const *, TESObjectREFR const *), CombatBehaviorTree::CombatBehaviorAttacker const &, CombatBehaviorTree::CombatBehaviorTarget const &);
template CombatBehaviorMemberFunc1<CombatController, bool (CombatController::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorAttacker>::CombatBehaviorMemberFunc1(bool (CombatController::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorAttacker const &);
template CombatBehaviorMemberFunc<CombatGroup, bool (CombatGroup::*)() const>::CombatBehaviorMemberFunc(bool (CombatGroup::*)() const);
template CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>::CombatBehaviorMemberFunc(bool (CombatState::*)() const);
template CombatBehaviorTreeNodeObject<CombatBehaviorAttackLow>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorPursueTarget>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorFunc2<float (*)(TESObjectREFR const *, TESObjectREFR const *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, float, OpLessThan>>, OpAnd>>>::CombatBehaviorTreeValueNodeT(CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorFunc2<float (*)(TESObjectREFR const *, TESObjectREFR const *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, float, OpLessThan>>, OpAnd>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatGroup, bool (CombatGroup::*)() const>>>::CombatBehaviorTreeValueNodeT(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatGroup, bool (CombatGroup::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>>>::CombatBehaviorTreeValueNodeT(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc1<CombatController, bool (CombatController::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorAttacker>, OpNot>>>::CombatBehaviorTreeValueNodeT(CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc1<CombatController, bool (CombatController::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorAttacker>, OpNot>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>>>::CombatBehaviorTreeValueNodeT(CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc1<CombatController, bool (CombatController::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorAttacker>, OpNot>::CombatBehaviorUnaryExpression(CombatBehaviorMemberFunc1<CombatController, bool (CombatController::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorAttacker> const &);
template CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>::CombatBehaviorUnaryExpression(CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const> const &);
template CombatBehaviorTreeNodeObject<CombatBehaviorAttackLow>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorPursueTarget>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorFunc2<float (*)(TESObjectREFR const *, TESObjectREFR const *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, float, OpLessThan>>, OpAnd>>>::~CombatBehaviorTreeValueNodeT();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatGroup, bool (CombatGroup::*)() const>>>::~CombatBehaviorTreeValueNodeT();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>>>::~CombatBehaviorTreeValueNodeT();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc1<CombatController, bool (CombatController::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorAttacker>, OpNot>>>::~CombatBehaviorTreeValueNodeT();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>>>::~CombatBehaviorTreeValueNodeT();
template CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc1<CombatController, bool (CombatController::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorAttacker>, OpNot>> CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatController, bool (CombatController::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorAttacker>>::operator!();
template CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>> CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>>::operator!();
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorAttackLow>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorPursueTarget>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>::Exit(CombatBehaviorThread *) const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>::GetType() const;
template unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorFunc2<float (*)(TESObjectREFR const *, TESObjectREFR const *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, float, OpLessThan>>, OpAnd>>>::GetValue() const;
template unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatGroup, bool (CombatGroup::*)() const>>>::GetValue() const;
template unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>>>::GetValue() const;
template unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc1<CombatController, bool (CombatController::*)(Actor *) const, CombatBehaviorTree::CombatBehaviorAttacker>, OpNot>>>::GetValue() const;
template unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>>>::GetValue() const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>::Update(CombatBehaviorThread *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>::Validate(CombatBehaviorTreeNode const *) const;

#ifdef BETAVERSION
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
#endif
