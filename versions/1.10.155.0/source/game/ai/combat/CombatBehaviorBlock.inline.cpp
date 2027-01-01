// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorBlock.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatBehaviorContextBlock;
class __declspec(dllexport) CombatBehaviorContextMelee;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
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
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatbehaviorblock.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatbehaviorequip.h"
#include "game/ai/combat/combatbehaviorexpression.h"
#include "game/ai/combat/combatbehaviormelee.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreenode.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatinventoryitem.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const>>, unsigned int>;
template struct EmitConversion<CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const>, unsigned int>;
template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>>, float>;
template struct EmitConversion<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, float>;
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddRandomNode<CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>>>(char const *, CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorBash>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorBlock>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorBlockAttack>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorBlockThreat>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextBlock>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextBlock, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>, CombatBehaviorContextMelee::ATTACK_TYPE>(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>> const &, CombatBehaviorContextMelee::ATTACK_TYPE const &);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorParry>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>>>>>(CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>>>> const &, bool);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateContext<CombatBehaviorContextBlock, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>, CombatBehaviorContextMelee::ATTACK_TYPE>(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>> const &, CombatBehaviorContextMelee::ATTACK_TYPE const &);
template CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>> CombatBehaviorTree::CreateExpression<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>(float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker const &, CombatBehaviorTree::CombatBehaviorTarget const &);
template CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>>>> CombatBehaviorTree::CreateExpression<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>>>(bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const>> CombatBehaviorTree::CreateExpression<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const>(bool (CombatBehaviorContextBlock::*)() const);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorBash>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorBlock>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorBlockAttack>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorBlockThreat>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorParry>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorBash>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorBlock>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorBlockAttack>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorBlockThreat>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorContextBlock>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorParry>();
template CombatBehaviorContextBlock * CombatBehaviorController::GetClass<CombatBehaviorContextBlock>();
template CombatBehaviorBash * CombatBehaviorStack::GetObjectA<CombatBehaviorBash>(unsigned int) const;
template CombatBehaviorBlock * CombatBehaviorStack::GetObjectA<CombatBehaviorBlock>(unsigned int) const;
template CombatBehaviorBlockAttack * CombatBehaviorStack::GetObjectA<CombatBehaviorBlockAttack>(unsigned int) const;
template CombatBehaviorBlockThreat * CombatBehaviorStack::GetObjectA<CombatBehaviorBlockThreat>(unsigned int) const;
template CombatBehaviorContextBlock * CombatBehaviorStack::GetObjectA<CombatBehaviorContextBlock>(unsigned int) const;
template CombatBehaviorContextBlock * CombatBehaviorStack::ObjectPtr::GetObjectA<CombatBehaviorContextBlock>() const;
template CombatBehaviorContextBlock * CombatBehaviorThread::ObjectPtr::GetObjectA<CombatBehaviorContextBlock>() const;
template CombatBehaviorContextMelee * CombatBehaviorStack::GetObjectA<CombatBehaviorContextMelee>(unsigned int) const;
template CombatBehaviorContextMelee * CombatBehaviorThread::ObjectPtr::GetObjectA<CombatBehaviorContextMelee>() const;
template CombatBehaviorParry * CombatBehaviorStack::GetObjectA<CombatBehaviorParry>(unsigned int) const;
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorBash>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorBash>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorBlock>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorBlock>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorBlockAttack>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorBlockAttack>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorBlockThreat>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorBlockThreat>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorContextBlock>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorContextBlock>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorParry>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorParry>();
template BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>>>::BSTSingletonImplicit();
template CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>>>>::CombatBehaviorExpression(CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>>> const &);
template CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>>::CombatBehaviorExpression(CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const>>::CombatBehaviorExpression(CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const> const &);
template CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>>>::CombatBehaviorFunc1(bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>> const &);
template CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>::CombatBehaviorFunc2(float (*const)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker const &, CombatBehaviorTree::CombatBehaviorTarget const &);
template CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const>::CombatBehaviorMemberFunc(bool (CombatBehaviorContextBlock::*)() const);
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>>>>>::CombatBehaviorTreeConditionalNode(CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>>>> const &, bool);
template CombatBehaviorTreeCreateContextNode2<CombatBehaviorContextBlock, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>, CombatBehaviorContextMelee::ATTACK_TYPE>::CombatBehaviorTreeCreateContextNode2(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>> const &, CombatBehaviorContextMelee::ATTACK_TYPE const &);
template CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>::CombatBehaviorTreeCreateContextNode();
template CombatBehaviorTreeNodeObject<CombatBehaviorBash>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorBlock>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorBlockAttack>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorBlockThreat>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorParry>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const>>>::CombatBehaviorTreeValueNodeT(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>>::CombatStaticBlackboardMemberArray();
template BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>>>::~BSTSingletonImplicit();
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>>>>>::~CombatBehaviorTreeConditionalNode();
template CombatBehaviorTreeCreateContextNode2<CombatBehaviorContextBlock, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>, CombatBehaviorContextMelee::ATTACK_TYPE>::~CombatBehaviorTreeCreateContextNode2();
template CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>::~CombatBehaviorTreeCreateContextNode();
template CombatBehaviorTreeNodeObject<CombatBehaviorBash>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorBlock>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorBlockAttack>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorBlockThreat>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorParry>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const>>>::~CombatBehaviorTreeValueNodeT();
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>>::~CombatStaticBlackboardMemberArray();
template void CombatBehaviorContext<CombatBehaviorContextMelee>::Abort();
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>>>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode2<CombatBehaviorContextBlock, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>, CombatBehaviorContextMelee::ATTACK_TYPE>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorBash>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorBlock>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorBlockAttack>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorBlockThreat>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorParry>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>::EnterContext(CombatBehaviorThread *, CombatBehaviorStack::ObjectPtr) const;
template void CombatBehaviorContext<CombatBehaviorContextMelee>::Exit();
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorContext<CombatBehaviorContextMelee>::Fail();
template CombatBehaviorContextBlock * CombatBehaviorContext<CombatBehaviorContextBlock>::GetClass(CombatBehaviorThread *);
template CombatBehaviorContextMelee * CombatBehaviorContext<CombatBehaviorContextMelee>::GetClass(CombatBehaviorThread *);
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>>>>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>::GetClassType();
template CombatBehaviorContextBlock * CombatBehaviorContext<CombatBehaviorContextBlock>::GetContext();
template CombatBehaviorContextBlock * CombatBehaviorContextChild<CombatBehaviorContextBlock, CombatBehaviorAction>::GetContext() const;
template CombatBehaviorContextBlock * CombatBehaviorContextChild<CombatBehaviorContextBlock, CombatBehaviorBranch>::GetContext() const;
template unsigned int CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>::GetMemberSize();
template unsigned int CombatBehaviorContext<CombatBehaviorContextMelee>::GetObjectExtraSize();
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>>>>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>::GetType() const;
template unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const>>>::GetValue() const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>> & BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>>>::QInstance();
template unsigned int CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>>::QMemberSize() const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorContext<CombatBehaviorContextMelee>::Update();
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>::UpdateContext(CombatBehaviorThread *, CombatBehaviorContextBase *) const;
template bool CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc2<float (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>>>>>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>::Validate(CombatBehaviorTreeNode const *) const;

#ifdef BETAVERSION
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorContextMelee>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorContextMelee>();
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
#endif
