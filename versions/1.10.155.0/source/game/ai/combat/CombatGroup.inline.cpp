// The inline functions and templates of headers that the original's compiler wrote out for CombatGroup.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSPrecisionTimer;
namespace CombatMathUtilities { class __declspec(dllexport) Box; }
class __declspec(dllexport) CombatActor;
class __declspec(dllexport) CombatActorKilledEvent;
class __declspec(dllexport) CombatCluster;
class __declspec(dllexport) CombatGroupDetectionListener;
class __declspec(dllexport) CombatGroupMergedEvent;
class __declspec(dllexport) CombatMember;
class __declspec(dllexport) CombatSearchLocation;
class __declspec(dllexport) CombatTarget;
class __declspec(dllexport) BGSWorldLocation;
class __declspec(dllexport) CombatGroup;
class __declspec(dllexport) BSPathingLOSGridMap;
class __declspec(dllexport) DetectionState;
class __declspec(dllexport) BSAutoReadAndWriteLock;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsprecisiontimer.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstset.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bspathinglosgridmap.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatdelegate.h"
#include "game/ai/combat/combatevent.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatgroup.local.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatutilities.h"
#include "game/ai/detection/detectionstate.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/world/bgsworldlocation.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "bspathfinding/bspathinglosmap.h"
#endif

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

template BSScrapArray<unsigned int>::BSScrapArray(unsigned int, unsigned int, unsigned int);
template BSTArray<unsigned int, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int, unsigned int);
template BSScrapArray<float>::BSScrapArray(unsigned int, unsigned int, float);
template BSTArray<float, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int, float);
template unsigned int BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Add<unsigned int, unsigned int, float>(unsigned int, unsigned int, float);
template unsigned int BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>::Add<float, BGSWorldLocation>(float, BGSWorldLocation);
template unsigned int BSTObjectArena<BSTTuple<Actor *, CombatMember *>, BSTObjectArenaScrapAlloc, 32>::Add<Actor *, CombatMember *>(Actor *, CombatMember *);
template unsigned int BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator>::Add<CombatCluster *>(CombatCluster *);
template unsigned int BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>::Add<TESObjectREFR *, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>>(TESObjectREFR *, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>);
template void CombatBlackboard::Add<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>(CombatBlackboardKey<BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>> const &, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &);
template unsigned int BSTArray<Actor *, BSScrapArrayAllocator>::Add<CombatHandlePtr<Actor>>(CombatHandlePtr<Actor>);
template unsigned int BSTObjectArena<BSTTuple<Actor *, CombatMember *>, BSTObjectArenaScrapAlloc, 32>::Add<CombatHandlePtr<Actor>, CombatMember *>(CombatHandlePtr<Actor>, CombatMember *);
template unsigned int BSTArray<NiPoint3, BSScrapArrayAllocator>::Add<NiPoint3A>(NiPoint3A);
template unsigned int ArrayPartitionRecursive<BSTTuple<float, BGSWorldLocation>, TupleUtils::FirstObjectSortingFunctor<float, BGSWorldLocation>, BSScrapArrayAllocator>(BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator> &, TupleUtils::FirstObjectSortingFunctor<float, BGSWorldLocation> const &, unsigned int, unsigned int);
template void ArrayQuickSortRecursive<BSTTuple<float, BGSWorldLocation>, TupleUtils::FirstObjectSortingFunctor<float, BGSWorldLocation>, BSScrapArrayAllocator>(BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator> &, TupleUtils::FirstObjectSortingFunctor<float, BGSWorldLocation> const &, unsigned int, unsigned int);
template float CombatUtilities::CalculateDistance<Actor *, NiPoint3>(Actor *const &, NiPoint3 const &);
template CombatUtilities::CheckDistanceProxy CombatUtilities::CheckDistance<Actor *, Actor *>(Actor *const &, Actor *const &);
template CombatUtilities::CheckDistanceProxy CombatUtilities::CheckDistance<Actor *, BGSWorldLocation>(Actor *const &, BGSWorldLocation const &);
template void BSTArray<BSTTuple<Actor *, float>, BSScrapArrayAllocator>::ConstructItems<BSTTuple<Actor *, float> const &>(unsigned int, unsigned int, BSTTuple<Actor *, float> const &);
template void BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>::ConstructItems<CombatSearchDoor const &>(unsigned int, unsigned int, CombatSearchDoor const &);
template void BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::ConstructItems<CombatSearchLocation const &>(unsigned int, unsigned int, CombatSearchLocation const &);
template void BSTArray<CombatTarget, BSTArrayHeapAllocator>::ConstructItems<CombatTarget const &>(unsigned int, unsigned int, CombatTarget const &);
template void BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>::ConstructItems<float, BGSWorldLocation>(unsigned int, unsigned int, float, BGSWorldLocation);
template void BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator>::ConstructItems<CombatCluster *>(unsigned int, unsigned int, CombatCluster *);
template void BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>::ConstructItems<TESObjectREFR *, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>>(unsigned int, unsigned int, TESObjectREFR *, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>);
template void BSTArray<Actor *, BSScrapArrayAllocator>::ConstructItems<CombatHandlePtr<Actor>>(unsigned int, unsigned int, CombatHandlePtr<Actor>);
template void BSTArray<NiPoint3, BSScrapArrayAllocator>::ConstructItems<NiPoint3A>(unsigned int, unsigned int, NiPoint3A);
template void BSTSetBase<BSTSetTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyTo<BSTSetTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>(BSTSetBase<BSTSetTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>> &) const;
template bool BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::CopyTo<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>(BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> &) const;
template bool BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::CopyTo<CombatSearchLocation, BSTArrayHeapAllocator>(BSTArray<CombatSearchLocation, BSTArrayHeapAllocator> &) const;
template bool BSTArray<CombatTarget, BSTArrayHeapAllocator>::CopyTo<CombatTarget, BSTArrayHeapAllocator>(BSTArray<CombatTarget, BSTArrayHeapAllocator> &) const;
template unsigned int FindFirstGreaterEqualSorted<BSTTuple<Actor *, float>, TupleUtils::SecondObjectSortingFunctor<Actor *, float>, BSScrapArrayAllocator, BSTTuple<Actor *, float>>(BSTArray<BSTTuple<Actor *, float>, BSScrapArrayAllocator> const &, BSTTuple<Actor *, float> const &, TupleUtils::SecondObjectSortingFunctor<Actor *, float> const &);
template unsigned int FindFirstGreaterEqualSorted<BSTTuple<Actor *, float>, TupleUtils::SecondObjectSortingFunctor<Actor *, float>, BSScrapArrayAllocator, BSTTuple<Actor *, float>>(BSTArray<BSTTuple<Actor *, float>, BSScrapArrayAllocator> const &, BSTTuple<Actor *, float> const &, TupleUtils::SecondObjectSortingFunctor<Actor *, float> const &, bool &);
template void BSTSetBase<BSTSetTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::ForEach<BSTSetBase<BSTSetTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues<BSTSetTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>>(BSTSetBase<BSTSetTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues<BSTSetTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>> const &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::ForEachImpl<BSTSetBase<BSTSetTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::SetForEachConstShimFunctor<BSTSetBase<BSTSetTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues<BSTSetTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>>>(BSTSetBase<BSTSetTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::SetForEachConstShimFunctor<BSTSetBase<BSTSetTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues<BSTSetTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>> const &) const;
template BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy> * CombatBlackboard::Get<BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>(CombatBlackboardKey<BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>> const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::GetAt<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy> const *, unsigned int, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> &) const;
template BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy> & CombatBlackboard::GetData<BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>(CombatBlackboardKey<BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>> const &);
template BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy> * CombatBehaviorStack::GetObjectA<BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>(unsigned int) const;
template BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy> * CombatBehaviorStack::ObjectPtr::GetObjectA<BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>() const;
template unsigned int CombatBehaviorStack::GetObjectSize<BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>();
template bool CombatEventSource::IsEventRegistered<CombatActorKilledEvent const>() const;
template bool CombatEventSource::IsEventRegistered<CombatGroupMergedEvent const>() const;
template bool CombatEventSource::IsRegistered<CombatActorKilledEvent const>(CombatDelegateBase const &) const;
template bool CombatEventSource::IsRegistered<CombatGroupMergedEvent const>(CombatDelegateBase const &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::KillTable<void (BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &)>(void (&)(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &), bool);
template void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load<CombatCluster>(BGSLoadGameBuffer *, NiPointer<CombatCluster> &);
template void CombatBlackboardUtilities::LoadObject<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>(BGSLoadGameBuffer *, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> &);
template void CombatBlackboardUtilities::LoadObject<BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>(BGSLoadGameBuffer *, BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy> &);
template bool CombatBlackboardUtilities::MergeObjects<BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>(BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy> &, BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy> const &);
template bool CombatEventSource::Notify<CombatActorKilledEvent>(CombatActorKilledEvent const &);
template bool CombatEventSource::Notify<CombatGroupMergedEvent>(CombatGroupMergedEvent const &);
template bool CombatEventSource::NotifyInternal<CombatActorKilledEvent const>(CombatActorKilledEvent const &);
template bool CombatEventSource::NotifyInternal<CombatGroupMergedEvent const>(CombatGroupMergedEvent const &);
template void CombatGroup::NotifyMembers<CombatActorKilledEvent>(CombatActorKilledEvent const &, Actor *) const;
template void CombatGroup::NotifyMembers<CombatGroupMergedEvent>(CombatGroupMergedEvent const &, Actor *) const;
template void QuickSort<BSTTuple<float, BGSWorldLocation>, TupleUtils::FirstObjectSortingFunctor<float, BGSWorldLocation>, BSScrapArrayAllocator>(BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator> &, TupleUtils::FirstObjectSortingFunctor<float, BGSWorldLocation> const &);
template void CombatBlackboardUtilities::SaveObject<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const>(BGSSaveGameBuffer *, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &);
template void CombatBlackboardUtilities::SaveObject<BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>(BGSSaveGameBuffer *, BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy> &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy> *, unsigned int, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor>(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor &);
template unsigned int SortedInsert<BSTTuple<Actor *, float>, TupleUtils::SecondObjectSortingFunctor<Actor *, float>, BSScrapArrayAllocator>(BSTArray<BSTTuple<Actor *, float>, BSScrapArrayAllocator> &, BSTTuple<Actor *, float> const &, TupleUtils::SecondObjectSortingFunctor<Actor *, float> const &);
template CombatMember && std::move<CombatMember &>(CombatMember &);
template CombatSearchLocation && std::move<CombatSearchLocation &>(CombatSearchLocation &);
template CombatTarget && std::move<CombatTarget &>(CombatTarget &);
template AutoRegisterCombatObject<CombatCluster>::AutoRegisterCombatObject();
template AutoRegisterCreator<CombatCluster, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template BSScrapArray<float>::BSScrapArray(unsigned int);
template BSScrapArray<BSTTuple<float, BGSWorldLocation>>::BSScrapArray();
template BSScrapArray<BSTTuple<Actor *, float>>::BSScrapArray();
template BSScrapArray<ClusterMember>::BSScrapArray(unsigned int);
template BSScrapArray<CombatStrengthActorData>::BSScrapArray(unsigned int);
template BSTArray<float, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSTTuple<Actor *, float>, BSScrapArrayAllocator>::BSTArray();
template BSTArray<ClusterMember, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<CombatMember, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<CombatTarget, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<CombatSearchDoor>::BSTArrayConstIterator(CombatSearchDoor const *);
template BSTArrayConstIterator<CombatStrengthActorData>::BSTArrayConstIterator(CombatStrengthActorData const *);
template BSTArrayConstIterator<NiPointer<CombatCluster>>::BSTArrayConstIterator(NiPointer<CombatCluster> const *);
template BSTArrayConstIterator<CombatMember>::BSTArrayConstIterator(CombatMember const *);
template BSTArrayConstIterator<CombatSearchLocation>::BSTArrayConstIterator(CombatSearchLocation const *);
template BSTArrayConstIterator<CombatTarget>::BSTArrayConstIterator(CombatTarget const *);
template BSTArrayIterator<CombatStrengthActorData>::BSTArrayIterator(CombatStrengthActorData *);
template BSTArrayIterator<NiPointer<CombatCluster>>::BSTArrayIterator(NiPointer<CombatCluster> *);
template BSTArrayIterator<CombatMember>::BSTArrayIterator(CombatMember *);
template BSTArrayIterator<CombatTarget>::BSTArrayIterator(CombatTarget *);
template BSTDerivedCreator<CombatCluster, CombatObjectBase>::BSTDerivedCreator();
template BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::BSTObjectArena();
template BSTObjectArena<BSTTuple<Actor *, CombatMember *>, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableBase();
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>::BSTScatterTableEntry(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy> *, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableKernel();
template BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>::BSTSet(BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy> const &);
template BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>::BSTSet();
template BSTSetBase<BSTSetTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::BSTSetBase(BSTSetBase<BSTSetTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>> const &);
template BSTSetBase<BSTSetTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::BSTSetBase();
template BSTSetKeyValuePolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::BSTSetKeyValuePolicy(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &);
template BSTTuple3<unsigned int, unsigned int, float>::BSTTuple3(unsigned int const &, unsigned int const &, float const &);
template BSTTuple<float, BGSWorldLocation>::BSTTuple(float const &, BGSWorldLocation const &);
template BSTTuple<Actor *, CombatMember *>::BSTTuple(Actor *const &, CombatMember *const &);
template CombatBlackboardKey<BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>::CombatBlackboardKey(char const *);
template CombatBlackboardMember<CombatBlackboardMemberBase, BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>::CombatBlackboardMember(char const *);
template CombatHandlePtr<Actor>::CombatHandlePtr(CombatHandlePtr<Actor> const &);
template BSTSetBase<BSTSetTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues<BSTSetTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues(BSTSetBase<BSTSetTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>> &);
template TupleUtils::FirstObjectSortingFunctor<float, BGSWorldLocation>::FirstObjectSortingFunctor();
template NiPointer<CombatCluster>::NiPointer(NiPointer<CombatCluster> const &);
template NiPointer<CombatCluster>::NiPointer(CombatCluster *);
template NiPointer<CombatCluster>::NiPointer();
template NiPointer<CombatGroupDetectionListener>::NiPointer();
template TupleUtils::SecondObjectSortingFunctor<Actor *, float>::SecondObjectSortingFunctor();
template BSTSetBase<BSTSetTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::SetForEachConstShimFunctor<BSTSetBase<BSTSetTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues<BSTSetTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>>::SetForEachConstShimFunctor(BSTSetBase<BSTSetTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues<BSTSetTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>> const &);
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy> const *);
#endif
template BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator::Iterator(BSTTuple3<unsigned int, unsigned int, float> *, BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Page *);
template BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator::Iterator(BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator const &);
template BSTObjectArena<BSTTuple<Actor *, CombatMember *>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTTuple<Actor *, CombatMember *> *, BSTObjectArena<BSTTuple<Actor *, CombatMember *>, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BSTTuple<Actor *, CombatMember *>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BSTTuple<Actor *, CombatMember *>, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Page::Page(BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Page **&);
template BSTObjectArena<BSTTuple<Actor *, CombatMember *>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSTTuple<Actor *, CombatMember *>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template AutoRegisterCombatObject<CombatCluster>::~AutoRegisterCombatObject();
template AutoRegisterCreator<CombatCluster, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<ClusterMember, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<CombatMember, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<CombatTarget, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<CombatSearchDoor>::~BSTArrayConstIterator();
template BSTArrayConstIterator<CombatStrengthActorData>::~BSTArrayConstIterator();
template BSTArrayConstIterator<NiPointer<CombatCluster>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<CombatMember>::~BSTArrayConstIterator();
template BSTArrayConstIterator<CombatSearchLocation>::~BSTArrayConstIterator();
template BSTArrayConstIterator<CombatTarget>::~BSTArrayConstIterator();
template BSTArrayIterator<CombatStrengthActorData>::~BSTArrayIterator();
template BSTArrayIterator<NiPointer<CombatCluster>>::~BSTArrayIterator();
template BSTArrayIterator<CombatMember>::~BSTArrayIterator();
template BSTArrayIterator<CombatTarget>::~BSTArrayIterator();
template BSTDerivedCreator<CombatCluster, CombatObjectBase>::~BSTDerivedCreator();
template BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::~BSTObjectArena();
template BSTObjectArena<BSTTuple<Actor *, CombatMember *>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableKernel();
template BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>::~BSTSet();
template BSTSetBase<BSTSetTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::~BSTSetBase();
template BSTSetKeyValuePolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::~BSTSetKeyValuePolicy();
template CombatBlackboardKey<BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>::~CombatBlackboardKey();
template CombatBlackboardMember<CombatBlackboardMemberBase, BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>::~CombatBlackboardMember();
template NiPointer<CombatCluster>::~NiPointer();
template NiPointer<CombatGroupDetectionListener>::~NiPointer();
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::~ConstIterator();
template BSTSmartPointer<BSPathingLOSGridMap, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSPathingLOSGridMap, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSPathingLOSGridMap *);
template NiPointer<CombatCluster> & NiPointer<CombatCluster>::operator=(NiPointer<CombatCluster> const &);
template NiPointer<CombatCluster> & NiPointer<CombatCluster>::operator=(CombatCluster *);
template NiPointer<CombatGroupDetectionListener> & NiPointer<CombatGroupDetectionListener>::operator=(CombatGroupDetectionListener *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor::operator=(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &);
template bool BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator::operator==(BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator const &) const;
template bool BSTObjectArena<BSTTuple<Actor *, CombatMember *>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BSTTuple<Actor *, CombatMember *>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTArrayConstIterator<CombatSearchDoor>::operator!=(BSTArrayConstIterator<CombatSearchDoor> const &) const;
template bool BSTArrayConstIterator<CombatStrengthActorData>::operator!=(BSTArrayConstIterator<CombatStrengthActorData> const &) const;
template bool BSTArrayConstIterator<NiPointer<CombatCluster>>::operator!=(BSTArrayConstIterator<NiPointer<CombatCluster>> const &) const;
template bool BSTArrayConstIterator<CombatMember>::operator!=(BSTArrayConstIterator<CombatMember> const &) const;
template bool BSTArrayConstIterator<CombatSearchLocation>::operator!=(BSTArrayConstIterator<CombatSearchLocation> const &) const;
template bool BSTArrayConstIterator<CombatTarget>::operator!=(BSTArrayConstIterator<CombatTarget> const &) const;
template bool NiPointer<CombatCluster>::operator!=(CombatCluster *) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator const &) const;
template bool BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator::operator!=(BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator const &) const;
template bool BSTObjectArena<BSTTuple<Actor *, CombatMember *>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BSTTuple<Actor *, CombatMember *>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template BSTTuple<float, BGSWorldLocation> & BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTTuple<Actor *, float> const & BSTArray<BSTTuple<Actor *, float>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template ClusterMember & BSTArray<ClusterMember, BSScrapArrayAllocator>::operator[](unsigned int);
template ClusterMember const & BSTArray<ClusterMember, BSScrapArrayAllocator>::operator[](unsigned int) const;
template CombatSearchDoor & BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>::operator[](unsigned int);
template CombatSearchDoor const & BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template CombatStrengthActorData & BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>::operator[](unsigned int);
template NiPointer<CombatCluster> & BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator>::operator[](unsigned int);
template NiPointer<CombatCluster> const & BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template CombatMember & BSTArray<CombatMember, BSTArrayHeapAllocator>::operator[](unsigned int);
template CombatMember const & BSTArray<CombatMember, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template CombatSearchLocation & BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::operator[](unsigned int);
template CombatSearchLocation const & BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template CombatTarget & BSTArray<CombatTarget, BSTArrayHeapAllocator>::operator[](unsigned int);
template CombatTarget const & BSTArray<CombatTarget, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template struct EmitConversion<NiPointer<CombatCluster>, CombatCluster *>;
template struct EmitConversion<NiPointer<CombatGroupDetectionListener>, CombatGroupDetectionListener *>;
template CombatCluster * NiPointer<CombatCluster>::operator->() const;
template CombatGroupDetectionListener * NiPointer<CombatGroupDetectionListener>::operator->() const;
template CombatSearchDoor const & BSTArrayConstIterator<CombatSearchDoor>::operator*() const;
template CombatStrengthActorData const & BSTArrayConstIterator<CombatStrengthActorData>::operator*() const;
template NiPointer<CombatCluster> const & BSTArrayConstIterator<NiPointer<CombatCluster>>::operator*() const;
template CombatSearchLocation const & BSTArrayConstIterator<CombatSearchLocation>::operator*() const;
template CombatTarget const & BSTArrayConstIterator<CombatTarget>::operator*() const;
template CombatStrengthActorData & BSTArrayIterator<CombatStrengthActorData>::operator*() const;
template NiPointer<CombatCluster> & BSTArrayIterator<NiPointer<CombatCluster>>::operator*() const;
template CombatMember & BSTArrayIterator<CombatMember>::operator*() const;
template CombatTarget & BSTArrayIterator<CombatTarget>::operator*() const;
template BSPathingLOSGridMap & BSTSmartPointer<BSPathingLOSGridMap, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template CombatCluster & NiPointer<CombatCluster>::operator*() const;
template BSTTuple3<unsigned int, unsigned int, float> & BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator::operator*();
template BSTTuple<Actor *, CombatMember *> & BSTObjectArena<BSTTuple<Actor *, CombatMember *>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTArrayConstIterator<CombatSearchDoor> & BSTArrayConstIterator<CombatSearchDoor>::operator++();
template BSTArrayConstIterator<CombatStrengthActorData> & BSTArrayConstIterator<CombatStrengthActorData>::operator++();
template BSTArrayConstIterator<NiPointer<CombatCluster>> & BSTArrayConstIterator<NiPointer<CombatCluster>>::operator++();
template BSTArrayConstIterator<CombatSearchLocation> & BSTArrayConstIterator<CombatSearchLocation>::operator++();
template BSTArrayConstIterator<CombatTarget> & BSTArrayConstIterator<CombatTarget>::operator++();
template BSTArrayIterator<CombatStrengthActorData> & BSTArrayIterator<CombatStrengthActorData>::operator++();
template BSTArrayIterator<NiPointer<CombatCluster>> & BSTArrayIterator<NiPointer<CombatCluster>>::operator++();
template BSTArrayIterator<CombatMember> & BSTArrayIterator<CombatMember>::operator++();
template BSTArrayIterator<CombatTarget> & BSTArrayIterator<CombatTarget>::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::operator++();
template BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator & BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator::operator++();
template BSTObjectArena<BSTTuple<Actor *, CombatMember *>, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BSTTuple<Actor *, CombatMember *>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template void CombatDelegate<void (CombatActorKilledEvent const &)>::operator()(CombatActorKilledEvent const &) const;
template void CombatDelegate<void (CombatGroupMergedEvent const &)>::operator()(CombatGroupMergedEvent const &) const;
template BSContainer::ForEachResult BSTSetBase<BSTSetTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues<BSTSetTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &) const;
template int TupleUtils::FirstObjectSortingFunctor<float, BGSWorldLocation>::operator()(BSTTuple<float, BGSWorldLocation> const &, BSTTuple<float, BGSWorldLocation> const &) const;
template int TupleUtils::SecondObjectSortingFunctor<Actor *, float>::operator()(BSTTuple<Actor *, float> const &, BSTTuple<Actor *, float> const &) const;
template BSContainer::ForEachResult BSTSetBase<BSTSetTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::SetForEachConstShimFunctor<BSTSetBase<BSTSetTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::CopyValues<BSTSetTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>>::operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &) const;
template CombatCluster * NiPointer<CombatCluster>::Acquire(CombatCluster *);
template CombatGroupDetectionListener * NiPointer<CombatGroupDetectionListener>::Acquire(CombatGroupDetectionListener *);
template unsigned int BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>::Add(CombatSearchDoor const &);
template unsigned int BSTArray<CombatMember, BSTArrayHeapAllocator>::Add(CombatMember &&);
template unsigned int BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::Add(CombatSearchLocation &&);
template unsigned int BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::Add(CombatSearchLocation const &);
template unsigned int BSTArray<CombatTarget, BSTArrayHeapAllocator>::Add(CombatTarget &&);
template unsigned int BSTArray<CombatTarget, BSTArrayHeapAllocator>::Add(CombatTarget const &);
template bool BSTSetBase<BSTSetTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::AddElement(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &);
template unsigned int BSTArray<unsigned int, BSScrapArrayAllocator>::AddN(unsigned int const &, unsigned int);
template unsigned int BSTArray<float, BSScrapArrayAllocator>::AddN(float const &, unsigned int);
template unsigned int BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<ClusterMember, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<CombatMember, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<CombatTarget, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>::Allocate(unsigned int) const;
template BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Begin() const;
template BSTObjectArena<BSTTuple<Actor *, CombatMember *>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<Actor *, CombatMember *>, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::BeginImpl() const;
template void BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<ClusterMember, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<CombatMember, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<CombatTarget, BSTArrayHeapAllocator>::Clear(bool);
template void BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Clear(bool);
template void BSTObjectArena<BSTTuple<Actor *, CombatMember *>, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTSetBase<BSTSetTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::ClearImpl(bool);
template void BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<CombatMember, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<CombatTarget, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy> *, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &);
template CombatObjectBase * BSTDerivedCreator<CombatCluster, CombatObjectBase>::Create() const;
template void CombatBlackboardMember<CombatBlackboardMemberBase, BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>::CreateObject(void *, void *) const;
template void CombatBlackboardMember<CombatBlackboardMemberBase, BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>::CreateObject(void *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>::Deallocate(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy> *) const;
template void BSTDerivedCreator<CombatCluster, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void CombatBlackboardMember<CombatBlackboardMemberBase, BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>::DestroyObject(void *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::DestructEntry(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy> *);
template void BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<ClusterMember, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatMember, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatTarget, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::End() const;
template BSTObjectArena<BSTTuple<Actor *, CombatMember *>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<Actor *, CombatMember *>, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::EndImpl() const;
template BSTTuple<Actor *, float> const & BSTArray<BSTTuple<Actor *, float>, BSScrapArrayAllocator>::GetAt(unsigned int) const;
template CombatSearchDoor const & BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template CombatStrengthActorData const & BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>::GetAt(unsigned int) const;
template CombatSearchLocation const & BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy> const * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::GetAt(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy> const *, unsigned int, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::GetAtImpl(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> &) const;
template BSTTuple<Actor *, float> & BSTArray<BSTTuple<Actor *, float>, BSScrapArrayAllocator>::GetFirst();
template bool BSTSetBase<BSTSetTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::GetIsElement(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &) const;
template BSTTuple<float, BGSWorldLocation> & BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>::GetLast();
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy> *);
template unsigned int CombatBlackboardMember<CombatBlackboardMemberBase, BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>::GetObjectSize() const;
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::GetOccupied(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy> const *);
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy> *, unsigned int);
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy> const * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::HashToIndex(unsigned int) const;
template bool BSTArray<ClusterMember, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::InitializeTable(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy> *);
template bool BSTArray<BSTTuple<Actor *, float>, BSScrapArrayAllocator>::Insert(unsigned int, BSTTuple<Actor *, float> const &);
template bool BSTArray<BSTTuple<Actor *, float>, BSScrapArrayAllocator>::InsertUninitialized(unsigned int);
template void CombatBlackboardMember<CombatBlackboardMemberBase, BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>::LoadObject(BGSLoadGameBuffer *, void *) const;
template void CombatBlackboardMember<CombatBlackboardMemberBase, BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>::MergeObjects(void *, void const *) const;
template void BSTArray<CombatMember, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<CombatTarget, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::NoOpFunctor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &);
template char const * BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::PageEnd(BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Page const *);
template char const * BSTObjectArena<BSTTuple<Actor *, CombatMember *>, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSTTuple<Actor *, CombatMember *>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSTTuple3<unsigned int, unsigned int, float> const * BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::PageEndT(BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Page const *);
template BSTTuple<Actor *, CombatMember *> const * BSTObjectArena<BSTTuple<Actor *, CombatMember *>, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSTTuple<Actor *, CombatMember *>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template struct Emit<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > (CombatActor::*)() const, &CombatActor::QActor>;
template struct Emit<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > (CombatSearchLocation::*)() const, &CombatSearchLocation::QActor>;
template unsigned int BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<CombatTarget, BSTArrayHeapAllocator>::QAllocSize() const;
template struct Emit<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > (CombatTarget::*)() const, &CombatTarget::QDetectingMember>;
template bool BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::QEmpty() const;
template bool BSTObjectArena<BSTTuple<Actor *, CombatMember *>, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const & BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>::QKey() const;
template BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const & BSTSetKeyValuePolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::QKey() const;
template unsigned int BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::QSize() const;
template unsigned int BSTObjectArena<BSTTuple<Actor *, CombatMember *>, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTSetBase<BSTSetTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::QTerminatorAddr();
template BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const & BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>::QValue() const;
template BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const & BSTSetKeyValuePolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::Rehash();
template void NiPointer<CombatCluster>::Release(CombatCluster *);
template void NiPointer<CombatGroupDetectionListener>::Release(CombatGroupDetectionListener *);
template void BSTArray<CombatMember, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<CombatTarget, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::RemoveHeadPage(bool);
template void BSTObjectArena<BSTTuple<Actor *, CombatMember *>, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Reserve();
template void * BSTObjectArena<BSTTuple<Actor *, CombatMember *>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void CombatBlackboardMember<CombatBlackboardMemberBase, BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>::SaveObject(BGSSaveGameBuffer *, void *) const;
template bool BSTArray<float, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<CombatTarget, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template void BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::SetAt(unsigned int, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::SetAt(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy> *, unsigned int, BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::SetAtImpl(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &);
template bool BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<CombatMember, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<CombatTarget, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>::SetValue(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &);
template void BSTSetKeyValuePolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::SetValue(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &);
template void BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<BSTTuple<float, BGSWorldLocation>, 32>::Swap(BSTTuple<float, BGSWorldLocation> *, BSTTuple<float, BGSWorldLocation> *);
template BSTArrayConstIterator<CombatSearchDoor> BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<CombatStrengthActorData> BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>::begin();
template BSTArrayConstIterator<CombatStrengthActorData> BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>::begin() const;
template BSTArrayIterator<NiPointer<CombatCluster>> BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<NiPointer<CombatCluster>> BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<CombatMember> BSTArray<CombatMember, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<CombatSearchLocation> BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<CombatTarget> BSTArray<CombatTarget, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<CombatTarget> BSTArray<CombatTarget, BSTArrayHeapAllocator>::begin() const;
template BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::begin() const;
template BSTObjectArena<BSTTuple<Actor *, CombatMember *>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<Actor *, CombatMember *>, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTArrayConstIterator<CombatSearchDoor> BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<CombatStrengthActorData> BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>::end();
template BSTArrayConstIterator<CombatStrengthActorData> BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>::end() const;
template BSTArrayIterator<NiPointer<CombatCluster>> BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<NiPointer<CombatCluster>> BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<CombatMember> BSTArray<CombatMember, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<CombatSearchLocation> BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<CombatTarget> BSTArray<CombatTarget, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<CombatTarget> BSTArray<CombatTarget, BSTArrayHeapAllocator>::end() const;
template BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::end() const;
template BSTObjectArena<BSTTuple<Actor *, CombatMember *>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<Actor *, CombatMember *>, BSTObjectArenaScrapAlloc, 32>::end() const;

#ifdef BETAVERSION
template unsigned int BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>::Add<CombatMember *, CombatHandlePtr<Actor>>(CombatMember *, CombatHandlePtr<Actor>);
template unsigned int BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>::Add<CombatTarget *, CombatHandlePtr<Actor>>(CombatTarget *, CombatHandlePtr<Actor>);
template bool BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>::CopyTo<CombatSearchDoor, BSTArrayHeapAllocator>(BSTArray<CombatSearchDoor, BSTArrayHeapAllocator> &) const;
template void CombatBlackboardUtilities::DisplayDebugText<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>(CombatDebugText const &, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &);
template void CombatBlackboardUtilities::DisplayDebugText<BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>(CombatDebugText const &, BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy> const &);
template unsigned int Find<NiPointer<CombatCluster>, ArrayEqualFunctor<NiPointer<CombatCluster>, CombatCluster const *>, BSTArrayHeapAllocator, CombatCluster const *>(BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator> const &, CombatCluster const *const &, unsigned int, ArrayEqualFunctor<NiPointer<CombatCluster>, CombatCluster const *> const &);
template unsigned int Find<NiPointer<CombatCluster>, BSTArrayHeapAllocator, CombatCluster const *>(BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator> const &, CombatCluster const *const &);
template BSTSmartPointer<BSPathingLOSMap, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSPathingLOSMap *);
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTSetKeyValuePolicy> const *, unsigned int);
template bool ArrayEqualFunctor<NiPointer<CombatCluster>, CombatCluster const *>::operator()(NiPointer<CombatCluster> const &, CombatCluster const *const &) const;
template void BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::ClearFront(bool);
template void BSTObjectArena<BSTTuple<Actor *, CombatMember *>, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void CombatBlackboardMember<CombatBlackboardMemberBase, BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultHashPolicy>>::DisplayDebugText(CombatDebugText const &, void *) const;
#endif
