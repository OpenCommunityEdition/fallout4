// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorMelee.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatPtr;
class __declspec(dllexport) CombatStaticBlackboardMemberBase;
class __declspec(dllexport) CombatBehaviorContextMelee;
class __declspec(dllexport) AITimer;
class __declspec(dllexport) CombatBehaviorAccessors;
class __declspec(dllexport) CombatAttackData;
class __declspec(dllexport) CombatMotionStateChangeEvent;
class __declspec(dllexport) BGSAttackData;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorequip.h"
#include "game/ai/combat/combatbehaviorexpression.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviormelee.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreenode.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatdelegate.h"
#include "game/ai/combat/combatevent.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatinventoryitem.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatptr.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/bgsattackdata.h"
#include "shared/misc/bgsinteractionutils.h"

template unsigned int BSTArray<CombatStaticBlackboardMemberBase const *, BSTArrayHeapAllocator>::Add<CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>, AITimer> *>(CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>, AITimer> *);
template unsigned int BSTArray<BSTTuple<CombatAttackData *, float>, BSScrapArrayAllocator>::Add<CombatAttackData *, float>(CombatAttackData *, float);
template void CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>>::AddMember<AITimer>(CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>, AITimer> *, unsigned int);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextMelee>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorSpecialAttack>();
template void BSTArray<CombatStaticBlackboardMemberBase const *, BSTArrayHeapAllocator>::ConstructItems<CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>, AITimer> *>(unsigned int, unsigned int, CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>, AITimer> *);
template void BSTArray<BSTTuple<CombatAttackData *, float>, BSScrapArrayAllocator>::ConstructItems<CombatAttackData *, float>(unsigned int, unsigned int, CombatAttackData *, float);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateContext<CombatBehaviorContextMelee, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>, CombatBehaviorContextMelee::ATTACK_TYPE>(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>> const &, CombatBehaviorContextMelee::ATTACK_TYPE const &);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorAttack>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorRetargetAttack>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorSpecialAttack>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorAttack>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorContextMelee>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorRetargetAttack>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorSpecialAttack>();
template unsigned int Find<InteractionUtils::InteractionCombatData, bool (InteractionUtils::InteractionCombatData const &, BSFixedString const &), BSScrapArrayAllocator, BSFixedString>(BSTArray<InteractionUtils::InteractionCombatData, BSScrapArrayAllocator> const &, BSFixedString const &, unsigned int, bool (&)(InteractionUtils::InteractionCombatData const &, BSFixedString const &));
template unsigned int CombatEventUtilities::GetEventID<CombatMotionStateChangeEvent>();
template AITimer & CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>>::GetMember<AITimer>(CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>, AITimer> const &);
template CombatBehaviorAttack * CombatBehaviorStack::GetObjectA<CombatBehaviorAttack>(unsigned int) const;
template CombatBehaviorContextMelee * CombatBehaviorStack::ObjectPtr::GetObjectA<CombatBehaviorContextMelee>() const;
template CombatBehaviorRetargetAttack * CombatBehaviorStack::GetObjectA<CombatBehaviorRetargetAttack>(unsigned int) const;
template CombatBehaviorSpecialAttack * CombatBehaviorStack::GetObjectA<CombatBehaviorSpecialAttack>(unsigned int) const;
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorAttack>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorAttack>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorContextMelee>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorContextMelee>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorRetargetAttack>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorRetargetAttack>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorSpecialAttack>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorSpecialAttack>();
template void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load<CombatMeleeAimController>(BGSLoadGameBuffer *, NiPointer<CombatMeleeAimController> &);
template void CombatEventSource::Register<CombatMotionStateChangeEvent>(CombatDelegate<void (CombatMotionStateChangeEvent &)> const &);
template void CombatEventSource::Unregister<CombatMotionStateChangeEvent>(CombatPtr const &);
template AutoRegisterCreator<CombatMeleeDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template BSScrapArray<BSTTuple<CombatAttackData *, float>>::BSScrapArray(unsigned int);
template BSTArray<BSTTuple<CombatAttackData *, float>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<CombatMeleeDebugData::AttackData, BSTArrayHeapAllocator>::BSTArray<CombatMeleeDebugData::AttackData, BSTArrayHeapAllocator>();
template BSTArray<CombatAttackData, BSTArrayHeapAllocator>::BSTArray<CombatAttackData, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<CombatAttackData>::BSTArrayConstIterator(CombatAttackData const *);
template BSTArrayIterator<CombatAttackData>::BSTArrayIterator(CombatAttackData *);
template BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>::BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>();
template BSTTuple<CombatAttackData *, float>::BSTTuple(CombatAttackData *const &, float const &);
template CombatBehaviorContext<CombatBehaviorContextMelee>::CombatBehaviorContext<CombatBehaviorContextMelee>();
template CombatBehaviorEventSink<CombatBehaviorAttack, CombatMotionStateChangeEvent>::CombatBehaviorEventSink<CombatBehaviorAttack, CombatMotionStateChangeEvent>();
template CombatBehaviorStaticBlackboard<CombatBehaviorContextMelee, CombatBehaviorContextBase>::CombatBehaviorStaticBlackboard<CombatBehaviorContextMelee, CombatBehaviorContextBase>();
template CombatBehaviorTreeCreateContextNode2<CombatBehaviorContextMelee, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>, CombatBehaviorContextMelee::ATTACK_TYPE>::CombatBehaviorTreeCreateContextNode2<CombatBehaviorContextMelee, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>, CombatBehaviorContextMelee::ATTACK_TYPE>(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>> const &, CombatBehaviorContextMelee::ATTACK_TYPE const &);
template CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>::CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>();
template CombatBehaviorTreeNodeObject<CombatBehaviorAttack>::CombatBehaviorTreeNodeObject<CombatBehaviorAttack>();
template CombatBehaviorTreeNodeObject<CombatBehaviorRetargetAttack>::CombatBehaviorTreeNodeObject<CombatBehaviorRetargetAttack>();
template CombatBehaviorTreeNodeObject<CombatBehaviorSpecialAttack>::CombatBehaviorTreeNodeObject<CombatBehaviorSpecialAttack>();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>();
template CombatBlackboardMember<CombatStaticBlackboardMemberBase, AITimer>::CombatBlackboardMember(char const *);
template CombatDelegate<void (CombatMotionStateChangeEvent &)>::CombatDelegate<void (CombatMotionStateChangeEvent &)>(CombatBehaviorThread *, void const *, void (*)(CombatPtr const &, CombatMotionStateChangeEvent &));
template NiPointer<CombatMeleeAimController>::NiPointer<CombatMeleeAimController>();
template AutoRegisterCombatObject<CombatMeleeDebugData>::~AutoRegisterCombatObject<CombatMeleeDebugData>();
template AutoRegisterCreator<CombatMeleeDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator<CombatMeleeDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template BSTArray<BSTTuple<CombatAttackData *, float>, BSScrapArrayAllocator>::~BSTArray<BSTTuple<CombatAttackData *, float>, BSScrapArrayAllocator>();
template BSTArray<CombatMeleeDebugData::AttackData, BSTArrayHeapAllocator>::~BSTArray<CombatMeleeDebugData::AttackData, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<CombatAttackData>::~BSTArrayConstIterator<CombatAttackData>();
template BSTArrayIterator<CombatAttackData>::~BSTArrayIterator<CombatAttackData>();
template BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>::~BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>();
template CombatBehaviorContext<CombatBehaviorContextMelee>::~CombatBehaviorContext<CombatBehaviorContextMelee>();
template CombatBehaviorEventSink<CombatBehaviorAttack, CombatMotionStateChangeEvent>::~CombatBehaviorEventSink<CombatBehaviorAttack, CombatMotionStateChangeEvent>();
template CombatBehaviorStaticBlackboard<CombatBehaviorContextMelee, CombatBehaviorContextBase>::~CombatBehaviorStaticBlackboard<CombatBehaviorContextMelee, CombatBehaviorContextBase>();
template CombatBehaviorTreeCreateContextNode2<CombatBehaviorContextMelee, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>, CombatBehaviorContextMelee::ATTACK_TYPE>::~CombatBehaviorTreeCreateContextNode2<CombatBehaviorContextMelee, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>, CombatBehaviorContextMelee::ATTACK_TYPE>();
template CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>::~CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>();
template CombatBehaviorTreeNodeObject<CombatBehaviorAttack>::~CombatBehaviorTreeNodeObject<CombatBehaviorAttack>();
template CombatBehaviorTreeNodeObject<CombatBehaviorRetargetAttack>::~CombatBehaviorTreeNodeObject<CombatBehaviorRetargetAttack>();
template CombatBehaviorTreeNodeObject<CombatBehaviorSpecialAttack>::~CombatBehaviorTreeNodeObject<CombatBehaviorSpecialAttack>();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>::~CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>::~CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>::~CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>();
template CombatBlackboardMember<CombatStaticBlackboardMemberBase, AITimer>::~CombatBlackboardMember<CombatStaticBlackboardMemberBase, AITimer>();
template CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>>::~CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>>();
template CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>, AITimer>::~CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>, AITimer>();
template NiPointer<CombatMeleeAimController>::~NiPointer<CombatMeleeAimController>();
template NiPointer<CombatMeleeAimController> & NiPointer<CombatMeleeAimController>::operator=(CombatMeleeAimController *);
template bool BSTArrayConstIterator<CombatAttackData>::operator!=(BSTArrayConstIterator<CombatAttackData> const &) const;
template BSTTuple<CombatAttackData *, float> & BSTArray<BSTTuple<CombatAttackData *, float>, BSScrapArrayAllocator>::operator[](unsigned int);
template CombatMeleeDebugData::AttackData & BSTArray<CombatMeleeDebugData::AttackData, BSTArrayHeapAllocator>::operator[](unsigned int);
template CombatMeleeDebugData::AttackData const & BSTArray<CombatMeleeDebugData::AttackData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template CombatAttackData & BSTArray<CombatAttackData, BSTArrayHeapAllocator>::operator[](unsigned int);
template CombatAttackData const & BSTArray<CombatAttackData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template CombatMeleeAimController * NiPointer<CombatMeleeAimController>::operator->() const;
template CombatAttackData & BSTArrayIterator<CombatAttackData>::operator*() const;
template BSTArrayIterator<CombatAttackData> & BSTArrayIterator<CombatAttackData>::operator++();
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>::Abort(CombatBehaviorThread *) const;
template CombatMeleeAimController * NiPointer<CombatMeleeAimController>::Acquire(CombatMeleeAimController *);
template unsigned int BSTArray<CombatStaticBlackboardMemberBase const *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<CombatAttackData *, float>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<CombatAttackData, BSTArrayHeapAllocator>::AddUninitialized();
template void CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>::AllocateBuffer(unsigned int);
template void BSTArray<BSTTuple<CombatAttackData *, float>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<CombatMeleeDebugData::AttackData, BSTArrayHeapAllocator>::Clear(bool);
template void CombatBlackboardMember<CombatStaticBlackboardMemberBase, AITimer>::CreateObject(void *, void *) const;
template void CombatBlackboardMember<CombatStaticBlackboardMemberBase, AITimer>::CreateObject(void *) const;
template void CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>::DeallocateBuffer(unsigned int);
template void BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void CombatBlackboardMember<CombatStaticBlackboardMemberBase, AITimer>::DestroyObject(void *) const;
template void BSTArray<BSTTuple<CombatAttackData *, float>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatMeleeDebugData::AttackData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void CombatBehaviorTreeNodeObject<CombatBehaviorSpecialAttack>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorEventSink<CombatBehaviorAttack, CombatMotionStateChangeEvent>::EvalBehaviorFunction(CombatPtr const &, CombatMotionStateChangeEvent &);
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>::Exit(CombatBehaviorThread *) const;
template CombatStaticBlackboardMemberBase const * CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>>::FindMember(BSFixedString const &) const;
template CombatAttackData const & BSTArray<CombatAttackData, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template char * CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>::GetBuffer() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>::GetClassType();
template unsigned int CombatBlackboardMember<CombatStaticBlackboardMemberBase, AITimer>::GetObjectSize() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>::GetType() const;
template bool BSTArray<BSTTuple<CombatAttackData *, float>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void CombatBehaviorContext<CombatBehaviorContextMelee>::LoadGame(BGSLoadFormBuffer *);
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBlackboardMember<CombatStaticBlackboardMemberBase, AITimer>::LoadObject(BGSLoadGameBuffer *, void *) const;
template void CombatBlackboardMember<CombatStaticBlackboardMemberBase, AITimer>::MergeObjects(void *, void const *) const;
template void BSTArray<BSTTuple<CombatAttackData *, float>, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template CombatStaticBlackboardMemberBase const * CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>>::QMember(unsigned int) const;
template unsigned int CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>>::QMemberCount() const;
template void NiPointer<CombatMeleeAimController>::Release(CombatMeleeAimController *);
template void BSTArray<BSTTuple<CombatAttackData *, float>, BSScrapArrayAllocator>::RemoveFast(unsigned int, unsigned int);
template void CombatBehaviorContext<CombatBehaviorContextMelee>::SaveGame(BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>>::SaveGame(BGSSaveGameBuffer *) const;
template void CombatBlackboardMember<CombatStaticBlackboardMemberBase, AITimer>::SaveObject(BGSSaveGameBuffer *, void *) const;
template bool BSTArray<CombatMeleeDebugData::AttackData, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>::UpdateContext(CombatBehaviorThread *, CombatBehaviorContextBase *) const;
template bool CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>::Validate(CombatBehaviorTreeNode const *) const;
template BSTArrayIterator<CombatAttackData> BSTArray<CombatAttackData, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<CombatAttackData> BSTArray<CombatAttackData, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template unsigned int BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatMeleeDebugData>>, BSTArrayHeapAllocator>::Add<float, NiPointer<CombatMeleeDebugData>>(float, NiPointer<CombatMeleeDebugData>);
template void BSTArray<NiPointer<CombatMeleeDebugData>, BSScrapArrayAllocator>::ConstructItems<NiPointer<CombatMeleeDebugData> const &>(unsigned int, unsigned int, NiPointer<CombatMeleeDebugData> const &);
template void BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatMeleeDebugData>>, BSTArrayHeapAllocator>::ConstructItems<float, NiPointer<CombatMeleeDebugData>>(unsigned int, unsigned int, float, NiPointer<CombatMeleeDebugData>);
template CombatMeleeDebugData::AttackData && std::move<CombatMeleeDebugData::AttackData &>(CombatMeleeDebugData::AttackData &);
template BSScrapArray<NiPointer<CombatMeleeDebugData>>::BSScrapArray<NiPointer<CombatMeleeDebugData>>();
template BSTArray<NiPointer<CombatMeleeDebugData>, BSScrapArrayAllocator>::BSTArray<NiPointer<CombatMeleeDebugData>, BSScrapArrayAllocator>();
template BSTTuple<AITimeStamp, NiPointer<CombatMeleeDebugData>>::BSTTuple(AITimeStamp const &, NiPointer<CombatMeleeDebugData> const &);
template NiPointer<CombatMeleeDebugData>::NiPointer(NiPointer<CombatMeleeDebugData> const &);
template BSTArray<NiPointer<CombatMeleeDebugData>, BSScrapArrayAllocator>::~BSTArray<NiPointer<CombatMeleeDebugData>, BSScrapArrayAllocator>();
template unsigned int BSTArray<CombatMeleeDebugData::AttackData, BSTArrayHeapAllocator>::Add(CombatMeleeDebugData::AttackData &&);
template unsigned int BSTArray<NiPointer<CombatMeleeDebugData>, BSScrapArrayAllocator>::Add(NiPointer<CombatMeleeDebugData> const &);
template unsigned int BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatMeleeDebugData>>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<CombatMeleeDebugData>, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<NiPointer<CombatMeleeDebugData>, BSScrapArrayAllocator>::Clear(bool);
template CombatObjectBase * BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>::Create() const;
template void BSTArray<NiPointer<CombatMeleeDebugData>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatMeleeDebugData>>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatMeleeDebugData>>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
#endif
