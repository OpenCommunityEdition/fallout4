// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorMagic.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatBehaviorCastConcentrationSpell;
class __declspec(dllexport) CombatBehaviorCastImmediateSpell;
class __declspec(dllexport) CombatProjectileAimController;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsattachtechniques.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatbehaviorequip.h"
#include "game/ai/combat/combatbehaviorexpression.h"
#include "game/ai/combat/combatbehaviormagic.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreenode.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatinventoryitem.h"
#include "game/ai/combat/combatmagiccaster.h"
#include "game/ai/combat/combatobject.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/tesforms/character/bgsequipslot.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, MagicSystem::CastingType (CombatBehaviorContextMagic::*)() const>>, unsigned int>;
template struct EmitConversion<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, MagicSystem::CastingType (CombatBehaviorContextMagic::*)() const>, unsigned int>;
template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>>, float>;
template struct EmitConversion<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>, float>;
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddRandomNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, MagicSystem::CastingType (CombatBehaviorContextMagic::*)() const>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, MagicSystem::CastingType (CombatBehaviorContextMagic::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNode<MagicSystem::CastingType>(char const *, MagicSystem::CastingType const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, MagicSystem::CastingType (CombatBehaviorContextMagic::*)() const>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, MagicSystem::CastingType (CombatBehaviorContextMagic::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNodeT<unsigned int, MagicSystem::CastingType>(char const *, MagicSystem::CastingType const &, CombatBehaviorTreeNode *);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorCastConcentrationSpell>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorCastConcentrationSpell, bool>(bool const &);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorCastImmediateSpell>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorCastImmediateSpell, bool>(bool const &);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextMagic>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextMagic, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>> const &);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorPrepareDualCast>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>>>>>(CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>>>> const &, bool);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateContext<CombatBehaviorContextMagic, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>> const &);
template CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>>>> CombatBehaviorTree::CreateExpression<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>>>(bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, MagicSystem::CastingType (CombatBehaviorContextMagic::*)() const>> CombatBehaviorTree::CreateExpression<CombatBehaviorContextMagic, MagicSystem::CastingType (CombatBehaviorContextMagic::*)() const>(MagicSystem::CastingType (CombatBehaviorContextMagic::*)() const);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>> CombatBehaviorTree::CreateExpression<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>(float (CombatBehaviorContextMagic::*)() const);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorCastConcentrationSpell>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorCastConcentrationSpell, bool>(bool const &);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorCastImmediateSpell>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorCastImmediateSpell, bool>(bool const &);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorPrepareDualCast>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorCastConcentrationSpell>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorCastImmediateSpell>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorContextMagic>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorPrepareDualCast>();
template CombatBehaviorContextMagic * CombatBehaviorController::GetClass<CombatBehaviorContextMagic>();
template CombatBehaviorCastConcentrationSpell * CombatBehaviorStack::GetObjectA<CombatBehaviorCastConcentrationSpell>(unsigned int) const;
template CombatBehaviorCastImmediateSpell * CombatBehaviorStack::GetObjectA<CombatBehaviorCastImmediateSpell>(unsigned int) const;
template CombatBehaviorContextMagic * CombatBehaviorStack::GetObjectA<CombatBehaviorContextMagic>(unsigned int) const;
template CombatBehaviorContextMagic * CombatBehaviorStack::ObjectPtr::GetObjectA<CombatBehaviorContextMagic>() const;
template CombatBehaviorContextMagic * CombatBehaviorThread::ObjectPtr::GetObjectA<CombatBehaviorContextMagic>() const;
template CombatBehaviorPrepareDualCast * CombatBehaviorStack::GetObjectA<CombatBehaviorPrepareDualCast>(unsigned int) const;
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorCastConcentrationSpell>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorCastConcentrationSpell>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorCastImmediateSpell>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorCastImmediateSpell>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorContextMagic>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorContextMagic>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorPrepareDualCast>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorPrepareDualCast>();
template void CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>::Load<CombatMagicCaster>(BGSLoadFormBuffer *, NiPointer<CombatMagicCaster> &);
template BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMagic, CombatBehaviorContextBase>>>::BSTSingletonImplicit();
template CombatBehaviorContext<CombatBehaviorContextMagic>::CombatBehaviorContext();
template CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>>>>::CombatBehaviorExpression(CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>>> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, MagicSystem::CastingType (CombatBehaviorContextMagic::*)() const>>::CombatBehaviorExpression(CombatBehaviorMemberFunc<CombatBehaviorContextMagic, MagicSystem::CastingType (CombatBehaviorContextMagic::*)() const> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>>::CombatBehaviorExpression(CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const> const &);
template CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>>>::CombatBehaviorFunc1(bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>> const &);
template CombatBehaviorMemberFunc<CombatBehaviorContextMagic, MagicSystem::CastingType (CombatBehaviorContextMagic::*)() const>::CombatBehaviorMemberFunc(MagicSystem::CastingType (CombatBehaviorContextMagic::*)() const);
template CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>::CombatBehaviorMemberFunc(float (CombatBehaviorContextMagic::*)() const);
template CombatBehaviorStaticBlackboard<CombatBehaviorContextMagic, CombatBehaviorContextBase>::CombatBehaviorStaticBlackboard();
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>>>>>::CombatBehaviorTreeConditionalNode(CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>>>> const &, bool);
template CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextMagic, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>::CombatBehaviorTreeCreateContextNode1(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>> const &);
template CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>::CombatBehaviorTreeCreateContextNode();
template CombatBehaviorTreeNodeObject1<CombatBehaviorCastConcentrationSpell, bool>::CombatBehaviorTreeNodeObject1(bool const &);
template CombatBehaviorTreeNodeObject1<CombatBehaviorCastImmediateSpell, bool>::CombatBehaviorTreeNodeObject1(bool const &);
template CombatBehaviorTreeNodeObject<CombatBehaviorCastConcentrationSpell>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorCastImmediateSpell>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorPrepareDualCast>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, MagicSystem::CastingType (CombatBehaviorContextMagic::*)() const>>>::CombatBehaviorTreeValueNodeT(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, MagicSystem::CastingType (CombatBehaviorContextMagic::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTreeValueNodeT<unsigned int, MagicSystem::CastingType>::CombatBehaviorTreeValueNodeT(MagicSystem::CastingType const &, CombatBehaviorTreeNode *);
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMagic, CombatBehaviorContextBase>>::CombatStaticBlackboardMemberArray();
template NiPointer<CombatMagicCaster>::NiPointer();
template BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMagic, CombatBehaviorContextBase>>>::~BSTSingletonImplicit();
template CombatBehaviorContext<CombatBehaviorContextMagic>::~CombatBehaviorContext();
template CombatBehaviorStaticBlackboard<CombatBehaviorContextMagic, CombatBehaviorContextBase>::~CombatBehaviorStaticBlackboard();
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>>>>>::~CombatBehaviorTreeConditionalNode();
template CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextMagic, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>::~CombatBehaviorTreeCreateContextNode1();
template CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>::~CombatBehaviorTreeCreateContextNode();
template CombatBehaviorTreeNodeObject1<CombatBehaviorCastConcentrationSpell, bool>::~CombatBehaviorTreeNodeObject1();
template CombatBehaviorTreeNodeObject1<CombatBehaviorCastImmediateSpell, bool>::~CombatBehaviorTreeNodeObject1();
template CombatBehaviorTreeNodeObject<CombatBehaviorCastConcentrationSpell>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorCastImmediateSpell>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorPrepareDualCast>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, MagicSystem::CastingType (CombatBehaviorContextMagic::*)() const>>>::~CombatBehaviorTreeValueNodeT();
template CombatBehaviorTreeValueNodeT<unsigned int, MagicSystem::CastingType>::~CombatBehaviorTreeValueNodeT();
template CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMagic, CombatBehaviorContextBase>>::~CombatStaticBlackboard();
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMagic, CombatBehaviorContextBase>>::~CombatStaticBlackboardMemberArray();
template NiPointer<CombatMagicCaster>::~NiPointer();
template NiPointer<CombatMagicCaster> & NiPointer<CombatMagicCaster>::operator=(CombatMagicCaster *);
template struct EmitConversion<NiPointer<CombatMagicCaster>, CombatMagicCaster *>;
template CombatMagicCaster * NiPointer<CombatMagicCaster>::operator->() const;
template void CombatBehaviorContext<CombatBehaviorContextMagic>::Abort();
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>::Abort(CombatBehaviorThread *) const;
template CombatMagicCaster * NiPointer<CombatMagicCaster>::Acquire(CombatMagicCaster *);
template void CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMagic, CombatBehaviorContextBase>::AllocateBuffer(unsigned int);
template void CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMagic, CombatBehaviorContextBase>::DeallocateBuffer(unsigned int);
template void CombatBehaviorContext<CombatBehaviorContextMagic>::Enter();
template void CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>>>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextMagic, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject1<CombatBehaviorCastConcentrationSpell, bool>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject1<CombatBehaviorCastImmediateSpell, bool>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorCastConcentrationSpell>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorCastImmediateSpell>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorPrepareDualCast>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>::EnterContext(CombatBehaviorThread *, CombatBehaviorStack::ObjectPtr) const;
template void CombatBehaviorContext<CombatBehaviorContextMagic>::Exit();
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorContext<CombatBehaviorContextMagic>::Fail();
template CombatStaticBlackboardMemberBase const * CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMagic, CombatBehaviorContextBase>>::FindMember(BSFixedString const &) const;
template char * CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMagic, CombatBehaviorContextBase>::GetBuffer() const;
template CombatBehaviorContextMagic * CombatBehaviorContext<CombatBehaviorContextMagic>::GetClass(CombatBehaviorThread *);
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>>>>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>::GetClassType();
template CombatBehaviorContextMagic * CombatBehaviorContext<CombatBehaviorContextMagic>::GetContext();
template CombatBehaviorContextMagic * CombatBehaviorContextChild<CombatBehaviorContextMagic, CombatBehaviorAction>::GetContext() const;
template CombatBehaviorContextMagic * CombatBehaviorContextChild<CombatBehaviorContextMagic, CombatBehaviorBranch>::GetContext() const;
template unsigned int CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMagic, CombatBehaviorContextBase>::GetMemberSize();
template unsigned int CombatBehaviorContext<CombatBehaviorContextMagic>::GetObjectExtraSize();
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>>>>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>::GetType() const;
template unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, MagicSystem::CastingType (CombatBehaviorContextMagic::*)() const>>>::GetValue() const;
template unsigned int CombatBehaviorTreeValueNodeT<unsigned int, MagicSystem::CastingType>::GetValue() const;
template void CombatBehaviorContext<CombatBehaviorContextMagic>::LoadGame(BGSLoadFormBuffer *);
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMagic, CombatBehaviorContextBase>> & BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMagic, CombatBehaviorContextBase>>>::QInstance();
template CombatStaticBlackboardMemberBase const * CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMagic, CombatBehaviorContextBase>>::QMember(unsigned int) const;
template unsigned int CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMagic, CombatBehaviorContextBase>>::QMemberCount() const;
template unsigned int CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMagic, CombatBehaviorContextBase>>::QMemberSize() const;
template void NiPointer<CombatMagicCaster>::Release(CombatMagicCaster *);
template void CombatBehaviorContext<CombatBehaviorContextMagic>::SaveGame(BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMagic, CombatBehaviorContextBase>>::SaveGame(BGSSaveGameBuffer *) const;
template void CombatBehaviorContext<CombatBehaviorContextMagic>::Update();
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>::UpdateContext(CombatBehaviorThread *, CombatBehaviorContextBase *) const;
template bool CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>>>>>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>::Validate(CombatBehaviorTreeNode const *) const;

#ifdef BETAVERSION
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
#endif
