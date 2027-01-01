// The inline functions and templates of headers that the original's compiler wrote out for CombatPath.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatAnimatedPath;
class __declspec(dllexport) CombatPathStateChangeEvent;
class __declspec(dllexport) CombatPathingLocationGoal;
class __declspec(dllexport) CombatPathingLocationWeightedGoal;
class __declspec(dllexport) CombatPathingRequestMultiGoal;
class __declspec(dllexport) PathingRequestFlyHover;
class __declspec(dllexport) CombatPathingRequestAdapter;
class __declspec(dllexport) AITimer;
class __declspec(dllexport) CombatPathController;
class __declspec(dllexport) CombatPath;
class __declspec(dllexport) CombatPathingRequest;
class __declspec(dllexport) BSPathingRequest;
class __declspec(dllexport) PathingRequestFlyOrbit;
class __declspec(dllexport) PathingRequestFlyLand;
struct __declspec(dllexport) IMovementState;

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
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bspathinggoal.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathmanager.h"
#include "bspathfinding/imovementstate.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatdelegate.h"
#include "game/ai/combat/combatevent.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combatpathingrequest.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/pathfinding/searches/pathingrequestfly.h"
#include "shared/pathfinding/searches/pathingrequestflyaction.h"
#include "shared/pathfinding/searches/pathingrequestflyhover.h"
#include "shared/pathfinding/searches/pathingrequestflyland.h"
#include "shared/pathfinding/searches/pathingrequestflyorbit.h"
#include "shared/tesforms/world/bgsworldlocation.h"
#include "shared/tesforms/world/tesobjectrefr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template BSTArray<float, BSTArrayHeapAllocator>::BSTArray(BSTArray<float, BSScrapArrayAllocator> const &);
template BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::BSTArray(BSTArray<BSPathingGoal, BSScrapArrayAllocator> const &);
template unsigned int BSTArray<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator>::Add<BSPathingLocation, float, float>(BSPathingLocation, float, float);
template unsigned int BSCRC32::CRC<CombatPath const *>(CombatPath const *const &, unsigned int);
template unsigned int BSCRC32::CRC<CombatPath const *>(CombatPath const *const &, unsigned int, BSIntToType<8>);
template bool BSTScatterTableKernel<BSTScatterTableTraits<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatPath const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatPath const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage> *, unsigned int, CombatPath const *const &, BSTScatterTableKernel<BSTScatterTableTraits<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatPath const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template void BSTArray<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator>::ConstructItems<BSPathingLocation, float, float>(unsigned int, unsigned int, BSPathingLocation, float, float);
template bool BSTScatterTableKernel<BSTScatterTableTraits<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatPath const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<CombatPathManager::QueuedPathData>(BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, CombatPath const *const &, CombatPathManager::QueuedPathData &) const;
template bool CombatEventSource::IsEventRegistered<CombatPathStateChangeEvent const>() const;
template bool CombatEventSource::IsRegistered<CombatPathStateChangeEvent const>(CombatDelegateBase const &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatPath const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (CombatPath const *const &, CombatPathManager::QueuedPathData const &)>(void (&)(CombatPath const *const &, CombatPathManager::QueuedPathData const &), bool);
template void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load<CombatPathController>(BGSLoadGameBuffer *, NiPointer<CombatPathController> &);
template bool CombatEventSource::Notify<CombatPathStateChangeEvent>(CombatPathStateChangeEvent const &);
template bool CombatEventSource::NotifyInternal<CombatPathStateChangeEvent const>(CombatPathStateChangeEvent const &);
template bool BSPathingStreamRead::Read<BSPathingGoal>(BSPathingGoal &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatPath const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatPath const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage> *, unsigned int, CombatPath const *const &, CombatPathManager::QueuedPathData const &, BSTScatterTableKernel<BSTScatterTableTraits<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatPath const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatPath const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatPath const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(CombatPath const *const &, CombatPathManager::QueuedPathData const &, BSTScatterTableKernel<BSTScatterTableTraits<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatPath const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSPathingStreamWrite::Write<BSPathingGoal>(BSPathingGoal const &);
template AutoRegisterCombatObject<CombatAnimatedPath>::AutoRegisterCombatObject();
template AutoRegisterCreator<CombatAnimatedPath, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatAnimatedPath, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template BSTArrayConstIterator<BSTTuple<BGSWorldLocation, float>>::BSTArrayConstIterator(BSTTuple<BGSWorldLocation, float> const *);
template BSTDefaultScatterTable<CombatPath const *, CombatPathManager::QueuedPathData>::BSTDefaultScatterTable();
template BSTDerivedCreator<CombatAnimatedPath, CombatObjectBase>::BSTDerivedCreator();
template BSTHashMap<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<CombatPath const *, CombatPathManager::QueuedPathData, BSTDefaultScatterTable<CombatPath const *, CombatPathManager::QueuedPathData>>>::BSTHashMapBase();
template BSTScatterTable<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatPath const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<CombatPath const *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<CombatPath const *, CombatPathManager::QueuedPathData>::BSTScatterTableDefaultKVStorage(CombatPath const *const &, CombatPathManager::QueuedPathData const &);
template BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage> *, CombatPath const *const &, CombatPathManager::QueuedPathData const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatPath const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTSingletonSDM<CombatPathManager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<CombatPathManager, BSTSingletonSDMOpStaticBuffer<CombatPathManager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<CombatPathManager>::BSTSingletonSDMOpStaticBuffer();
template BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>::BSTTuple();
template BSTTuple<BGSWorldLocation, float>::BSTTuple();
template NiPointer<CombatPathController>::NiPointer(CombatPathController *);
template AutoRegisterCombatObject<CombatAnimatedPath>::~AutoRegisterCombatObject();
template AutoRegisterCreator<CombatAnimatedPath, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<CombatAnimatedPath, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template BSTArrayConstIterator<BSTTuple<BGSWorldLocation, float>>::~BSTArrayConstIterator();
template BSTDefaultScatterTable<CombatPath const *, CombatPathManager::QueuedPathData>::~BSTDefaultScatterTable();
template BSTDerivedCreator<CombatAnimatedPath, CombatObjectBase>::~BSTDerivedCreator();
template BSTHashMap<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<CombatPath const *, CombatPathManager::QueuedPathData, BSTDefaultScatterTable<CombatPath const *, CombatPathManager::QueuedPathData>>>::~BSTHashMapBase();
template BSTScatterTable<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatPath const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<CombatPath const *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<CombatPath const *, CombatPathManager::QueuedPathData>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatPath const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTSingletonSDM<CombatPathManager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<CombatPathManager, BSTSingletonSDMOpStaticBuffer<CombatPathManager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<CombatPathManager>::~BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<BSActorPathingMessageQueue, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSActorPathingMessageQueue, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSActorPathingMessageQueue, ::BSTSmartPointerIntrusiveRefCount> const &);
template NiPointer<CombatPathController> & NiPointer<CombatPathController>::operator=(CombatPathController *);
template void BSTScatterTableKernel<BSTScatterTableTraits<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatPath const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(CombatPathManager::QueuedPathData const &);
template bool NiPointer<CombatPathController>::operator==(CombatPathController *) const;
template bool BSTArrayConstIterator<BSTTuple<BGSWorldLocation, float>>::operator!=(BSTArrayConstIterator<BSTTuple<BGSWorldLocation, float>> const &) const;
template BSTTuple<BGSWorldLocation, float> & BSTArray<BSTTuple<BGSWorldLocation, float>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<BGSWorldLocation, float> const & BSTArray<BSTTuple<BGSWorldLocation, float>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template CombatPathingLocationWeightedGoal & BSTArray<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator>::operator[](unsigned int);
template struct EmitConversion<NiPointer<CombatPathController>, CombatPathController *>;
template CombatPathController * NiPointer<CombatPathController>::operator->() const;
template BSTTuple<BGSWorldLocation, float> const & BSTArrayConstIterator<BSTTuple<BGSWorldLocation, float>>::operator*() const;
template BSTArrayConstIterator<BSTTuple<BGSWorldLocation, float>> & BSTArrayConstIterator<BSTTuple<BGSWorldLocation, float>>::operator++();
template void CombatDelegate<void (CombatPathStateChangeEvent const &)>::operator()(CombatPathStateChangeEvent const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatPath const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor::operator()(CombatPath const *const &, CombatPathManager::QueuedPathData const &) const;
template CombatPathController * NiPointer<CombatPathController>::Acquire(CombatPathController *);
template unsigned int BSTArray<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTArray<BSTTuple<BGSWorldLocation, float>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<BGSWorldLocation, float>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatPath const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage> *, CombatPath const *const &, CombatPathManager::QueuedPathData const &);
template CombatObjectBase * BSTDerivedCreator<CombatAnimatedPath, CombatObjectBase>::Create() const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTDerivedCreator<CombatAnimatedPath, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatPath const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSTTuple<BGSWorldLocation, float>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template PathingRequestFly * CombatPathRequestAdapter<PathingRequestFly>::GetAdaptedRequest() const;
template PathingRequestFlyAction * CombatPathRequestAdapter<PathingRequestFlyAction>::GetAdaptedRequest() const;
template PathingRequestFlyHover * CombatPathRequestAdapter<PathingRequestFlyHover>::GetAdaptedRequest() const;
template PathingRequestFlyLand * CombatPathRequestAdapter<PathingRequestFlyLand>::GetAdaptedRequest() const;
template PathingRequestFlyOrbit * CombatPathRequestAdapter<PathingRequestFlyOrbit>::GetAdaptedRequest() const;
template bool BSTHashMapBase<BSTHashMapTraits<CombatPath const *, CombatPathManager::QueuedPathData, BSTDefaultScatterTable<CombatPath const *, CombatPathManager::QueuedPathData>>>::GetAt(CombatPath const *const &, CombatPathManager::QueuedPathData &) const;
template BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatPath const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, CombatPath const *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatPath const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(CombatPath const *const &, CombatPathManager::QueuedPathData &) const;
template __int64 CombatFlagsT<__int64>::GetMasked(__int64) const;
template BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatPath const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage> *);
template CombatPathingRequestAdapter * CombatPathRequest<CombatPathingRequestAdapter>::GetRequest() const;
template CombatPathingRequestMultiGoal * CombatPathRequest<CombatPathingRequestMultiGoal>::GetRequest() const;
template unsigned int BSTScatterTableDefaultHashPolicy<CombatPath const *>::Hash(CombatPath const *const &) const;
template BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatPath const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatPath const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatPath const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatPath const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage> *);
template void CombatPathRequest<CombatPathingRequestAdapter>::LoadGame(BGSLoadGameBuffer *);
template void CombatPathRequest<CombatPathingRequestMultiGoal>::LoadGame(BGSLoadGameBuffer *);
template void BSTScatterTableKernel<BSTScatterTableTraits<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatPath const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(CombatPath const *const &, CombatPathManager::QueuedPathData const &);
template CombatPath const *const & BSTScatterTableDefaultKVStorage<CombatPath const *, CombatPathManager::QueuedPathData>::QKey() const;
template CombatPath const *const & BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatPath const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template CombatPathManager::QueuedPathData const & BSTScatterTableDefaultKVStorage<CombatPath const *, CombatPathManager::QueuedPathData>::QValue() const;
template CombatPathManager::QueuedPathData const & BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatPath const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template bool BSTHashMapBase<BSTHashMapTraits<CombatPath const *, CombatPathManager::QueuedPathData, BSTDefaultScatterTable<CombatPath const *, CombatPathManager::QueuedPathData>>>::Remove(CombatPath const *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatPath const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>, 8>>::Remove(BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage> *, unsigned int, CombatPath const *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatPath const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(CombatPath const *const &);
template void CombatPathRequest<CombatPathingRequestAdapter>::SaveGame(BGSSaveGameBuffer *) const;
template void CombatPathRequest<CombatPathingRequestMultiGoal>::SaveGame(BGSSaveGameBuffer *) const;
template bool BSTHashMapBase<BSTHashMapTraits<CombatPath const *, CombatPathManager::QueuedPathData, BSTDefaultScatterTable<CombatPath const *, CombatPathManager::QueuedPathData>>>::SetAt(CombatPath const *const &, CombatPathManager::QueuedPathData const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatPath const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatPath const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(CombatPath const *const &, CombatPathManager::QueuedPathData const &);
template bool BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSTTuple<BGSWorldLocation, float>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<CombatPath const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<CombatPath const *, CombatPathManager::QueuedPathData>::SetValue(CombatPathManager::QueuedPathData const &);
template void BSTScatterTableEntry<CombatPath const *, CombatPathManager::QueuedPathData, ::BSTScatterTableDefaultKVStorage>::SetValue(CombatPathManager::QueuedPathData const &);
template bool CombatPathRequest<CombatPathingRequestStandard>::Start(CombatPath *);
template BSTArrayConstIterator<float> BSTArray<float, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<BSTTuple<BGSWorldLocation, float>> BSTArray<BSTTuple<BGSWorldLocation, float>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSPathingGoal> BSTArray<BSPathingGoal, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<float> BSTArray<float, BSScrapArrayAllocator>::end() const;
template BSTArrayConstIterator<BSTTuple<BGSWorldLocation, float>> BSTArray<BSTTuple<BGSWorldLocation, float>, BSTArrayHeapAllocator>::end() const;
template BSTArrayConstIterator<BSPathingGoal> BSTArray<BSPathingGoal, BSScrapArrayAllocator>::end() const;
