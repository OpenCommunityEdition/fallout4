// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorRangedGrenade.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorequip.h"
#include "game/ai/combat/combatbehaviorexpression.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviorrangedgrenade.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreenode.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatdelegate.h"
#include "game/ai/combat/combatdialoguemanager.h"
#include "game/ai/combat/combatevent.h"
#include "game/ai/combat/combatinventoryitem.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatptr.h"
#include "game/ai/combat/combattacticalutilities.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template unsigned int BSTArray<BSTTuple<float, CombatController *>, BSTArrayHeapAllocator>::Add<float, CombatController *>(float, CombatController *);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorGrenadeFlushTarget>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorGrenadeThrow>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorGrenadeThrowAtGroup>();
template unsigned int BSCRC32::CRC<CombatBlackboardMemberBase const *>(CombatBlackboardMemberBase const *const &, unsigned int);
template unsigned int BSCRC32::CRC<CombatBlackboardMemberBase const *>(CombatBlackboardMemberBase const *const &, unsigned int, BSIntToType<8>);
template void BSTArray<BSTTuple<float, CombatController *>, BSTArrayHeapAllocator>::ConstructItems<float, CombatController *>(unsigned int, unsigned int, float, CombatController *);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>>>>>(CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>>>> const &, bool);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateContext<CombatBehaviorContextGrenade, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>> const &);
template CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>>>> CombatBehaviorTree::CreateExpression<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>>>(bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>> CombatBehaviorTree::CreateExpression<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>(float (CombatBehaviorContextGrenade::*)() const);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>> CombatBehaviorTree::CreateExpression<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>(NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorGrenadeFlushTarget>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorGrenadeThrow>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorGrenadeThrowAtGroup>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorContextGrenade>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorGrenadeFlushTarget>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorGrenadeThrow>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorGrenadeThrowAtGroup>();
template bool BSTScatterTableKernel<BSTScatterTableTraits<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<unsigned int>(BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage> const *, unsigned int, CombatBlackboardMemberBase const *const &, unsigned int &) const;
template unsigned int CombatEventUtilities::GetEventID<CombatSuppressiveFireRequest>();
template AITimeStamp * CombatBehaviorStack::GetObjectA<AITimeStamp>(unsigned int) const;
template CombatBehaviorContextGrenade * CombatBehaviorStack::GetObjectA<CombatBehaviorContextGrenade>(unsigned int) const;
template CombatBehaviorContextGrenade * CombatBehaviorStack::ObjectPtr::GetObjectA<CombatBehaviorContextGrenade>() const;
template CombatBehaviorContextGrenade * CombatBehaviorThread::ObjectPtr::GetObjectA<CombatBehaviorContextGrenade>() const;
template CombatBehaviorEquipContext * CombatBehaviorStack::GetObjectA<CombatBehaviorEquipContext>(unsigned int) const;
template CombatBehaviorEquipContext * CombatBehaviorThread::ObjectPtr::GetObjectA<CombatBehaviorEquipContext>() const;
template CombatBehaviorGrenadeFlushTarget * CombatBehaviorStack::GetObjectA<CombatBehaviorGrenadeFlushTarget>(unsigned int) const;
template CombatBehaviorGrenadeThrow * CombatBehaviorStack::GetObjectA<CombatBehaviorGrenadeThrow>(unsigned int) const;
template CombatBehaviorGrenadeThrowAtGroup * CombatBehaviorStack::GetObjectA<CombatBehaviorGrenadeThrowAtGroup>(unsigned int) const;
template unsigned int CombatBehaviorStack::GetObjectSize<AITimeStamp>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<AITimeStamp>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorContextGrenade>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorContextGrenade>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorGrenadeFlushTarget>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorGrenadeFlushTarget>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorGrenadeThrow>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorGrenadeThrow>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorGrenadeThrowAtGroup>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorGrenadeThrowAtGroup>();
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, CombatBlackboardFlag const *const &)>(void (&)(unsigned int const &, CombatBlackboardFlag const *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, CombatBlackboardMemberBase const *const &)>(void (&)(BSFixedString const &, CombatBlackboardMemberBase const *const &), bool);
template void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load<CombatProjectileAimController>(BGSLoadGameBuffer *, NiPointer<CombatProjectileAimController> &);
template void CombatBlackboardUtilities::LoadObject<AITimeStamp>(BGSLoadGameBuffer *, AITimeStamp &);
template void CombatEventSource::Register<CombatSuppressiveFireRequest>(CombatDelegate<void (CombatSuppressiveFireRequest &)> const &);
template void CombatBlackboardUtilities::SaveObject<AITimeStamp>(BGSSaveGameBuffer *, AITimeStamp &);
template void CombatBlackboard::Set<AITimeStamp, float>(CombatBlackboardKey<AITimeStamp> const &, float const &);
template void CombatEventSource::Unregister<CombatSuppressiveFireRequest>(CombatPtr const &);
template BSTDefaultScatterTable<unsigned int, CombatBlackboardFlag const *>::BSTDefaultScatterTable<unsigned int, CombatBlackboardFlag const *>();
template BSTDefaultScatterTable<BSFixedString, CombatBlackboardMemberBase const *>::BSTDefaultScatterTable<BSFixedString, CombatBlackboardMemberBase const *>();
template BSTHashMap<unsigned int, CombatBlackboardFlag const *, BSTDefaultScatterTable>::BSTHashMap<unsigned int, CombatBlackboardFlag const *, BSTDefaultScatterTable>();
template BSTHashMap<BSFixedString, CombatBlackboardMemberBase const *, BSTDefaultScatterTable>::BSTHashMap<BSFixedString, CombatBlackboardMemberBase const *, BSTDefaultScatterTable>();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatBlackboardFlag const *, BSTDefaultScatterTable<unsigned int, CombatBlackboardFlag const *>>>::BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatBlackboardFlag const *, BSTDefaultScatterTable<unsigned int, CombatBlackboardFlag const *>>>();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, CombatBlackboardMemberBase const *, BSTDefaultScatterTable<BSFixedString, CombatBlackboardMemberBase const *>>>::BSTHashMapBase<BSTHashMapTraits<BSFixedString, CombatBlackboardMemberBase const *, BSTDefaultScatterTable<BSFixedString, CombatBlackboardMemberBase const *>>>();
template BSTScatterTable<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTable<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableDefaultKVStorage<CombatBlackboardMemberBase const *, unsigned int>::BSTScatterTableDefaultKVStorage(CombatBlackboardMemberBase const *const &, unsigned int const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade, CombatBehaviorContextBase>>>::BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade, CombatBehaviorContextBase>>>();
template BSTSingletonImplicit<CombatBlackboardManager>::BSTSingletonImplicit<CombatBlackboardManager>();
template BSTTuple<float, CombatController *>::BSTTuple(float const &, CombatController *const &);
template CombatBehaviorEventSink<CombatBehaviorContextGrenade, CombatSuppressiveFireRequest>::CombatBehaviorEventSink<CombatBehaviorContextGrenade, CombatSuppressiveFireRequest>();
template CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>>>>::CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>>>>(CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>>> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>>::CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>>(CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>::CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>(CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const> const &);
template CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>>>::CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>>>(bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>> const &);
template CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>::CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>(float (CombatBehaviorContextGrenade::*)() const);
template CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>::CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>(NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const);
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>>>>>::CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>>>>>(CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>>>> const &, bool);
template CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextGrenade, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>::CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextGrenade, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>> const &);
template CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>();
template CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeFlushTarget>::CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeFlushTarget>();
template CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrow>::CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrow>();
template CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrowAtGroup>::CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrowAtGroup>();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>();
template CombatBlackboardKey<AITimeStamp>::CombatBlackboardKey(char const *);
template CombatBlackboardMember<CombatBlackboardMemberBase, AITimeStamp>::CombatBlackboardMember(char const *);
template CombatDelegate<void (CombatSuppressiveFireRequest &)>::CombatDelegate<void (CombatSuppressiveFireRequest &)>(CombatBehaviorThread *, void const *, void (*)(CombatPtr const &, CombatSuppressiveFireRequest &));
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade, CombatBehaviorContextBase>>::CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade, CombatBehaviorContextBase>>();
template NiPointer<CombatProjectileAimController>::NiPointer<CombatProjectileAimController>();
template BSTDefaultScatterTable<unsigned int, CombatBlackboardFlag const *>::~BSTDefaultScatterTable<unsigned int, CombatBlackboardFlag const *>();
template BSTDefaultScatterTable<BSFixedString, CombatBlackboardMemberBase const *>::~BSTDefaultScatterTable<BSFixedString, CombatBlackboardMemberBase const *>();
template BSTHashMap<unsigned int, CombatBlackboardFlag const *, BSTDefaultScatterTable>::~BSTHashMap<unsigned int, CombatBlackboardFlag const *, BSTDefaultScatterTable>();
template BSTHashMap<BSFixedString, CombatBlackboardMemberBase const *, BSTDefaultScatterTable>::~BSTHashMap<BSFixedString, CombatBlackboardMemberBase const *, BSTDefaultScatterTable>();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatBlackboardFlag const *, BSTDefaultScatterTable<unsigned int, CombatBlackboardFlag const *>>>::~BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatBlackboardFlag const *, BSTDefaultScatterTable<unsigned int, CombatBlackboardFlag const *>>>();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, CombatBlackboardMemberBase const *, BSTDefaultScatterTable<BSFixedString, CombatBlackboardMemberBase const *>>>::~BSTHashMapBase<BSTHashMapTraits<BSFixedString, CombatBlackboardMemberBase const *, BSTDefaultScatterTable<BSFixedString, CombatBlackboardMemberBase const *>>>();
template BSTScatterTable<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTable<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableDefaultKVStorage<BSFixedString, CombatBlackboardMemberBase const *>::~BSTScatterTableDefaultKVStorage<BSFixedString, CombatBlackboardMemberBase const *>();
template BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage>();
template BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade, CombatBehaviorContextBase>>>::~BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade, CombatBehaviorContextBase>>>();
template BSTSingletonImplicit<CombatBlackboardManager>::~BSTSingletonImplicit<CombatBlackboardManager>();
template CombatBehaviorContext<CombatBehaviorContextGrenade>::~CombatBehaviorContext<CombatBehaviorContextGrenade>();
template CombatBehaviorEventSink<CombatBehaviorContextGrenade, CombatSuppressiveFireRequest>::~CombatBehaviorEventSink<CombatBehaviorContextGrenade, CombatSuppressiveFireRequest>();
template CombatBehaviorStaticBlackboard<CombatBehaviorContextGrenade, CombatBehaviorContextBase>::~CombatBehaviorStaticBlackboard<CombatBehaviorContextGrenade, CombatBehaviorContextBase>();
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>>>>>::~CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>>>>>();
template CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextGrenade, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>::~CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextGrenade, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>();
template CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::~CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>();
template CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeFlushTarget>::~CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeFlushTarget>();
template CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrow>::~CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrow>();
template CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrowAtGroup>::~CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrowAtGroup>();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::~CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::~CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::~CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>();
template CombatBlackboardKey<AITimeStamp>::~CombatBlackboardKey<AITimeStamp>();
template CombatBlackboardMember<CombatBlackboardMemberBase, AITimeStamp>::~CombatBlackboardMember<CombatBlackboardMemberBase, AITimeStamp>();
template CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade, CombatBehaviorContextBase>>::~CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade, CombatBehaviorContextBase>>();
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade, CombatBehaviorContextBase>>::~CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade, CombatBehaviorContextBase>>();
template NiPointer<CombatProjectileAimController>::~NiPointer<CombatProjectileAimController>();
template NiPointer<CombatProjectileAimController> & NiPointer<CombatProjectileAimController>::operator=(CombatProjectileAimController *);
template NiPointer<CombatInventoryItem>::operator CombatInventoryItem *() const;
template CombatProjectileAimController * NiPointer<CombatProjectileAimController>::operator->() const;
template CombatSuppressiveFireBehavior * NiPointer<CombatSuppressiveFireBehavior>::operator->() const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::Abort(CombatBehaviorThread *) const;
template CombatProjectileAimController * NiPointer<CombatProjectileAimController>::Acquire(CombatProjectileAimController *);
template unsigned int BSTArray<BSTTuple<float, CombatController *>, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade, CombatBehaviorContextBase>::AllocateBuffer(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage> *, CombatBlackboardMemberBase const *const &, unsigned int const &);
template void CombatBlackboardMember<CombatBlackboardMemberBase, AITimeStamp>::CreateObject(void *, void *) const;
template void CombatBlackboardMember<CombatBlackboardMemberBase, AITimeStamp>::CreateObject(void *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage> *) const;
template void CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade, CombatBehaviorContextBase>::DeallocateBuffer(unsigned int);
template void CombatBlackboardMember<CombatBlackboardMemberBase, AITimeStamp>::DestroyObject(void *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage> *);
template void CombatBehaviorContext<CombatBehaviorContextGrenade>::Enter();
template void CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextGrenade, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeFlushTarget>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrow>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrowAtGroup>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::EnterContext(CombatBehaviorThread *, CombatBehaviorStack::ObjectPtr) const;
template void CombatBehaviorEventSink<CombatBehaviorContextGrenade, CombatSuppressiveFireRequest>::EvalBehaviorFunction(CombatPtr const &, CombatSuppressiveFireRequest &);
template void CombatBehaviorContext<CombatBehaviorContextGrenade>::Exit();
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorContext<CombatBehaviorContextGrenade>::Fail();
template CombatStaticBlackboardMemberBase const * CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade, CombatBehaviorContextBase>>::FindMember(BSFixedString const &) const;
template bool BSTHashMapBase<BSTHashMapTraits<CombatBlackboardMemberBase const *, unsigned int, BSTDefaultScatterTable<CombatBlackboardMemberBase const *, unsigned int>>>::GetAt(CombatBlackboardMemberBase const *const &, unsigned int &) const;
template BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage> const *, unsigned int, CombatBlackboardMemberBase const *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(CombatBlackboardMemberBase const *const &, unsigned int &) const;
template char * CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade, CombatBehaviorContextBase>::GetBuffer() const;
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>>>>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::GetClassType();
template unsigned int CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade, CombatBehaviorContextBase>::GetMemberSize();
template BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage> *);
template unsigned int CombatBehaviorContext<CombatBehaviorContextGrenade>::GetObjectExtraSize();
template unsigned int CombatBlackboardMember<CombatBlackboardMemberBase, AITimeStamp>::GetObjectSize() const;
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>>>>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::GetType() const;
template unsigned int BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>::Hash(CombatBlackboardMemberBase const *const &) const;
template BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage> *);
template void CombatBehaviorContext<CombatBehaviorContextGrenade>::LoadGame(BGSLoadFormBuffer *);
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBlackboardMember<CombatBlackboardMemberBase, AITimeStamp>::LoadObject(BGSLoadGameBuffer *, void *) const;
template void CombatBlackboardMember<CombatBlackboardMemberBase, AITimeStamp>::MergeObjects(void *, void const *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, CombatBlackboardFlag const *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, CombatBlackboardMemberBase const *const &);
template unsigned int CombatEventT<CombatSuppressiveFireRequest>::QEventID();
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade, CombatBehaviorContextBase>> & BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade, CombatBehaviorContextBase>>>::QInstance();
template CombatBlackboardManager & BSTSingletonImplicit<CombatBlackboardManager>::QInstance();
template CombatDialogueManager & BSTSingletonSDM<CombatDialogueManager, BSTSingletonSDMOpStaticBuffer>::QInstance();
template CombatDialogueManager & BSTSingletonSDMBase<BSTSDMTraits<CombatDialogueManager, BSTSingletonSDMOpStaticBuffer<CombatDialogueManager>>>::QInstance();
template CombatDialogueManager *& BSTSingletonSDMBase<BSTSDMTraits<CombatDialogueManager, BSTSingletonSDMOpStaticBuffer<CombatDialogueManager>>>::QInstancePtr();
template unsigned int const & BSTScatterTableDefaultKVStorage<unsigned int, CombatBlackboardFlag const *>::QKey() const;
template CombatBlackboardMemberBase const *const & BSTScatterTableDefaultKVStorage<CombatBlackboardMemberBase const *, unsigned int>::QKey() const;
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, CombatBlackboardMemberBase const *>::QKey() const;
template unsigned int const & BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage>::QKey() const;
template CombatBlackboardMemberBase const *const & BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage>::QKey() const;
template CombatStaticBlackboardMemberBase const * CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade, CombatBehaviorContextBase>>::QMember(unsigned int) const;
template unsigned int CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade, CombatBehaviorContextBase>>::QMemberCount() const;
template unsigned int CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade, CombatBehaviorContextBase>>::QMemberSize() const;
template BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template CombatBlackboardFlag const *const & BSTScatterTableDefaultKVStorage<unsigned int, CombatBlackboardFlag const *>::QValue() const;
template unsigned int const & BSTScatterTableDefaultKVStorage<CombatBlackboardMemberBase const *, unsigned int>::QValue() const;
template CombatBlackboardMemberBase const *const & BSTScatterTableDefaultKVStorage<BSFixedString, CombatBlackboardMemberBase const *>::QValue() const;
template CombatBlackboardFlag const *const & BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, BSTScatterTableDefaultKVStorage>::QValue() const;
template unsigned int const & BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage>::QValue() const;
template CombatBlackboardMemberBase const *const & BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void NiPointer<CombatProjectileAimController>::Release(CombatProjectileAimController *);
template void CombatBehaviorContext<CombatBehaviorContextGrenade>::SaveGame(BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade, CombatBehaviorContextBase>>::SaveGame(BGSSaveGameBuffer *) const;
template void CombatBlackboardMember<CombatBlackboardMemberBase, AITimeStamp>::SaveObject(BGSSaveGameBuffer *, void *) const;
template bool BSTHashMapBase<BSTHashMapTraits<CombatBlackboardMemberBase const *, unsigned int, BSTDefaultScatterTable<CombatBlackboardMemberBase const *, unsigned int>>>::SetAt(CombatBlackboardMemberBase const *const &, unsigned int const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(CombatBlackboardMemberBase const *const &, unsigned int const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<CombatBlackboardMemberBase const *, unsigned int>::SetValue(unsigned int const &);
template void BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, BSTScatterTableDefaultKVStorage>::SetValue(unsigned int const &);
template void CombatBehaviorContext<CombatBehaviorContextGrenade>::Update();
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::UpdateContext(CombatBehaviorThread *, CombatBehaviorContextBase *) const;
template bool CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>>>>>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::Validate(CombatBehaviorTreeNode const *) const;

#ifdef BETAVERSION
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorEquipContext>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorEquipContext>();
template BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>>>::BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>>>();
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>>::CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>>();
template BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>>>::~BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>>>();
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>>::~CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>>();
template unsigned int CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>::GetMemberSize();
template unsigned int CombatBehaviorContext<CombatBehaviorEquipContext>::GetObjectExtraSize();
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>> & BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>>>::QInstance();
template unsigned int CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>>::QMemberSize() const;
#endif
