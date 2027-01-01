// The inline functions and templates of headers that the original's compiler wrote out for CombatGroup.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSPrecisionTimer;
namespace CombatMathUtilities { class __declspec(dllexport) Box; }
class __declspec(dllexport) CombatCluster;
class __declspec(dllexport) CombatGroup;
class __declspec(dllexport) CombatActor;
class __declspec(dllexport) CombatTarget;
class __declspec(dllexport) CombatSearchLocation;
class __declspec(dllexport) BGSWorldLocation;
class __declspec(dllexport) BSAutoReadAndWriteLock;

#include "bscore/bsprecisiontimer.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bsttuple.h"
#include "bspathfinding/bspathinglosgridmap.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/combat/combatdelegate.h"
#include "game/ai/combat/combatevent.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatgroup.local.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatobject.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/world/bgsworldlocation.h"
#ifdef BETAVERSION
#include "bscore/bstarrayalg.h"
#endif

template unsigned int BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Add<unsigned int, unsigned int, float>(unsigned int, unsigned int, float);
template unsigned int BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>::Add<float, BGSWorldLocation>(float, BGSWorldLocation);
template unsigned int BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator>::Add<CombatCluster *>(CombatCluster *);
template unsigned int BSTArray<NiPoint3, BSScrapArrayAllocator>::Add<NiPoint3A>(NiPoint3A);
template unsigned int ArrayPartitionRecursive<BSTTuple<float, BGSWorldLocation>, TupleUtils::FirstObjectSortingFunctor<float, BGSWorldLocation>, BSScrapArrayAllocator>(BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator> &, TupleUtils::FirstObjectSortingFunctor<float, BGSWorldLocation> const &, unsigned int, unsigned int);
template void ArrayQuickSortRecursive<BSTTuple<float, BGSWorldLocation>, TupleUtils::FirstObjectSortingFunctor<float, BGSWorldLocation>, BSScrapArrayAllocator>(BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator> &, TupleUtils::FirstObjectSortingFunctor<float, BGSWorldLocation> const &, unsigned int, unsigned int);
template void BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>::ConstructItems<CombatSearchDoor const &>(unsigned int, unsigned int, CombatSearchDoor const &);
template void BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::ConstructItems<CombatSearchLocation const &>(unsigned int, unsigned int, CombatSearchLocation const &);
template void BSTArray<CombatTarget, BSTArrayHeapAllocator>::ConstructItems<CombatTarget const &>(unsigned int, unsigned int, CombatTarget const &);
template void BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>::ConstructItems<float, BGSWorldLocation>(unsigned int, unsigned int, float, BGSWorldLocation);
template void BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator>::ConstructItems<CombatCluster *>(unsigned int, unsigned int, CombatCluster *);
template void BSTArray<NiPoint3, BSScrapArrayAllocator>::ConstructItems<NiPoint3A>(unsigned int, unsigned int, NiPoint3A);
template bool BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::CopyTo<CombatSearchLocation, BSTArrayHeapAllocator>(BSTArray<CombatSearchLocation, BSTArrayHeapAllocator> &) const;
template bool BSTArray<CombatTarget, BSTArrayHeapAllocator>::CopyTo<CombatTarget, BSTArrayHeapAllocator>(BSTArray<CombatTarget, BSTArrayHeapAllocator> &) const;
template bool CombatEventSource::IsEventRegistered<CombatActorKilledEvent const>() const;
template bool CombatEventSource::IsEventRegistered<CombatGroupMergedEvent const>() const;
template void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load<CombatCluster>(BGSLoadGameBuffer *, NiPointer<CombatCluster> &);
template bool CombatEventSource::Notify<CombatActorKilledEvent>(CombatActorKilledEvent const &);
template bool CombatEventSource::Notify<CombatGroupMergedEvent>(CombatGroupMergedEvent const &);
template bool CombatEventSource::NotifyInternal<CombatActorKilledEvent const>(CombatActorKilledEvent const &);
template bool CombatEventSource::NotifyInternal<CombatGroupMergedEvent const>(CombatGroupMergedEvent const &);
template void QuickSort<BSTTuple<float, BGSWorldLocation>, TupleUtils::FirstObjectSortingFunctor<float, BGSWorldLocation>, BSScrapArrayAllocator>(BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator> &, TupleUtils::FirstObjectSortingFunctor<float, BGSWorldLocation> const &);
template CombatMember && std::move<CombatMember &>(CombatMember &);
template CombatSearchLocation && std::move<CombatSearchLocation &>(CombatSearchLocation &);
template CombatTarget && std::move<CombatTarget &>(CombatTarget &);
template AutoRegisterCombatObject<CombatCluster>::AutoRegisterCombatObject<CombatCluster>();
template AutoRegisterCreator<CombatCluster, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template BSScrapArray<float>::BSScrapArray(unsigned int);
template BSScrapArray<BSTTuple<float, BGSWorldLocation>>::BSScrapArray<BSTTuple<float, BGSWorldLocation>>();
template BSScrapArray<ClusterMember>::BSScrapArray(unsigned int);
template BSScrapArray<CombatStrengthActorData>::BSScrapArray(unsigned int);
template BSTArray<float, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>::BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>();
template BSTArray<ClusterMember, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>::BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>();
template BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator>::BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator>();
template BSTArray<CombatMember, BSTArrayHeapAllocator>::BSTArray<CombatMember, BSTArrayHeapAllocator>();
template BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>();
template BSTArray<CombatTarget, BSTArrayHeapAllocator>::BSTArray<CombatTarget, BSTArrayHeapAllocator>();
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
template BSTDerivedCreator<CombatCluster, CombatObjectBase>::BSTDerivedCreator<CombatCluster, CombatObjectBase>();
template BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>();
template BSTTuple3<unsigned int, unsigned int, float>::BSTTuple3(unsigned int const &, unsigned int const &, float const &);
template BSTTuple<float, BGSWorldLocation>::BSTTuple(float const &, BGSWorldLocation const &);
template TupleUtils::FirstObjectSortingFunctor<float, BGSWorldLocation>::FirstObjectSortingFunctor<float, BGSWorldLocation>();
template NiPointer<CombatCluster>::NiPointer(NiPointer<CombatCluster> const &);
template NiPointer<CombatCluster>::NiPointer(CombatCluster *);
template NiPointer<CombatCluster>::NiPointer<CombatCluster>();
template NiPointer<CombatGroupDetectionListener>::NiPointer<CombatGroupDetectionListener>();
template BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator::Iterator(BSTTuple3<unsigned int, unsigned int, float> *, BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Page *);
template BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator::Iterator(BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator const &);
template BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Page::Page(BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Page **&);
template AutoRegisterCombatObject<CombatCluster>::~AutoRegisterCombatObject<CombatCluster>();
template AutoRegisterCreator<CombatCluster, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator<CombatCluster, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>::~BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>();
template BSTArray<ClusterMember, BSScrapArrayAllocator>::~BSTArray<ClusterMember, BSScrapArrayAllocator>();
template BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>::~BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>();
template BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>::~BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>();
template BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator>::~BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator>();
template BSTArray<CombatMember, BSTArrayHeapAllocator>::~BSTArray<CombatMember, BSTArrayHeapAllocator>();
template BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::~BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>();
template BSTArray<CombatTarget, BSTArrayHeapAllocator>::~BSTArray<CombatTarget, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<CombatSearchDoor>::~BSTArrayConstIterator<CombatSearchDoor>();
template BSTArrayConstIterator<CombatStrengthActorData>::~BSTArrayConstIterator<CombatStrengthActorData>();
template BSTArrayConstIterator<NiPointer<CombatCluster>>::~BSTArrayConstIterator<NiPointer<CombatCluster>>();
template BSTArrayConstIterator<CombatMember>::~BSTArrayConstIterator<CombatMember>();
template BSTArrayConstIterator<CombatSearchLocation>::~BSTArrayConstIterator<CombatSearchLocation>();
template BSTArrayConstIterator<CombatTarget>::~BSTArrayConstIterator<CombatTarget>();
template BSTArrayIterator<CombatStrengthActorData>::~BSTArrayIterator<CombatStrengthActorData>();
template BSTArrayIterator<NiPointer<CombatCluster>>::~BSTArrayIterator<NiPointer<CombatCluster>>();
template BSTArrayIterator<CombatMember>::~BSTArrayIterator<CombatMember>();
template BSTArrayIterator<CombatTarget>::~BSTArrayIterator<CombatTarget>();
template BSTDerivedCreator<CombatCluster, CombatObjectBase>::~BSTDerivedCreator<CombatCluster, CombatObjectBase>();
template BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::~BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>();
template NiPointer<CombatCluster>::~NiPointer<CombatCluster>();
template NiPointer<CombatGroupDetectionListener>::~NiPointer<CombatGroupDetectionListener>();
template NiPointer<CombatCluster> & NiPointer<CombatCluster>::operator=(NiPointer<CombatCluster> const &);
template NiPointer<CombatCluster> & NiPointer<CombatCluster>::operator=(CombatCluster *);
template NiPointer<CombatGroupDetectionListener> & NiPointer<CombatGroupDetectionListener>::operator=(CombatGroupDetectionListener *);
template bool BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator::operator==(BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator const &) const;
template bool BSTArrayConstIterator<CombatSearchDoor>::operator!=(BSTArrayConstIterator<CombatSearchDoor> const &) const;
template bool BSTArrayConstIterator<CombatStrengthActorData>::operator!=(BSTArrayConstIterator<CombatStrengthActorData> const &) const;
template bool BSTArrayConstIterator<NiPointer<CombatCluster>>::operator!=(BSTArrayConstIterator<NiPointer<CombatCluster>> const &) const;
template bool BSTArrayConstIterator<CombatMember>::operator!=(BSTArrayConstIterator<CombatMember> const &) const;
template bool BSTArrayConstIterator<CombatSearchLocation>::operator!=(BSTArrayConstIterator<CombatSearchLocation> const &) const;
template bool BSTArrayConstIterator<CombatTarget>::operator!=(BSTArrayConstIterator<CombatTarget> const &) const;
template bool NiPointer<CombatCluster>::operator!=(CombatCluster *) const;
template bool BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator::operator!=(BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator const &) const;
template BSTTuple<float, BGSWorldLocation> & BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>::operator[](unsigned int);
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
template BSPathingLOSGridMap & BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount>::operator*() const;
template CombatCluster & NiPointer<CombatCluster>::operator*() const;
template BSTTuple3<unsigned int, unsigned int, float> & BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator::operator*();
template BSTArrayConstIterator<CombatSearchDoor> & BSTArrayConstIterator<CombatSearchDoor>::operator++();
template BSTArrayConstIterator<CombatStrengthActorData> & BSTArrayConstIterator<CombatStrengthActorData>::operator++();
template BSTArrayConstIterator<NiPointer<CombatCluster>> & BSTArrayConstIterator<NiPointer<CombatCluster>>::operator++();
template BSTArrayConstIterator<CombatSearchLocation> & BSTArrayConstIterator<CombatSearchLocation>::operator++();
template BSTArrayConstIterator<CombatTarget> & BSTArrayConstIterator<CombatTarget>::operator++();
template BSTArrayIterator<CombatStrengthActorData> & BSTArrayIterator<CombatStrengthActorData>::operator++();
template BSTArrayIterator<NiPointer<CombatCluster>> & BSTArrayIterator<NiPointer<CombatCluster>>::operator++();
template BSTArrayIterator<CombatMember> & BSTArrayIterator<CombatMember>::operator++();
template BSTArrayIterator<CombatTarget> & BSTArrayIterator<CombatTarget>::operator++();
template BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator & BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator::operator++();
template void CombatDelegate<void (CombatActorKilledEvent const &)>::operator()(CombatActorKilledEvent const &) const;
template void CombatDelegate<void (CombatGroupMergedEvent const &)>::operator()(CombatGroupMergedEvent const &) const;
template int TupleUtils::FirstObjectSortingFunctor<float, BGSWorldLocation>::operator()(BSTTuple<float, BGSWorldLocation> const &, BSTTuple<float, BGSWorldLocation> const &) const;
template CombatCluster * NiPointer<CombatCluster>::Acquire(CombatCluster *);
template CombatGroupDetectionListener * NiPointer<CombatGroupDetectionListener>::Acquire(CombatGroupDetectionListener *);
template unsigned int BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>::Add(CombatSearchDoor const &);
template unsigned int BSTArray<CombatMember, BSTArrayHeapAllocator>::Add(CombatMember &&);
template unsigned int BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::Add(CombatSearchLocation &&);
template unsigned int BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::Add(CombatSearchLocation const &);
template unsigned int BSTArray<CombatTarget, BSTArrayHeapAllocator>::Add(CombatTarget &&);
template unsigned int BSTArray<CombatTarget, BSTArrayHeapAllocator>::Add(CombatTarget const &);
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
template BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Begin() const;
template void BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<ClusterMember, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<CombatMember, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<CombatTarget, BSTArrayHeapAllocator>::Clear(bool);
template void BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Clear(bool);
template void BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template CombatObjectBase * BSTDerivedCreator<CombatCluster, CombatObjectBase>::Create() const;
template void BSTDerivedCreator<CombatCluster, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<ClusterMember, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatMember, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatTarget, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::End() const;
template CombatSearchDoor const & BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template CombatStrengthActorData const & BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>::GetAt(unsigned int) const;
template CombatSearchLocation const & BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template BSTTuple<float, BGSWorldLocation> & BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>::GetLast();
template bool BSTArray<ClusterMember, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTArray<CombatMember, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<CombatTarget, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template char const * BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::PageEnd(BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Page const *);
template BSTTuple3<unsigned int, unsigned int, float> const * BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::PageEndT(BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Page const *);
template unsigned int BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<CombatTarget, BSTArrayHeapAllocator>::QAllocSize() const;
template bool BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::QEmpty() const;
template unsigned int BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::QSize() const;
template void NiPointer<CombatCluster>::Release(CombatCluster *);
template void NiPointer<CombatGroupDetectionListener>::Release(CombatGroupDetectionListener *);
template void BSTArray<CombatMember, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<CombatTarget, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::RemoveHeadPage(bool);
template void * BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Reserve();
template bool BSTArray<float, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<CombatTarget, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<CombatMember, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<CombatTarget, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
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

#ifdef BETAVERSION
template bool BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>::CopyTo<CombatSearchDoor, BSTArrayHeapAllocator>(BSTArray<CombatSearchDoor, BSTArrayHeapAllocator> &) const;
template unsigned int Find<NiPointer<CombatCluster>, ArrayEqualFunctor<NiPointer<CombatCluster>, CombatCluster const *>, BSTArrayHeapAllocator, CombatCluster const *>(BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator> const &, CombatCluster const *const &, unsigned int, ArrayEqualFunctor<NiPointer<CombatCluster>, CombatCluster const *> const &);
template unsigned int Find<NiPointer<CombatCluster>, BSTArrayHeapAllocator, CombatCluster const *>(BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator> const &, CombatCluster const *const &);
template bool ArrayEqualFunctor<NiPointer<CombatCluster>, CombatCluster const *>::operator()(NiPointer<CombatCluster> const &, CombatCluster const *const &) const;
template void BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::ClearFront(bool);
#endif
