// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorChargingMovement.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) AITimer;
struct __declspec(dllexport) BSFastNavmeshEdgeHandle;
struct __declspec(dllexport) CombatAutoSwapSpinlocks;
class __declspec(dllexport) CombatBehaviorRepeat;
class __declspec(dllexport) CombatBehaviorSequence;
class __declspec(dllexport) CombatBehaviorTreeWrapperNode;
class __declspec(dllexport) CombatDelegateBase;
class __declspec(dllexport) CombatObjectBase;
struct __declspec(dllexport) BSFastNavmeshTriHandle;
class __declspec(dllexport) CombatPtr;
class __declspec(dllexport) CombatBehavior;
class __declspec(dllexport) CombatBehaviorStack;
class __declspec(dllexport) CombatUtilities;
class __declspec(dllexport) CombatBehaviorThread;
class __declspec(dllexport) CombatBehaviorAccessors;
class __declspec(dllexport) CombatEvent;
class __declspec(dllexport) CombatBehaviorTreeCreateContextNodeBase;
class __declspec(dllexport) BGSLoadedReferenceCollection;
class __declspec(dllexport) BSSpinLock;
class __declspec(dllexport) CombatActorHitEvent;
class __declspec(dllexport) CombatMeleeAttackEvent;
class __declspec(dllexport) CombatBehaviorTreeNode;
class __declspec(dllexport) IMovementQueryStaticAvoider;
class __declspec(dllexport) CombatController;
class __declspec(dllexport) MovementErrorTracker;
class __declspec(dllexport) CombatBlackboard;
class __declspec(dllexport) CombatBlackboardFlag;
class __declspec(dllexport) CombatTargetSelector;
namespace CombatMathUtilities { class __declspec(dllexport) GenericShape; }
namespace CombatMathUtilities { class __declspec(dllexport) Shape; }
class __declspec(dllexport) CombatEventSource;
class __declspec(dllexport) CombatInventory;
class __declspec(dllexport) CombatMovementRequest;
class __declspec(dllexport) CombatState;
class __declspec(dllexport) CombatAimController;

#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bststatichashmap.h"
#include "bscore/bsttuple.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bspathingnode.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/imovementstaticavoider.h"
#include "bspathfinding/movementerror.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatbehaviorexpression.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviormovementrequest.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreenode.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatdelegate.h"
#include "game/ai/combat/combatevent.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatinventory.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatptr.h"
#include "game/ai/combat/combatstate.h"
#include "game/ai/combat/combattargetselector.h"
#include "game/ai/combat/combatthreatmap.h"
#include "game/ai/combat/combatutilities.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/world/bgsloadedreferencecollection.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>::operator float() const;
template CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>>::operator float() const;
template CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>::operator float() const;
template CombatBehaviorFunc<float (*)()>::operator float() const;
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNode<int>(char const *, int const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNodeF<CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>(char const *, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorFallbackSelector<NextChildSelector>>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorForceFail>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorIdle>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorIdle, float>(float const &);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorRepeat>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorSequence>();
template CombatUtilities::CheckDistanceProxy CombatUtilities::CheckDistance<Actor *, NiPoint3>(Actor *const &, NiPoint3 const &);
template CombatUtilities::CheckDistanceProxy CombatUtilities::CheckDistance<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>, CombatHandlePtr<Actor>>(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>> const &, CombatHandlePtr<Actor> const &);
template CombatUtilities::CheckDistanceProxy CombatUtilities::CheckDistance<CombatHandlePtr<Actor>, CombatHandlePtr<Actor>>(CombatHandlePtr<Actor> const &, CombatHandlePtr<Actor> const &);
template CombatUtilities::CheckDistanceProxy CombatUtilities::CheckDistance<CombatHandlePtr<Actor>, NiPoint3>(CombatHandlePtr<Actor> const &, NiPoint3 const &);
template CombatUtilities::CheckDistanceProxy CombatUtilities::CheckDistance<NiPoint3, NiPoint3>(NiPoint3 const &, NiPoint3 const &);
template CombatUtilities::CheckDistanceProxy CombatUtilities::CheckDistance<NiPoint3A, NiPoint3A>(NiPoint3A const &, NiPoint3A const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template void BSTArray<BSTTuple<float, BSTTuple<unsigned int, bool>>, BSScrapArrayAllocator>::ConstructItems<BSTTuple<float, BSTTuple<unsigned int, bool>> const &>(unsigned int, unsigned int, BSTTuple<float, BSTTuple<unsigned int, bool>> const &);
template void BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<48>>::ConstructItems<CombatDelegateBase const &>(unsigned int, unsigned int, CombatDelegateBase const &);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>>>>>(CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>>>> const &, bool);
template CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>> CombatBehaviorTree::CreateExpression<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>(float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker const &);
template CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>> CombatBehaviorTree::CreateExpression<float (*)()>(float (*)());
template CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>>>> CombatBehaviorTree::CreateExpression<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>>>(bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>> const &);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorChildSelector<RandomChanceChildSelector>>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>(float const &);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorForceFail>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorIdle, float>(float const &);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorRepeat>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorSequence>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorChildSelector<RandomChanceChildSelector>>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorDynamicSelector<ConditionalChildSelector>>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorFallbackSelector<NextChildSelector>>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorForceFail>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorIdle>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorRepeat>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorSequence>();
template unsigned int Find<BSFastNavmeshEdgeHandle, ArrayEqualFunctor<BSFastNavmeshEdgeHandle, BSFastNavmeshEdgeHandle>, BSTArrayHeapAllocator, BSFastNavmeshEdgeHandle>(BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> const &, BSFastNavmeshEdgeHandle const &, unsigned int, ArrayEqualFunctor<BSFastNavmeshEdgeHandle, BSFastNavmeshEdgeHandle> const &);
template unsigned int FindFirstGreaterEqualSorted<BSTTuple<float, BSTTuple<unsigned int, bool>>, TupleUtils::FirstObjectSortingFunctor<float, BSTTuple<unsigned int, bool>>, BSScrapArrayAllocator, BSTTuple<float, BSTTuple<unsigned int, bool>>>(BSTArray<BSTTuple<float, BSTTuple<unsigned int, bool>>, BSScrapArrayAllocator> const &, BSTTuple<float, BSTTuple<unsigned int, bool>> const &, TupleUtils::FirstObjectSortingFunctor<float, BSTTuple<unsigned int, bool>> const &);
template unsigned int FindFirstGreaterEqualSorted<BSTTuple<float, BSTTuple<unsigned int, bool>>, TupleUtils::FirstObjectSortingFunctor<float, BSTTuple<unsigned int, bool>>, BSScrapArrayAllocator, BSTTuple<float, BSTTuple<unsigned int, bool>>>(BSTArray<BSTTuple<float, BSTTuple<unsigned int, bool>>, BSScrapArrayAllocator> const &, BSTTuple<float, BSTTuple<unsigned int, bool>> const &, TupleUtils::FirstObjectSortingFunctor<float, BSTTuple<unsigned int, bool>> const &, bool &);
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTTuple<unsigned char, bool>, BSTDefaultScatterTable<unsigned int, BSTTuple<unsigned char, bool>>>>::ForEach<BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTTuple<unsigned char, bool>, BSTDefaultScatterTable<unsigned int, BSTTuple<unsigned char, bool>>>>::CopyKV<BSTHashMapTraits<unsigned int, BSTTuple<unsigned char, bool>, BSTDefaultScatterTable<unsigned int, BSTTuple<unsigned char, bool>>>>>(BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTTuple<unsigned char, bool>, BSTDefaultScatterTable<unsigned int, BSTTuple<unsigned char, bool>>>>::CopyKV<BSTHashMapTraits<unsigned int, BSTTuple<unsigned char, bool>, BSTDefaultScatterTable<unsigned int, BSTTuple<unsigned char, bool>>>> const &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ForEachImpl<BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTTuple<unsigned char, bool>, BSTDefaultScatterTable<unsigned int, BSTTuple<unsigned char, bool>>>>::CopyKV<BSTHashMapTraits<unsigned int, BSTTuple<unsigned char, bool>, BSTDefaultScatterTable<unsigned int, BSTTuple<unsigned char, bool>>>>>(BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTTuple<unsigned char, bool>, BSTDefaultScatterTable<unsigned int, BSTTuple<unsigned char, bool>>>>::CopyKV<BSTHashMapTraits<unsigned int, BSTTuple<unsigned char, bool>, BSTDefaultScatterTable<unsigned int, BSTTuple<unsigned char, bool>>>> const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTSmallArray<CombatDelegateBase, 2> *>(BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, BSTSmallArray<CombatDelegateBase, 2> *&) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTTuple<unsigned char, bool>>(BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, BSTTuple<unsigned char, bool> &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &) const;
template unsigned int CombatEventUtilities::GetEventID<CombatActorHitEvent const>();
template unsigned int CombatEventUtilities::GetEventID<CombatMeleeAttackEvent const>();
template unsigned int CombatEventUtilities::GetEventID<CombatNonSupportContactEvent const>();
template CombatBehaviorChildSelector<RandomChanceChildSelector> * CombatBehaviorStack::GetObjectA<CombatBehaviorChildSelector<RandomChanceChildSelector>>(unsigned int) const;
template CombatBehaviorDynamicSelector<ConditionalChildSelector> * CombatBehaviorStack::GetObjectA<CombatBehaviorDynamicSelector<ConditionalChildSelector>>(unsigned int) const;
template CombatBehaviorFallbackSelector<NextChildSelector> * CombatBehaviorStack::GetObjectA<CombatBehaviorFallbackSelector<NextChildSelector>>(unsigned int) const;
template CombatBehaviorForceFail * CombatBehaviorStack::GetObjectA<CombatBehaviorForceFail>(unsigned int) const;
template CombatBehaviorIdle * CombatBehaviorStack::GetObjectA<CombatBehaviorIdle>(unsigned int) const;
template CombatBehaviorRepeat * CombatBehaviorStack::GetObjectA<CombatBehaviorRepeat>(unsigned int) const;
template CombatBehaviorSequence * CombatBehaviorStack::GetObjectA<CombatBehaviorSequence>(unsigned int) const;
template CombatBehaviorThread::ObjectPtr * CombatBehaviorStack::GetObjectA<CombatBehaviorThread::ObjectPtr>(unsigned int) const;
template CombatBehaviorThread::ObjectPtr * CombatBehaviorStack::ObjectPtr::GetObjectA<CombatBehaviorThread::ObjectPtr>() const;
template void * CombatBehaviorStack::GetObjectA<void>(unsigned int) const;
template void * CombatBehaviorThread::ObjectPtr::GetObjectA<void>() const;
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorChildSelector<RandomChanceChildSelector>>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorChildSelector<RandomChanceChildSelector>>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorDynamicSelector<ConditionalChildSelector>>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorDynamicSelector<ConditionalChildSelector>>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorFallbackSelector<NextChildSelector>>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorFallbackSelector<NextChildSelector>>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorForceFail>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorForceFail>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorIdle>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorIdle>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorRepeat>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorRepeat>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorSequence>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorSequence>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorThread::ObjectPtr>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorThread::ObjectPtr>();
template bool IsInArray<BSFastNavmeshEdgeHandle, ArrayEqualFunctor<BSFastNavmeshEdgeHandle, BSFastNavmeshEdgeHandle>, BSTArrayHeapAllocator, BSFastNavmeshEdgeHandle>(BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> const &, BSFastNavmeshEdgeHandle const &, ArrayEqualFunctor<BSFastNavmeshEdgeHandle, BSFastNavmeshEdgeHandle> const &);
template bool IsInArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator, BSFastNavmeshEdgeHandle>(BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> const &, BSFastNavmeshEdgeHandle const &);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage>>, 512>>::KillTable<void (unsigned int const &, IBSTCreator<CombatObjectBase> const *const &)>(void (&)(unsigned int const &, IBSTCreator<CombatObjectBase> const *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, BSTTuple<unsigned char, bool> const &)>(void (&)(unsigned int const &, BSTTuple<unsigned char, bool> const &), bool);
template void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load<CombatAimController>(BGSLoadGameBuffer *, NiPointer<CombatAimController> &);
template void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load<CombatDisableAimController>(BGSLoadGameBuffer *, NiPointer<CombatDisableAimController> &);
template void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load<CombatTargetSelectorPreferred>(BGSLoadGameBuffer *, NiPointer<CombatTargetSelectorPreferred> &);
template void CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::LoadPointer<CombatMovementRequest>(BGSLoadGameBuffer *, NiPointer<CombatMovementRequest> &);
template void CombatEventSource::Register<CombatActorHitEvent const>(CombatDelegate<void (CombatActorHitEvent const &)> const &);
template void CombatEventSource::Register<CombatMeleeAttackEvent const>(CombatDelegate<void (CombatMeleeAttackEvent const &)> const &);
template void CombatEventSource::Register<CombatNonSupportContactEvent const>(CombatDelegate<void (CombatNonSupportContactEvent const &)> const &);
template unsigned int RemoveAllEqual<CombatDelegateBase, ArrayEqualFunctor<CombatDelegateBase, CombatPtr>, BSTSmallArrayHeapAllocator<48>, CombatPtr>(BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<48>> &, CombatPtr const &, ArrayEqualFunctor<CombatDelegateBase, CombatPtr> const &);
template unsigned int RemoveAllEqual<CombatDelegateBase, BSTSmallArrayHeapAllocator<48>, CombatPtr>(BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<48>> &, CombatPtr const &);
template void CombatBehaviorStack::RetrieveData<CombatBehaviorThread::ObjectPtr>(CombatBehaviorThread::ObjectPtr &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, BSTSmallArray<CombatDelegateBase, 2> *const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage>>, 512>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage>>, 512>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, IBSTCreator<CombatObjectBase> const *const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage>>, 512>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, BSTTuple<unsigned char, bool> const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(unsigned int const &, BSTSmallArray<CombatDelegateBase, 2> *const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage>>, 512>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage>>, 512>>::NoOpPreviousValueFunctor>(unsigned int const &, IBSTCreator<CombatObjectBase> const *const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage>>, 512>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(unsigned int const &, BSTTuple<unsigned char, bool> const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template unsigned int SortedInsert<BSTTuple<float, BSTTuple<unsigned int, bool>>, TupleUtils::FirstObjectSortingFunctor<float, BSTTuple<unsigned int, bool>>, BSScrapArrayAllocator>(BSTArray<BSTTuple<float, BSTTuple<unsigned int, bool>>, BSScrapArrayAllocator> &, BSTTuple<float, BSTTuple<unsigned int, bool>> const &, TupleUtils::FirstObjectSortingFunctor<float, BSTTuple<unsigned int, bool>> const &);
template void CombatBehaviorStack::StoreData<CombatBehaviorThread::ObjectPtr>(CombatBehaviorThread::ObjectPtr const &);
template void CombatEventSource::Unregister<CombatActorHitEvent const>(CombatPtr const &);
template void CombatEventSource::Unregister<CombatMeleeAttackEvent const>(CombatPtr const &);
template void CombatEventSource::Unregister<CombatNonSupportContactEvent const>(CombatPtr const &);
template BSFastNavmeshEdgeHandle && std::move<BSFastNavmeshEdgeHandle &>(BSFastNavmeshEdgeHandle &);
template BSScrapArray<BSTTuple<float, BSTTuple<unsigned int, bool>>>::BSScrapArray(unsigned int);
template BSTArray<CombatStaticBlackboardMemberBase const *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTTuple<float, BSTTuple<unsigned int, bool>>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<48>>::BSTArray();
template BSTArrayConstIterator<BSFastNavmeshTriLocation>::BSTArrayConstIterator(BSFastNavmeshTriLocation const *);
template BSTArrayConstIterator<CombatDelegateBase>::BSTArrayConstIterator(CombatDelegateBase const *);
template BSTArrayConstIterator<CombatDelegateBase>::BSTArrayConstIterator(BSTArrayConstIterator<CombatDelegateBase> const &);
template BSTArrayConstIterator<CombatMathUtilities::GenericShape>::BSTArrayConstIterator(CombatMathUtilities::GenericShape const *);
template BSTArrayIterator<CombatDelegateBase>::BSTArrayIterator(CombatDelegateBase *);
template BSTArrayIterator<CombatDelegateBase>::BSTArrayIterator(BSTArrayIterator<CombatDelegateBase> const &);
template BSTDefaultScatterTable<unsigned int, BSTTuple<unsigned char, bool>>::BSTDefaultScatterTable(unsigned int);
template BSTDefaultScatterTable<unsigned int, BSTTuple<unsigned char, bool>>::BSTDefaultScatterTable();
template BSTFactoryManager<unsigned int, IBSTCreator<CombatObjectBase>, 512, ::BSTSingletonImplicit>::BSTFactoryManager();
template BSTHashMap<unsigned int, IBSTCreator<CombatObjectBase> const *, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType>::BSTHashMap();
template BSTHashMap<unsigned int, BSTTuple<unsigned char, bool>, ::BSTDefaultScatterTable>::BSTHashMap(BSTHashMap<unsigned int, BSTTuple<unsigned char, bool>, ::BSTDefaultScatterTable> const &);
template BSTHashMap<unsigned int, BSTTuple<unsigned char, bool>, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, IBSTCreator<CombatObjectBase> const *, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<unsigned int, IBSTCreator<CombatObjectBase> const *>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTTuple<unsigned char, bool>, BSTDefaultScatterTable<unsigned int, BSTTuple<unsigned char, bool>>>>::BSTHashMapBase(BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTTuple<unsigned char, bool>, BSTDefaultScatterTable<unsigned int, BSTTuple<unsigned char, bool>>>> const &);
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTTuple<unsigned char, bool>, BSTDefaultScatterTable<unsigned int, BSTTuple<unsigned char, bool>>>>::BSTHashMapBase();
template BSTScatterTable<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::Allocator, 512>::BSTScatterTable();
template BSTScatterTable<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable(unsigned int);
template BSTScatterTable<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage>>, 512>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase(unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *>::BSTScatterTableDefaultKVStorage(unsigned int const &, BSTSmallArray<CombatDelegateBase, 2> *const &);
template BSTScatterTableDefaultKVStorage<unsigned int, IBSTCreator<CombatObjectBase> const *>::BSTScatterTableDefaultKVStorage(unsigned int const &, IBSTCreator<CombatObjectBase> const *const &);
template BSTScatterTableDefaultKVStorage<unsigned int, BSTTuple<unsigned char, bool>>::BSTScatterTableDefaultKVStorage(unsigned int const &, BSTTuple<unsigned char, bool> const &);
template BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, BSTSmallArray<CombatDelegateBase, 2> *const &);
template BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, IBSTCreator<CombatObjectBase> const *const &);
template BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, BSTTuple<unsigned char, bool> const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage>>, 512>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel(unsigned int);
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTSingletonImplicit<BSTFactoryManager<unsigned int, IBSTCreator<CombatObjectBase>, 512, ::BSTSingletonImplicit>>::BSTSingletonImplicit();
template BSTSmallArray<CombatDelegateBase, 2>::BSTSmallArray();
template BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSPathingSolution *);
template BSTStaticHashMap<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::BSTStaticHashMap();
template BSTTuple<unsigned char, bool>::BSTTuple(unsigned char const &, bool const &);
template BSTTuple<unsigned char, bool>::BSTTuple(BSTTuple<unsigned char, bool> const &);
template BSTTuple<unsigned char, bool>::BSTTuple();
template BSTTuple<unsigned int, bool>::BSTTuple(unsigned int const &, bool const &);
template BSTTuple<unsigned int, bool>::BSTTuple(BSTTuple<unsigned int, bool> const &);
template BSTTuple<float, BSTTuple<unsigned int, bool>>::BSTTuple(float const &, BSTTuple<unsigned int, bool> const &);
template BSTTuple<float, BSTTuple<unsigned int, bool>>::BSTTuple(BSTTuple<float, BSTTuple<unsigned int, bool>> const &);
template CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>::CombatBehaviorExpression(CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker> const &);
template CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>>>>::CombatBehaviorExpression(CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>>> const &);
template CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>>::CombatBehaviorExpression(CombatBehaviorFunc<float (*)()> const &);
template CombatBehaviorFallbackSelector<NextChildSelector>::CombatBehaviorFallbackSelector();
template CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>::CombatBehaviorFunc1(float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker const &);
template CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>>>::CombatBehaviorFunc1(bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>> const &);
template CombatBehaviorFunc<float (*)()>::CombatBehaviorFunc(float (*)());
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>>>>>::CombatBehaviorTreeConditionalNode(CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>>>> const &, bool);
template CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>::CombatBehaviorTreeNodeObject1(float const &);
template CombatBehaviorTreeNodeObject1<CombatBehaviorIdle, float>::CombatBehaviorTreeNodeObject1(float const &);
template CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<RandomChanceChildSelector>>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<NextChildSelector>>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorForceFail>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorRepeat>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorSequence>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChanceChildSelector>>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicSelector<ConditionalChildSelector>>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<NextChildSelector>>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceFail>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorIdle>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorRepeat>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorSequence>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeValueNode<unsigned int>::CombatBehaviorTreeValueNode(CombatBehaviorTreeNode *);
template CombatBehaviorTreeValueNode<float>::CombatBehaviorTreeValueNode(CombatBehaviorTreeNode *);
template CombatBehaviorTreeValueNodeT<unsigned int, int>::CombatBehaviorTreeValueNodeT(int const &, CombatBehaviorTreeNode *);
template CombatBehaviorTreeValueNodeT<float, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>::CombatBehaviorTreeValueNodeT(CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>> const &, CombatBehaviorTreeNode *);
template CombatDelegate<void (CombatActorHitEvent const &)>::CombatDelegate(CombatBehaviorThread *, void const *, void (*)(CombatPtr const &, CombatActorHitEvent const &));
template CombatDelegate<void (CombatMeleeAttackEvent const &)>::CombatDelegate(CombatBehaviorThread *, void const *, void (*)(CombatPtr const &, CombatMeleeAttackEvent const &));
template CombatDelegate<void (CombatNonSupportContactEvent const &)>::CombatDelegate(CombatBehaviorThread *, void const *, void (*)(CombatPtr const &, CombatNonSupportContactEvent const &));
template CombatFlagsT<int>::CombatFlagsT(int);
template CombatFlagsT<__int64>::CombatFlagsT(__int64);
template CombatHandlePtr<Actor>::CombatHandlePtr(CombatHandlePtrProxy<Actor> const &);
template CombatHandlePtr<Actor>::CombatHandlePtr(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>);
template CombatHandlePtrProxy<Actor>::CombatHandlePtrProxy(Actor *, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>);
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTTuple<unsigned char, bool>, BSTDefaultScatterTable<unsigned int, BSTTuple<unsigned char, bool>>>>::CopyKV<BSTHashMapTraits<unsigned int, BSTTuple<unsigned char, bool>, BSTDefaultScatterTable<unsigned int, BSTTuple<unsigned char, bool>>>>::CopyKV(BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTTuple<unsigned char, bool>, BSTDefaultScatterTable<unsigned int, BSTTuple<unsigned char, bool>>>> *);
template TupleUtils::FirstObjectSortingFunctor<float, BSTTuple<unsigned int, bool>>::FirstObjectSortingFunctor();
template NiPointer<CombatAimController>::NiPointer();
template NiPointer<CombatDisableAimController>::NiPointer();
template NiPointer<CombatMovementRequest>::NiPointer();
template NiPointer<CombatTargetSelectorPreferred>::NiPointer();
template NiPointer<CombatTrackTargetAimController>::NiPointer();
template BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<unsigned int, IBSTCreator<CombatObjectBase> const *>::ScatterTableType();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage> const *);
template BSTArray<CombatBehaviorTreeNode *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<CombatStaticBlackboardMemberBase const *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTTuple<float, BSTTuple<unsigned int, bool>>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSPathingNode, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<48>>::~BSTArray();
template BSTArrayConstIterator<BSFastNavmeshTriLocation>::~BSTArrayConstIterator();
template BSTArrayConstIterator<CombatDelegateBase>::~BSTArrayConstIterator();
template BSTArrayConstIterator<CombatMathUtilities::GenericShape>::~BSTArrayConstIterator();
template BSTArrayIterator<CombatDelegateBase>::~BSTArrayIterator();
template BSTDefaultScatterTable<unsigned int, BSTTuple<unsigned char, bool>>::~BSTDefaultScatterTable();
template BSTFactoryManager<unsigned int, IBSTCreator<CombatObjectBase>, 512, ::BSTSingletonImplicit>::~BSTFactoryManager();
template BSTHashMap<unsigned int, IBSTCreator<CombatObjectBase> const *, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType>::~BSTHashMap();
template BSTHashMap<unsigned int, BSTTuple<unsigned char, bool>, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, IBSTCreator<CombatObjectBase> const *, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<unsigned int, IBSTCreator<CombatObjectBase> const *>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTTuple<unsigned char, bool>, BSTDefaultScatterTable<unsigned int, BSTTuple<unsigned char, bool>>>>::~BSTHashMapBase();
template BSTScatterTable<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::Allocator, 512>::~BSTScatterTable();
template BSTScatterTable<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage>>, 512>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage>>, 512>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTSingletonImplicit<BSTFactoryManager<unsigned int, IBSTCreator<CombatObjectBase>, 512, ::BSTSingletonImplicit>>::~BSTSingletonImplicit();
template BSTSmallArray<CombatDelegateBase, 2>::~BSTSmallArray();
template BSTStaticHashMap<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::~BSTStaticHashMap();
template CombatBehaviorDynamicSelector<ConditionalChildSelector>::~CombatBehaviorDynamicSelector();
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>>>>>::~CombatBehaviorTreeConditionalNode();
template CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>::~CombatBehaviorTreeNodeObject1();
template CombatBehaviorTreeNodeObject1<CombatBehaviorIdle, float>::~CombatBehaviorTreeNodeObject1();
template CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<RandomChanceChildSelector>>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<NextChildSelector>>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorForceFail>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorRepeat>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorSequence>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChanceChildSelector>>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicSelector<ConditionalChildSelector>>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<NextChildSelector>>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceFail>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorIdle>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorRepeat>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorSequence>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeValueNode<unsigned int>::~CombatBehaviorTreeValueNode();
template CombatBehaviorTreeValueNode<float>::~CombatBehaviorTreeValueNode();
template CombatBehaviorTreeValueNodeT<unsigned int, int>::~CombatBehaviorTreeValueNodeT();
template CombatBehaviorTreeValueNodeT<float, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>::~CombatBehaviorTreeValueNodeT();
template IBSTCreator<CombatObjectBase>::~IBSTCreator();
template NiPointer<CombatAimController>::~NiPointer();
template NiPointer<CombatDisableAimController>::~NiPointer();
template NiPointer<CombatMovementRequest>::~NiPointer();
template NiPointer<CombatTargetSelectorPreferred>::~NiPointer();
template NiPointer<CombatTrackTargetAimController>::~NiPointer();
template BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<unsigned int, IBSTCreator<CombatObjectBase> const *>::~ScatterTableType();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSTArrayIterator<CombatDelegateBase> const & BSTArrayIterator<CombatDelegateBase>::operator=(BSTArrayIterator<CombatDelegateBase> const &);
template BSTTuple<unsigned char, bool> & BSTTuple<unsigned char, bool>::operator=(BSTTuple<unsigned char, bool> const &);
template Actor * CombatHandlePtr<Actor>::operator=(Actor *);
template NiPointer<CombatAimController> & NiPointer<CombatAimController>::operator=(CombatAimController *);
template NiPointer<CombatDisableAimController> & NiPointer<CombatDisableAimController>::operator=(CombatDisableAimController *);
template NiPointer<CombatMovementRequest> & NiPointer<CombatMovementRequest>::operator=(CombatMovementRequest *);
template NiPointer<CombatTargetSelectorPreferred> & NiPointer<CombatTargetSelectorPreferred>::operator=(CombatTargetSelectorPreferred *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BSTSmallArray<CombatDelegateBase, 2> *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage>>, 512>>::NoOpPreviousValueFunctor::operator=(IBSTCreator<CombatObjectBase> const *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BSTTuple<unsigned char, bool> const &);
template bool BSTArrayConstIterator<BSFastNavmeshTriLocation>::operator!=(BSTArrayConstIterator<BSFastNavmeshTriLocation> const &) const;
template bool BSTArrayConstIterator<CombatDelegateBase>::operator!=(BSTArrayConstIterator<CombatDelegateBase> const &) const;
template bool BSTArrayConstIterator<CombatMathUtilities::GenericShape>::operator!=(BSTArrayConstIterator<CombatMathUtilities::GenericShape> const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template BSTTuple<float, BSTTuple<unsigned int, bool>> & BSTArray<BSTTuple<float, BSTTuple<unsigned int, bool>>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTTuple<float, BSTTuple<unsigned int, bool>> const & BSTArray<BSTTuple<float, BSTTuple<unsigned int, bool>>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSTTuple<CombatBehaviorTreeNode const *, unsigned int> const & BSTArray<BSTTuple<CombatBehaviorTreeNode const *, unsigned int>, BSTSmallArrayHeapAllocator<256>>::operator[](unsigned int) const;
template BSFastNavmeshEdgeHandle const & BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template CombatFlagsT<char>::operator char();
template CombatHandlePtr<Actor>::operator Actor *() const;
template struct Emit<bool (CombatUtilities::CheckDistanceProxy::*)(float) const, &CombatUtilities::CheckDistanceProxy::operator>=>;
template bool ArrayEqualFunctor<BSFastNavmeshEdgeHandle, BSFastNavmeshEdgeHandle>::operator()(BSFastNavmeshEdgeHandle const &, BSFastNavmeshEdgeHandle const &) const;
template bool ArrayEqualFunctor<CombatDelegateBase, CombatPtr>::operator()(CombatDelegateBase const &, CombatPtr const &) const;
template BSContainer::ForEachResult BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTTuple<unsigned char, bool>, BSTDefaultScatterTable<unsigned int, BSTTuple<unsigned char, bool>>>>::CopyKV<BSTHashMapTraits<unsigned int, BSTTuple<unsigned char, bool>, BSTDefaultScatterTable<unsigned int, BSTTuple<unsigned char, bool>>>>::operator()(unsigned int const &, BSTTuple<unsigned char, bool> const &) const;
template int TupleUtils::FirstObjectSortingFunctor<float, BSTTuple<unsigned int, bool>>::operator()(BSTTuple<float, BSTTuple<unsigned int, bool>> const &, BSTTuple<float, BSTTuple<unsigned int, bool>> const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor::operator()(unsigned int const &, BSTSmallArray<CombatDelegateBase, 2> *const &) const;
template void CombatBehaviorDynamicSelector<ConditionalChildSelector>::Abort();
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChanceChildSelector>>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicSelector<ConditionalChildSelector>>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<NextChildSelector>>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceFail>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorIdle>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorRepeat>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSequence>::Abort(CombatBehaviorThread *) const;
template CombatAimController * NiPointer<CombatAimController>::Acquire(CombatAimController *);
template CombatDisableAimController * NiPointer<CombatDisableAimController>::Acquire(CombatDisableAimController *);
template CombatMovementRequest * NiPointer<CombatMovementRequest>::Acquire(CombatMovementRequest *);
template CombatTargetSelectorPreferred * NiPointer<CombatTargetSelectorPreferred>::Acquire(CombatTargetSelectorPreferred *);
template unsigned int BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<48>>::Add(CombatDelegateBase const &);
template unsigned int BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<48>>::AddUninitialized();
template BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage> * StaticAllocator<BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage>, 512>::Allocate(unsigned int) const;
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template bool CombatFlagsT<char>::Check(char) const;
template bool CombatFlagsT<int>::Check(int) const;
template bool CombatFlagsT<__int64>::Check(__int64) const;
template void BSTArray<CombatBehaviorTreeNode *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<CombatStaticBlackboardMemberBase const *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<float, BSTTuple<unsigned int, bool>>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<48>>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTTuple<unsigned char, bool>, BSTDefaultScatterTable<unsigned int, BSTTuple<unsigned char, bool>>>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, BSTSmallArray<CombatDelegateBase, 2> *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage>>, 512>>::ConstructEntry(BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, IBSTCreator<CombatObjectBase> const *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, BSTTuple<unsigned char, bool> const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage> *) const;
template void StaticAllocator<BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage>, 512>::Deallocate(BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage>>, 512>>::DestructEntry(BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<CombatBehaviorTreeNode *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatStaticBlackboardMemberBase const *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<float, BSTTuple<unsigned int, bool>>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<48>>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template void CombatBehaviorChildSelector<RandomChanceChildSelector>::Enter();
template void CombatBehaviorDynamicSelector<ConditionalChildSelector>::Enter();
template void CombatBehaviorFallbackSelector<NextChildSelector>::Enter();
template void CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>>>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<NextChildSelector>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorSequence>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChanceChildSelector>>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicSelector<ConditionalChildSelector>>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<NextChildSelector>>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceFail>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorIdle>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorRepeat>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSequence>::Exit(CombatBehaviorThread *) const;
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTDefaultScatterTable<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *>>>::GetAt(unsigned int const &, BSTSmallArray<CombatDelegateBase, 2> *&) const;
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTTuple<unsigned char, bool>, BSTDefaultScatterTable<unsigned int, BSTTuple<unsigned char, bool>>>>::GetAt(unsigned int const &, BSTTuple<unsigned char, bool> &) const;
template BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(unsigned int const &, BSTSmallArray<CombatDelegateBase, 2> *&) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(unsigned int const &, BSTTuple<unsigned char, bool> &) const;
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>>>>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChanceChildSelector>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicSelector<ConditionalChildSelector>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<NextChildSelector>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceFail>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorIdle>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorRepeat>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorSequence>::GetClassType();
template BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const & BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::GetFirst() const;
template unsigned int BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<48>>::GetIndex(BSTArrayIterator<CombatDelegateBase>);
template int CombatFlagsT<int>::GetMasked(int) const;
template BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage>>, 512>>::GetNewEntry(BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage> const *);
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>>>>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChanceChildSelector>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicSelector<ConditionalChildSelector>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<NextChildSelector>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceFail>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorIdle>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorRepeat>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorSequence>::GetType() const;
template BSFixedString const & CombatBehaviorTreeValueNode<unsigned int>::GetType() const;
template BSFixedString const & CombatBehaviorTreeValueNode<float>::GetType() const;
template unsigned int CombatBehaviorTreeValueNodeT<unsigned int, int>::GetValue() const;
template float CombatBehaviorTreeValueNodeT<float, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>::GetValue() const;
template int CombatFlagsT<int>::GetValue(unsigned int, int) const;
template BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage>>, 512>>::HashToEntry(BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage>>, 512>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template bool BSTArray<BSTTuple<float, BSTTuple<unsigned int, bool>>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage>>, 512>>::InitializeTable(BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTArray<BSTTuple<float, BSTTuple<unsigned int, bool>>, BSScrapArrayAllocator>::Insert(unsigned int, BSTTuple<float, BSTTuple<unsigned int, bool>> const &);
template bool BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::Insert(unsigned int, BSFastNavmeshEdgeHandle &&);
template bool BSTArray<BSTTuple<float, BSTTuple<unsigned int, bool>>, BSScrapArrayAllocator>::InsertUninitialized(unsigned int);
template bool BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template void CombatBehaviorChildSelector<RandomChanceChildSelector>::LoadGame(BGSLoadFormBuffer *);
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceFail>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorIdle>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorRepeat>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSequence>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<48>>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage>>, 512>>::NoOpFunctor(unsigned int const &, IBSTCreator<CombatObjectBase> const *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, BSTTuple<unsigned char, bool> const &);
template void const * BSTSmallArrayHeapAllocator<256>::QBuffer() const;
template void const * BSTSmallArrayHeapAllocator<320>::QBuffer() const;
template struct Emit<CombatController * (CombatBehaviorController::*)() const, &CombatBehaviorController::QCombatController>;
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTTuple<unsigned char, bool>, BSTDefaultScatterTable<unsigned int, BSTTuple<unsigned char, bool>>>>::QContainsKey(unsigned int const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKey(BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKeyImpl(unsigned int const &) const;
template struct Emit<CombatBehaviorThread * (*)(), &CombatBehaviorController::QCurrentThread>;
template unsigned int CombatEventT<CombatActorHitEvent>::QEventID();
template unsigned int CombatEventT<CombatMeleeAttackEvent>::QEventID();
template unsigned int CombatEventT<CombatNonSupportContactEvent>::QEventID();
template char CombatFlagsT<char>::QFlags() const;
template __int64 CombatFlagsT<__int64>::QFlags() const;
template BSTFactoryManager<unsigned int, IBSTCreator<CombatObjectBase>, 512, ::BSTSingletonImplicit> & BSTSingletonImplicit<BSTFactoryManager<unsigned int, IBSTCreator<CombatObjectBase>, 512, ::BSTSingletonImplicit>>::QInstance();
template unsigned int const & BSTScatterTableDefaultKVStorage<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *>::QKey() const;
template unsigned int const & BSTScatterTableDefaultKVStorage<unsigned int, IBSTCreator<CombatObjectBase> const *>::QKey() const;
template unsigned int const & BSTScatterTableDefaultKVStorage<unsigned int, BSTTuple<unsigned char, bool>>::QKey() const;
template unsigned int const & BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int const & BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int const & BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template struct Emit<unsigned int (CombatBehaviorStack::ObjectPtr::*)() const, &CombatBehaviorStack::ObjectPtr::QPosition>;
template unsigned int BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTTuple<unsigned char, bool>, BSTDefaultScatterTable<unsigned int, BSTTuple<unsigned char, bool>>>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage>>, 512>>::QTerminatorAddr();
template BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTSmallArray<CombatDelegateBase, 2> *const & BSTScatterTableDefaultKVStorage<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *>::QValue() const;
template IBSTCreator<CombatObjectBase> const *const & BSTScatterTableDefaultKVStorage<unsigned int, IBSTCreator<CombatObjectBase> const *>::QValue() const;
template BSTTuple<unsigned char, bool> const & BSTScatterTableDefaultKVStorage<unsigned int, BSTTuple<unsigned char, bool>>::QValue() const;
template BSTSmallArray<CombatDelegateBase, 2> *const & BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template IBSTCreator<CombatObjectBase> const *const & BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template BSTTuple<unsigned char, bool> const & BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template bool BSTFactoryManager<unsigned int, IBSTCreator<CombatObjectBase>, 512, ::BSTSingletonImplicit>::RegisterFactory(unsigned int const &, IBSTCreator<CombatObjectBase> const *);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage>>, 512>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void NiPointer<CombatAimController>::Release(CombatAimController *);
template void NiPointer<CombatDisableAimController>::Release(CombatDisableAimController *);
template void NiPointer<CombatMovementRequest>::Release(CombatMovementRequest *);
template void NiPointer<CombatTargetSelectorPreferred>::Release(CombatTargetSelectorPreferred *);
template void NiPointer<CombatTrackTargetAimController>::Release(CombatTrackTargetAimController *);
template void BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<48>>::Remove(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTDefaultScatterTable<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *>>>::Remove(unsigned int const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Remove(BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &);
template BSTArrayIterator<CombatDelegateBase> BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<48>>::RemoveAt(BSTArrayIterator<CombatDelegateBase>);
template void BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::RemoveFirst();
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(unsigned int const &);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::RoundUp(unsigned int);
template void CombatBehaviorChildSelector<RandomChanceChildSelector>::SaveGame(BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChanceChildSelector>>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicSelector<ConditionalChildSelector>>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceFail>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorIdle>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorRepeat>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSequence>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void BSTTuple<unsigned char, bool>::Set(BSTTuple<unsigned char, bool> const &);
template void CombatFlagsT<char>::Set(char, bool);
template void CombatFlagsT<int>::Set(int, bool);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, BSTDefaultScatterTable<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *>>>::SetAt(unsigned int const &, BSTSmallArray<CombatDelegateBase, 2> *const &);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, IBSTCreator<CombatObjectBase> const *, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<unsigned int, IBSTCreator<CombatObjectBase> const *>>>::SetAt(unsigned int const &, IBSTCreator<CombatObjectBase> const *const &);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTTuple<unsigned char, bool>, BSTDefaultScatterTable<unsigned int, BSTTuple<unsigned char, bool>>>>::SetAt(unsigned int const &, BSTTuple<unsigned char, bool> const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage>>, 512>>::SetAt(BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned int const &, BSTSmallArray<CombatDelegateBase, 2> *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage>>, 512>>::SetAtImpl(unsigned int const &, IBSTCreator<CombatObjectBase> const *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned int const &, BSTTuple<unsigned char, bool> const &);
template struct Emit<CombatBehaviorThread * (*)(CombatBehaviorThread *), &CombatBehaviorController::SetCurrentThread>;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage>>, 512>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *>::SetValue(BSTSmallArray<CombatDelegateBase, 2> *const &);
template void BSTScatterTableDefaultKVStorage<unsigned int, IBSTCreator<CombatObjectBase> const *>::SetValue(IBSTCreator<CombatObjectBase> const *const &);
template void BSTScatterTableDefaultKVStorage<unsigned int, BSTTuple<unsigned char, bool>>::SetValue(BSTTuple<unsigned char, bool> const &);
template void BSTScatterTableEntry<unsigned int, BSTSmallArray<CombatDelegateBase, 2> *, ::BSTScatterTableDefaultKVStorage>::SetValue(BSTSmallArray<CombatDelegateBase, 2> *const &);
template void BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage>::SetValue(IBSTCreator<CombatObjectBase> const *const &);
template void BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>::SetValue(BSTTuple<unsigned char, bool> const &);
template void CombatFlagsT<int>::SetValue(unsigned int, int, int);
template struct Emit<float (CombatUtilities::CheckDistanceProxy::*)(float) const, &CombatUtilities::CheckDistanceProxy::SquareDistance>;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChanceChildSelector>>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicSelector<ConditionalChildSelector>>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceFail>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorIdle>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorRepeat>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSequence>::Update(CombatBehaviorThread *) const;
template bool CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>>>>>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceFail>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorIdle>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorRepeat>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorSequence>::Validate(CombatBehaviorTreeNode const *) const;
template BSTArrayConstIterator<BSFastNavmeshTriLocation> BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::begin() const;
template BSTArrayIterator<CombatDelegateBase> BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<48>>::begin();
template BSTArrayConstIterator<CombatMathUtilities::GenericShape> BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::begin() const;
template BSTArrayConstIterator<BSFastNavmeshTriLocation> BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::end() const;
template BSTArrayIterator<CombatDelegateBase> BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<48>>::end();
template BSTArrayConstIterator<CombatMathUtilities::GenericShape> BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::end() const;

#ifdef BETAVERSION
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage>>, 512>>::GetAt<IBSTCreator<CombatObjectBase> const *>(BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, IBSTCreator<CombatObjectBase> const *&) const;
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, IBSTCreator<CombatObjectBase> const *, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<unsigned int, IBSTCreator<CombatObjectBase> const *>>>::GetAt(unsigned int const &, IBSTCreator<CombatObjectBase> const *&) const;
template BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage>>, 512>>::GetAt(BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage>>, 512>>::GetAtImpl(unsigned int const &, IBSTCreator<CombatObjectBase> const *&) const;
template BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage>>, 512>>::HashToEntry(BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
#endif
