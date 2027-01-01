// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorRangedThrow.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatBehaviorContextThrow;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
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
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatbehaviorequip.h"
#include "game/ai/combat/combatbehaviorexpression.h"
#include "game/ai/combat/combatbehaviorrangedthrow.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreenode.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatinventoryitem.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextThrow, float (CombatBehaviorContextThrow::*)() const>>, float>;
template struct EmitConversion<CombatBehaviorMemberFunc<CombatBehaviorContextThrow, float (CombatBehaviorContextThrow::*)() const>, float>;
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddRandomNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextThrow, float (CombatBehaviorContextThrow::*)() const>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextThrow, float (CombatBehaviorContextThrow::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextThrow>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextThrow, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>> const &);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorThrow>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextThrow, float (CombatBehaviorContextThrow::*)() const>>>>>(CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextThrow, float (CombatBehaviorContextThrow::*)() const>>>> const &, bool);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateContext<CombatBehaviorContextThrow, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>> const &);
template CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextThrow, float (CombatBehaviorContextThrow::*)() const>>>> CombatBehaviorTree::CreateExpression<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextThrow, float (CombatBehaviorContextThrow::*)() const>>>(bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextThrow, float (CombatBehaviorContextThrow::*)() const>> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextThrow, float (CombatBehaviorContextThrow::*)() const>> CombatBehaviorTree::CreateExpression<CombatBehaviorContextThrow, float (CombatBehaviorContextThrow::*)() const>(float (CombatBehaviorContextThrow::*)() const);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorThrow>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorContextThrow>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorThrow>();
template CombatBehaviorContextThrow * CombatBehaviorController::GetClass<CombatBehaviorContextThrow>();
template CombatBehaviorContextThrow * CombatBehaviorStack::GetObjectA<CombatBehaviorContextThrow>(unsigned int) const;
template CombatBehaviorContextThrow * CombatBehaviorStack::ObjectPtr::GetObjectA<CombatBehaviorContextThrow>() const;
template CombatBehaviorContextThrow * CombatBehaviorThread::ObjectPtr::GetObjectA<CombatBehaviorContextThrow>() const;
template CombatBehaviorThrow * CombatBehaviorStack::GetObjectA<CombatBehaviorThrow>(unsigned int) const;
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorContextThrow>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorContextThrow>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorThrow>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorThrow>();
template BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextThrow, CombatBehaviorContextBase>>>::BSTSingletonImplicit();
template CombatBehaviorContext<CombatBehaviorContextThrow>::CombatBehaviorContext();
template CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextThrow, float (CombatBehaviorContextThrow::*)() const>>>>::CombatBehaviorExpression(CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextThrow, float (CombatBehaviorContextThrow::*)() const>>> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextThrow, float (CombatBehaviorContextThrow::*)() const>>::CombatBehaviorExpression(CombatBehaviorMemberFunc<CombatBehaviorContextThrow, float (CombatBehaviorContextThrow::*)() const> const &);
template CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextThrow, float (CombatBehaviorContextThrow::*)() const>>>::CombatBehaviorFunc1(bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextThrow, float (CombatBehaviorContextThrow::*)() const>> const &);
template CombatBehaviorMemberFunc<CombatBehaviorContextThrow, float (CombatBehaviorContextThrow::*)() const>::CombatBehaviorMemberFunc(float (CombatBehaviorContextThrow::*)() const);
template CombatBehaviorStaticBlackboard<CombatBehaviorContextThrow, CombatBehaviorContextBase>::CombatBehaviorStaticBlackboard();
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextThrow, float (CombatBehaviorContextThrow::*)() const>>>>>::CombatBehaviorTreeConditionalNode(CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextThrow, float (CombatBehaviorContextThrow::*)() const>>>> const &, bool);
template CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextThrow, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>::CombatBehaviorTreeCreateContextNode1(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>> const &);
template CombatBehaviorTreeCreateContextNode<CombatBehaviorContextThrow>::CombatBehaviorTreeCreateContextNode();
template CombatBehaviorTreeNodeObject<CombatBehaviorThrow>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorThrow>::CombatBehaviorTreeNodeObjectBase();
template CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextThrow, CombatBehaviorContextBase>>::CombatStaticBlackboard();
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextThrow, CombatBehaviorContextBase>>::CombatStaticBlackboardMemberArray();
template BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextThrow, CombatBehaviorContextBase>>>::~BSTSingletonImplicit();
template CombatBehaviorContext<CombatBehaviorContextThrow>::~CombatBehaviorContext();
template CombatBehaviorStaticBlackboard<CombatBehaviorContextThrow, CombatBehaviorContextBase>::~CombatBehaviorStaticBlackboard();
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextThrow, float (CombatBehaviorContextThrow::*)() const>>>>>::~CombatBehaviorTreeConditionalNode();
template CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextThrow, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>::~CombatBehaviorTreeCreateContextNode1();
template CombatBehaviorTreeCreateContextNode<CombatBehaviorContextThrow>::~CombatBehaviorTreeCreateContextNode();
template CombatBehaviorTreeNodeObject<CombatBehaviorThrow>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorThrow>::~CombatBehaviorTreeNodeObjectBase();
template CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextThrow, CombatBehaviorContextBase>>::~CombatStaticBlackboard();
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextThrow, CombatBehaviorContextBase>>::~CombatStaticBlackboardMemberArray();
template void CombatBehaviorContext<CombatBehaviorContextThrow>::Abort();
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextThrow>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorThrow>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorStaticBlackboardBase<CombatBehaviorContextThrow, CombatBehaviorContextBase>::AllocateBuffer(unsigned int);
template void CombatBehaviorStaticBlackboardBase<CombatBehaviorContextThrow, CombatBehaviorContextBase>::DeallocateBuffer(unsigned int);
template void CombatBehaviorContext<CombatBehaviorContextThrow>::Enter();
template void CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextThrow, float (CombatBehaviorContextThrow::*)() const>>>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextThrow, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextThrow>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorThrow>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextThrow>::EnterContext(CombatBehaviorThread *, CombatBehaviorStack::ObjectPtr) const;
template void CombatBehaviorContext<CombatBehaviorContextThrow>::Exit();
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextThrow>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorContext<CombatBehaviorContextThrow>::Fail();
template CombatStaticBlackboardMemberBase const * CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextThrow, CombatBehaviorContextBase>>::FindMember(BSFixedString const &) const;
template char * CombatBehaviorStaticBlackboardBase<CombatBehaviorContextThrow, CombatBehaviorContextBase>::GetBuffer() const;
template CombatBehaviorContextThrow * CombatBehaviorContext<CombatBehaviorContextThrow>::GetClass(CombatBehaviorThread *);
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextThrow, float (CombatBehaviorContextThrow::*)() const>>>>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorThrow>::GetClassType();
template CombatBehaviorContextThrow * CombatBehaviorContext<CombatBehaviorContextThrow>::GetContext();
template CombatBehaviorContextThrow * CombatBehaviorContextChild<CombatBehaviorContextThrow, CombatBehaviorAction>::GetContext() const;
template unsigned int CombatBehaviorStaticBlackboardBase<CombatBehaviorContextThrow, CombatBehaviorContextBase>::GetMemberSize();
template unsigned int CombatBehaviorContext<CombatBehaviorContextThrow>::GetObjectExtraSize();
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextThrow, float (CombatBehaviorContextThrow::*)() const>>>>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorThrow>::GetType() const;
template void CombatBehaviorContext<CombatBehaviorContextThrow>::LoadGame(BGSLoadFormBuffer *);
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextThrow>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorThrow>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextThrow, CombatBehaviorContextBase>> & BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextThrow, CombatBehaviorContextBase>>>::QInstance();
template CombatStaticBlackboardMemberBase const * CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextThrow, CombatBehaviorContextBase>>::QMember(unsigned int) const;
template unsigned int CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextThrow, CombatBehaviorContextBase>>::QMemberCount() const;
template unsigned int CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextThrow, CombatBehaviorContextBase>>::QMemberSize() const;
template void CombatBehaviorContext<CombatBehaviorContextThrow>::SaveGame(BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorThrow>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextThrow, CombatBehaviorContextBase>>::SaveGame(BGSSaveGameBuffer *) const;
template void CombatBehaviorContext<CombatBehaviorContextThrow>::Update();
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorThrow>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextThrow>::UpdateContext(CombatBehaviorThread *, CombatBehaviorContextBase *) const;
template bool CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextThrow, float (CombatBehaviorContextThrow::*)() const>>>>>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeCreateContextNode<CombatBehaviorContextThrow>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorThrow>::Validate(CombatBehaviorTreeNode const *) const;

#ifdef BETAVERSION
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorThrow>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
#endif
