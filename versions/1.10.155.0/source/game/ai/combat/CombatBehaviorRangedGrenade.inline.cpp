// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorRangedGrenade.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatSuppressiveFireRequest;
class __declspec(dllexport) CombatAimController;
class __declspec(dllexport) AITimeStamp;
class __declspec(dllexport) CombatBehaviorAccessors;
class __declspec(dllexport) CombatController;
class __declspec(dllexport) BGSExplosion;
class __declspec(dllexport) ActorState;
class __declspec(dllexport) CombatBlackboard;
class __declspec(dllexport) CombatGroup;
class __declspec(dllexport) CombatInventory;
class __declspec(dllexport) CombatBehaviorContextGrenade;
class __declspec(dllexport) CombatInventoryItemSlot;
class __declspec(dllexport) CombatProjectileAimController;
class __declspec(dllexport) CombatInventoryItem;
class __declspec(dllexport) AITimer;
class __declspec(dllexport) CombatState;
class __declspec(dllexport) CombatRange;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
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
#include "game/ai/actorstate.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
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
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatdelegate.h"
#include "game/ai/combat/combatdialoguemanager.h"
#include "game/ai/combat/combatevent.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatinventory.h"
#include "game/ai/combat/combatinventoryitem.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatptr.h"
#include "game/ai/combat/combatstate.h"
#include "game/ai/combat/combattacticalutilities.h"
#include "game/ai/combat/combatthreatmap.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/objects/bgsexplosion.h"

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

template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>>, float>;
template struct EmitConversion<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>, float>;
template struct EmitConversion<CombatPtr, CombatBehaviorContextGrenade *>;
template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>, bool>;
template struct EmitConversion<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>, bool>;
template unsigned int BSTArray<BSTTuple<float, CombatController *>, BSTArrayHeapAllocator>::Add<float, CombatController *>(float, CombatController *);
template unsigned int BSTArray<BSTTuple<NiPointer<Actor>, NiPoint3>, BSScrapArrayAllocator>::Add<Actor *, NiPoint3>(Actor *, NiPoint3);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddConditionalSelectorNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>(char const *, CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddRandomNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextGrenade>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextGrenade, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>> const &);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorGrenadeFlushTarget>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorGrenadeThrow>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorGrenadeThrowAtGroup>();
template unsigned int BSCRC32::CRC<CombatBlackboardMemberBase const *>(CombatBlackboardMemberBase const *const &, unsigned int);
template unsigned int BSCRC32::CRC<CombatBlackboardMemberBase const *>(CombatBlackboardMemberBase const *const &, unsigned int, BSIntToType<8>);
template void BSTArray<BSTTuple<float, CombatController *>, BSTArrayHeapAllocator>::ConstructItems<float, CombatController *>(unsigned int, unsigned int, float, CombatController *);
template void BSTArray<BSTTuple<NiPointer<Actor>, NiPoint3>, BSScrapArrayAllocator>::ConstructItems<Actor *, NiPoint3>(unsigned int, unsigned int, Actor *, NiPoint3);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>>>>>(CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>>>> const &, bool);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>(CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>> const &, bool);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateContext<CombatBehaviorContextGrenade, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>> const &);
template CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>>>> CombatBehaviorTree::CreateExpression<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>>>(bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>> const &);
template CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>> CombatBehaviorTree::CreateExpression<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>(bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>> CombatBehaviorTree::CreateExpression<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>(float (CombatBehaviorContextGrenade::*)() const);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>> CombatBehaviorTree::CreateExpression<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>(NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorGrenadeFlushTarget>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorGrenadeThrow>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorGrenadeThrowAtGroup>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorContextGrenade>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorGrenadeFlushTarget>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorGrenadeThrow>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorGrenadeThrowAtGroup>();
template bool BSTScatterTableKernel<BSTScatterTableTraits<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<unsigned int>(BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, CombatBlackboardMemberBase const *const &, unsigned int &) const;
template CombatBehaviorContextGrenade * CombatBehaviorController::GetClass<CombatBehaviorContextGrenade>();
template CombatBehaviorEquipContext * CombatBehaviorController::GetClass<CombatBehaviorEquipContext>();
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
template AITimeStamp CombatBlackboard::GetValue<AITimeStamp>(CombatBlackboardKey<AITimeStamp> const &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatBlackboardFlag const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, CombatBlackboardFlag const *const &)>(void (&)(unsigned int const &, CombatBlackboardFlag const *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBlackboardMemberBase const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, CombatBlackboardMemberBase const *const &)>(void (&)(BSFixedString const &, CombatBlackboardMemberBase const *const &), bool);
template void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load<CombatProjectileAimController>(BGSLoadGameBuffer *, NiPointer<CombatProjectileAimController> &);
template void CombatBlackboardUtilities::LoadObject<AITimeStamp>(BGSLoadGameBuffer *, AITimeStamp &);
template bool CombatBlackboardUtilities::MergeObjects<AITimeStamp>(AITimeStamp &, AITimeStamp const &);
template void CombatEventSource::Register<CombatSuppressiveFireRequest>(CombatDelegate<void (CombatSuppressiveFireRequest &)> const &);
template void CombatBlackboardUtilities::SaveObject<AITimeStamp>(BGSSaveGameBuffer *, AITimeStamp &);
template void CombatBlackboard::Set<AITimeStamp>(CombatBlackboardKey<AITimeStamp> const &, AITimeStamp const &);
template void CombatBlackboard::Set<AITimeStamp, float>(CombatBlackboardKey<AITimeStamp> const &, float const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, CombatBlackboardMemberBase const *const &, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(CombatBlackboardMemberBase const *const &, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template void CombatEventSource::Unregister<CombatSuppressiveFireRequest>(CombatPtr const &);
template BSScrapArray<BSTTuple<NiPointer<Actor>, NiPoint3>>::BSScrapArray(unsigned int);
template BSTArray<BSTTuple<NiPointer<Actor>, NiPoint3>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArrayConstIterator<BSTTuple<NiPointer<Actor>, NiPoint3>>::BSTArrayConstIterator(BSTTuple<NiPointer<Actor>, NiPoint3> const *);
template BSTArrayIterator<BSTTuple<NiPointer<Actor>, NiPoint3>>::BSTArrayIterator(BSTTuple<NiPointer<Actor>, NiPoint3> *);
template BSTDefaultScatterTable<unsigned int, CombatBlackboardFlag const *>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<BSFixedString, CombatBlackboardMemberBase const *>::BSTDefaultScatterTable();
template BSTHashMap<unsigned int, CombatBlackboardFlag const *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<BSFixedString, CombatBlackboardMemberBase const *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatBlackboardFlag const *, BSTDefaultScatterTable<unsigned int, CombatBlackboardFlag const *>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, CombatBlackboardMemberBase const *, BSTDefaultScatterTable<BSFixedString, CombatBlackboardMemberBase const *>>>::BSTHashMapBase();
template BSTScatterTable<unsigned int, CombatBlackboardFlag const *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<BSFixedString, CombatBlackboardMemberBase const *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatBlackboardFlag const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBlackboardMemberBase const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<CombatBlackboardMemberBase const *, unsigned int>::BSTScatterTableDefaultKVStorage(CombatBlackboardMemberBase const *const &, unsigned int const &);
template BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, CombatBlackboardMemberBase const *const &, unsigned int const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatBlackboardFlag const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBlackboardMemberBase const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade, CombatBehaviorContextBase>>>::BSTSingletonImplicit();
template BSTSingletonImplicit<CombatBlackboardManager>::BSTSingletonImplicit();
template BSTTuple<float, CombatController *>::BSTTuple(float const &, CombatController *const &);
template BSTTuple<NiPointer<Actor>, NiPoint3>::BSTTuple(NiPointer<Actor> const &, NiPoint3 const &);
template CombatBehaviorContext<CombatBehaviorContextGrenade>::CombatBehaviorContext();
template CombatBehaviorEventSink<CombatBehaviorContextGrenade, CombatSuppressiveFireRequest>::CombatBehaviorEventSink();
template CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>>>>::CombatBehaviorExpression(CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>>> const &);
template CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>::CombatBehaviorExpression(CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>>::CombatBehaviorExpression(CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>::CombatBehaviorExpression(CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const> const &);
template CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>>>::CombatBehaviorFunc1(bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>> const &);
template CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>::CombatBehaviorFunc1(bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker const &);
template CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>::CombatBehaviorMemberFunc(float (CombatBehaviorContextGrenade::*)() const);
template CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>::CombatBehaviorMemberFunc(NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const);
template CombatBehaviorStaticBlackboard<CombatBehaviorContextGrenade, CombatBehaviorContextBase>::CombatBehaviorStaticBlackboard();
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>>>>>::CombatBehaviorTreeConditionalNode(CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>>>> const &, bool);
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>::CombatBehaviorTreeConditionalNode(CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>> const &, bool);
template CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextGrenade, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>::CombatBehaviorTreeCreateContextNode1(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>> const &);
template CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::CombatBehaviorTreeCreateContextNode();
template CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeFlushTarget>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrow>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrowAtGroup>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::CombatBehaviorTreeNodeObjectBase();
template CombatBlackboardKey<AITimeStamp>::CombatBlackboardKey(char const *);
template CombatBlackboardMember<CombatBlackboardMemberBase, AITimeStamp>::CombatBlackboardMember(char const *);
template CombatDelegate<void (CombatSuppressiveFireRequest &)>::CombatDelegate(CombatBehaviorThread *, void const *, void (*)(CombatPtr const &, CombatSuppressiveFireRequest &));
template CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade, CombatBehaviorContextBase>>::CombatStaticBlackboard();
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade, CombatBehaviorContextBase>>::CombatStaticBlackboardMemberArray();
template NiPointer<CombatProjectileAimController>::NiPointer();
template BSTArray<BSTTuple<NiPointer<Actor>, NiPoint3>, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTTuple<NiPointer<Actor>, NiPoint3>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTTuple<NiPointer<Actor>, NiPoint3>>::~BSTArrayIterator();
template BSTDefaultScatterTable<unsigned int, CombatBlackboardFlag const *>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<BSFixedString, CombatBlackboardMemberBase const *>::~BSTDefaultScatterTable();
template BSTHashMap<unsigned int, CombatBlackboardFlag const *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<BSFixedString, CombatBlackboardMemberBase const *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, CombatBlackboardFlag const *, BSTDefaultScatterTable<unsigned int, CombatBlackboardFlag const *>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, CombatBlackboardMemberBase const *, BSTDefaultScatterTable<BSFixedString, CombatBlackboardMemberBase const *>>>::~BSTHashMapBase();
template BSTScatterTable<unsigned int, CombatBlackboardFlag const *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<BSFixedString, CombatBlackboardMemberBase const *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, CombatBlackboardFlag const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, CombatBlackboardMemberBase const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<BSFixedString, CombatBlackboardMemberBase const *>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatBlackboardFlag const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBlackboardMemberBase const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade, CombatBehaviorContextBase>>>::~BSTSingletonImplicit();
template BSTSingletonImplicit<CombatBlackboardManager>::~BSTSingletonImplicit();
template BSTTuple<NiPointer<Actor>, NiPoint3>::~BSTTuple();
template CombatBehaviorContext<CombatBehaviorContextGrenade>::~CombatBehaviorContext();
template CombatBehaviorEventSink<CombatBehaviorContextGrenade, CombatSuppressiveFireRequest>::~CombatBehaviorEventSink();
template CombatBehaviorStaticBlackboard<CombatBehaviorContextGrenade, CombatBehaviorContextBase>::~CombatBehaviorStaticBlackboard();
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>>>>>::~CombatBehaviorTreeConditionalNode();
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>::~CombatBehaviorTreeConditionalNode();
template CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextGrenade, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>::~CombatBehaviorTreeCreateContextNode1();
template CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::~CombatBehaviorTreeCreateContextNode();
template CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeFlushTarget>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrow>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrowAtGroup>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::~CombatBehaviorTreeNodeObjectBase();
template CombatBlackboardKey<AITimeStamp>::~CombatBlackboardKey();
template CombatBlackboardMember<CombatBlackboardMemberBase, AITimeStamp>::~CombatBlackboardMember();
template CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade, CombatBehaviorContextBase>>::~CombatStaticBlackboard();
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade, CombatBehaviorContextBase>>::~CombatStaticBlackboardMemberArray();
template NiPointer<CombatProjectileAimController>::~NiPointer();
template NiPointer<CombatProjectileAimController> & NiPointer<CombatProjectileAimController>::operator=(CombatProjectileAimController *);
template void BSTScatterTableKernel<BSTScatterTableTraits<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(unsigned int const &);
template bool BSTArrayConstIterator<BSTTuple<NiPointer<Actor>, NiPoint3>>::operator!=(BSTArrayConstIterator<BSTTuple<NiPointer<Actor>, NiPoint3>> const &) const;
template struct EmitConversion<CombatHandlePtrProxy<Actor>, Actor *>;
template struct EmitConversion<NiPointer<CombatInventoryItem>, CombatInventoryItem *>;
template struct EmitConversion<NiPointer<CombatProjectileAimController>, CombatProjectileAimController *>;
template CombatProjectileAimController * NiPointer<CombatProjectileAimController>::operator->() const;
template CombatSuppressiveFireBehavior * NiPointer<CombatSuppressiveFireBehavior>::operator->() const;
template BSTTuple<NiPointer<Actor>, NiPoint3> & BSTArrayIterator<BSTTuple<NiPointer<Actor>, NiPoint3>>::operator*() const;
template BSTArrayIterator<BSTTuple<NiPointer<Actor>, NiPoint3>> & BSTArrayIterator<BSTTuple<NiPointer<Actor>, NiPoint3>>::operator++();
template void CombatBehaviorContext<CombatBehaviorContextGrenade>::Abort();
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::Abort(CombatBehaviorThread *) const;
template CombatProjectileAimController * NiPointer<CombatProjectileAimController>::Acquire(CombatProjectileAimController *);
template unsigned int BSTArray<BSTTuple<float, CombatController *>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<NiPointer<Actor>, NiPoint3>, BSScrapArrayAllocator>::AddUninitialized();
template BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade, CombatBehaviorContextBase>::AllocateBuffer(unsigned int);
template void BSTArray<BSTTuple<NiPointer<Actor>, NiPoint3>, BSScrapArrayAllocator>::Clear(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, CombatBlackboardMemberBase const *const &, unsigned int const &);
template void CombatBlackboardMember<CombatBlackboardMemberBase, AITimeStamp>::CreateObject(void *, void *) const;
template void CombatBlackboardMember<CombatBlackboardMemberBase, AITimeStamp>::CreateObject(void *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, ::BSTScatterTableDefaultKVStorage> *) const;
template void CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade, CombatBehaviorContextBase>::DeallocateBuffer(unsigned int);
template void CombatBlackboardMember<CombatBlackboardMemberBase, AITimeStamp>::DestroyObject(void *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatBlackboardFlag const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBlackboardMemberBase const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSTTuple<NiPointer<Actor>, NiPoint3>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void CombatBehaviorContext<CombatBehaviorContextGrenade>::Enter();
template void CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>>>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextGrenade, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::Enter(CombatBehaviorThread *) const;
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
template BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, CombatBlackboardMemberBase const *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(CombatBlackboardMemberBase const *const &, unsigned int &) const;
template char * CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade, CombatBehaviorContextBase>::GetBuffer() const;
template CombatBehaviorContextGrenade * CombatBehaviorContext<CombatBehaviorContextGrenade>::GetClass(CombatBehaviorThread *);
template CombatBehaviorEquipContext * CombatBehaviorContext<CombatBehaviorEquipContext>::GetClass(CombatBehaviorThread *);
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>>>>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::GetClassType();
template CombatBehaviorContextGrenade * CombatBehaviorContext<CombatBehaviorContextGrenade>::GetContext();
template CombatBehaviorContextGrenade * CombatBehaviorContextChild<CombatBehaviorContextGrenade, CombatBehaviorAction>::GetContext() const;
template unsigned int CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade, CombatBehaviorContextBase>::GetMemberSize();
template BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template unsigned int CombatBehaviorContext<CombatBehaviorContextGrenade>::GetObjectExtraSize();
template unsigned int CombatBlackboardMember<CombatBlackboardMemberBase, AITimeStamp>::GetObjectSize() const;
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>>>>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::GetType() const;
template unsigned int BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>::Hash(CombatBlackboardMemberBase const *const &) const;
template BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template bool BSTArray<BSTTuple<NiPointer<Actor>, NiPoint3>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template void CombatBehaviorContext<CombatBehaviorContextGrenade>::LoadGame(BGSLoadFormBuffer *);
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBlackboardMember<CombatBlackboardMemberBase, AITimeStamp>::LoadObject(BGSLoadGameBuffer *, void *) const;
template void CombatBlackboardMember<CombatBlackboardMemberBase, AITimeStamp>::MergeObjects(void *, void const *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatBlackboardFlag const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, CombatBlackboardFlag const *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBlackboardMemberBase const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, CombatBlackboardMemberBase const *const &);
template struct Emit<const NiPointer<CombatProjectileAimController> & (CombatBehaviorContextGrenade::*)() const, &CombatBehaviorContextGrenade::QAimController>;
template struct Emit<const NiPointer<CombatInventoryItem> & (CombatBehaviorEquipContext::*)() const, &CombatBehaviorEquipContext::QEquippedItem>;
template unsigned int CombatEventT<CombatSuppressiveFireRequest>::QEventID();
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade, CombatBehaviorContextBase>> & BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade, CombatBehaviorContextBase>>>::QInstance();
template CombatBlackboardManager & BSTSingletonImplicit<CombatBlackboardManager>::QInstance();
template CombatDialogueManager & BSTSingletonSDM<CombatDialogueManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template CombatDialogueManager & BSTSingletonSDMBase<BSTSDMTraits<CombatDialogueManager, BSTSingletonSDMOpStaticBuffer<CombatDialogueManager>>>::QInstance();
template CombatDialogueManager *& BSTSingletonSDMBase<BSTSDMTraits<CombatDialogueManager, BSTSingletonSDMOpStaticBuffer<CombatDialogueManager>>>::QInstancePtr();
template unsigned int const & BSTScatterTableDefaultKVStorage<unsigned int, CombatBlackboardFlag const *>::QKey() const;
template CombatBlackboardMemberBase const *const & BSTScatterTableDefaultKVStorage<CombatBlackboardMemberBase const *, unsigned int>::QKey() const;
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, CombatBlackboardMemberBase const *>::QKey() const;
template unsigned int const & BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template CombatBlackboardMemberBase const *const & BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template CombatStaticBlackboardMemberBase const * CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade, CombatBehaviorContextBase>>::QMember(unsigned int) const;
template unsigned int CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade, CombatBehaviorContextBase>>::QMemberCount() const;
template unsigned int CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade, CombatBehaviorContextBase>>::QMemberSize() const;
template BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, CombatBlackboardFlag const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, CombatBlackboardMemberBase const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template CombatBlackboardFlag const *const & BSTScatterTableDefaultKVStorage<unsigned int, CombatBlackboardFlag const *>::QValue() const;
template unsigned int const & BSTScatterTableDefaultKVStorage<CombatBlackboardMemberBase const *, unsigned int>::QValue() const;
template CombatBlackboardMemberBase const *const & BSTScatterTableDefaultKVStorage<BSFixedString, CombatBlackboardMemberBase const *>::QValue() const;
template CombatBlackboardFlag const *const & BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template unsigned int const & BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template CombatBlackboardMemberBase const *const & BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void NiPointer<CombatProjectileAimController>::Release(CombatProjectileAimController *);
template void CombatBehaviorContext<CombatBehaviorContextGrenade>::SaveGame(BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade, CombatBehaviorContextBase>>::SaveGame(BGSSaveGameBuffer *) const;
template void CombatBlackboardMember<CombatBlackboardMemberBase, AITimeStamp>::SaveObject(BGSSaveGameBuffer *, void *) const;
template bool BSTHashMapBase<BSTHashMapTraits<CombatBlackboardMemberBase const *, unsigned int, BSTDefaultScatterTable<CombatBlackboardMemberBase const *, unsigned int>>>::SetAt(CombatBlackboardMemberBase const *const &, unsigned int const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(CombatBlackboardMemberBase const *const &, unsigned int const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<CombatBlackboardMemberBase const *, unsigned int>::SetValue(unsigned int const &);
template void BSTScatterTableEntry<CombatBlackboardMemberBase const *, unsigned int, ::BSTScatterTableDefaultKVStorage>::SetValue(unsigned int const &);
template void CombatBehaviorContext<CombatBehaviorContextGrenade>::Update();
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::UpdateContext(CombatBehaviorThread *, CombatBehaviorContextBase *) const;
template bool CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGrenade, float (CombatBehaviorContextGrenade::*)() const>>>>>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::Validate(CombatBehaviorTreeNode const *) const;
template BSTArrayIterator<BSTTuple<NiPointer<Actor>, NiPoint3>> BSTArray<BSTTuple<NiPointer<Actor>, NiPoint3>, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BSTTuple<NiPointer<Actor>, NiPoint3>> BSTArray<BSTTuple<NiPointer<Actor>, NiPoint3>, BSScrapArrayAllocator>::end();

#ifdef BETAVERSION
template void CombatBlackboardUtilities::DisplayDebugText<AITimeStamp>(CombatDebugText const &, AITimeStamp const &);
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorEquipContext>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorEquipContext>();
template BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>>>::BSTSingletonImplicit();
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>>::CombatStaticBlackboardMemberArray();
template BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>>>::~BSTSingletonImplicit();
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>>::~CombatStaticBlackboardMemberArray();
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template void CombatBlackboardMember<CombatBlackboardMemberBase, AITimeStamp>::DisplayDebugText(CombatDebugText const &, void *) const;
template unsigned int CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>::GetMemberSize();
template unsigned int CombatBehaviorContext<CombatBehaviorEquipContext>::GetObjectExtraSize();
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>> & BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>>>::QInstance();
template unsigned int CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase>>::QMemberSize() const;
template struct Emit<AITimeStamp (CombatState::*)() const, &CombatState::QTargetLastSeenTimeStamp>;
template struct Emit<bool (CombatState::*)() const, &CombatState::QTargetObstructed>;
#endif
