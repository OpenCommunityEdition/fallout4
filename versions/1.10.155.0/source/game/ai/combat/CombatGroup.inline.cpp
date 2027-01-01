// The inline functions and templates of headers that the original's compiler wrote out for CombatGroup.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSPrecisionTimer;
namespace CombatMathUtilities { class __declspec(dllexport) Box; }
class __declspec(dllexport) BGSWorldLocation;

#include "bscore/bsprecisiontimer.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bsttuple.h"
#include "bspathfinding/bspathinglosgridmap.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/combat/combatdelegate.h"
#include "game/ai/combat/combatevent.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatgroup.local.h"
#include "game/ai/combat/combatmathutilities.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/tesforms/world/bgsworldlocation.h"

template unsigned int BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Add<unsigned int, unsigned int, float>(unsigned int, unsigned int, float);
template unsigned int BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>::Add<float, BGSWorldLocation>(float, BGSWorldLocation);
template unsigned int BSTArray<NiPoint3, BSScrapArrayAllocator>::Add<NiPoint3A>(NiPoint3A);
template unsigned int ArrayPartitionRecursive<BSTTuple<float, BGSWorldLocation>, TupleUtils::FirstObjectSortingFunctor<float, BGSWorldLocation>, BSScrapArrayAllocator>(BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator> &, TupleUtils::FirstObjectSortingFunctor<float, BGSWorldLocation> const &, unsigned int, unsigned int);
template void ArrayQuickSortRecursive<BSTTuple<float, BGSWorldLocation>, TupleUtils::FirstObjectSortingFunctor<float, BGSWorldLocation>, BSScrapArrayAllocator>(BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator> &, TupleUtils::FirstObjectSortingFunctor<float, BGSWorldLocation> const &, unsigned int, unsigned int);
template void BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>::ConstructItems<float, BGSWorldLocation>(unsigned int, unsigned int, float, BGSWorldLocation);
template void BSTArray<NiPoint3, BSScrapArrayAllocator>::ConstructItems<NiPoint3A>(unsigned int, unsigned int, NiPoint3A);
template bool CombatEventSource::IsEventRegistered<CombatActorKilledEvent const>() const;
template bool CombatEventSource::IsEventRegistered<CombatGroupMergedEvent const>() const;
template bool CombatEventSource::Notify<CombatActorKilledEvent>(CombatActorKilledEvent const &);
template bool CombatEventSource::Notify<CombatGroupMergedEvent>(CombatGroupMergedEvent const &);
template bool CombatEventSource::NotifyInternal<CombatActorKilledEvent const>(CombatActorKilledEvent const &);
template bool CombatEventSource::NotifyInternal<CombatGroupMergedEvent const>(CombatGroupMergedEvent const &);
template void QuickSort<BSTTuple<float, BGSWorldLocation>, TupleUtils::FirstObjectSortingFunctor<float, BGSWorldLocation>, BSScrapArrayAllocator>(BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator> &, TupleUtils::FirstObjectSortingFunctor<float, BGSWorldLocation> const &);
template BSScrapArray<float>::BSScrapArray(unsigned int);
template BSScrapArray<BSTTuple<float, BGSWorldLocation>>::BSScrapArray<BSTTuple<float, BGSWorldLocation>>();
template BSScrapArray<ClusterMember>::BSScrapArray(unsigned int);
template BSScrapArray<CombatStrengthActorData>::BSScrapArray(unsigned int);
template BSTArray<float, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>::BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>();
template BSTArray<ClusterMember, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArrayConstIterator<CombatStrengthActorData>::BSTArrayConstIterator(CombatStrengthActorData const *);
template BSTArrayIterator<CombatStrengthActorData>::BSTArrayIterator(CombatStrengthActorData *);
template BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>();
template BSTTuple3<unsigned int, unsigned int, float>::BSTTuple3(unsigned int const &, unsigned int const &, float const &);
template BSTTuple<float, BGSWorldLocation>::BSTTuple(float const &, BGSWorldLocation const &);
template TupleUtils::FirstObjectSortingFunctor<float, BGSWorldLocation>::FirstObjectSortingFunctor<float, BGSWorldLocation>();
template BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator::Iterator(BSTTuple3<unsigned int, unsigned int, float> *, BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Page *);
template BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator::Iterator(BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator const &);
template BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Page::Page(BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Page **&);
template BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>::~BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>();
template BSTArray<ClusterMember, BSScrapArrayAllocator>::~BSTArray<ClusterMember, BSScrapArrayAllocator>();
template BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>::~BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>();
template BSTArrayConstIterator<CombatStrengthActorData>::~BSTArrayConstIterator<CombatStrengthActorData>();
template BSTArrayIterator<CombatStrengthActorData>::~BSTArrayIterator<CombatStrengthActorData>();
template BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::~BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>();
template bool BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator::operator==(BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator const &) const;
template bool BSTArrayConstIterator<CombatStrengthActorData>::operator!=(BSTArrayConstIterator<CombatStrengthActorData> const &) const;
template bool BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator::operator!=(BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator const &) const;
template BSTTuple<float, BGSWorldLocation> & BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>::operator[](unsigned int);
template ClusterMember & BSTArray<ClusterMember, BSScrapArrayAllocator>::operator[](unsigned int);
template ClusterMember const & BSTArray<ClusterMember, BSScrapArrayAllocator>::operator[](unsigned int) const;
template CombatStrengthActorData & BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>::operator[](unsigned int);
template CombatStrengthActorData const & BSTArrayConstIterator<CombatStrengthActorData>::operator*() const;
template CombatStrengthActorData & BSTArrayIterator<CombatStrengthActorData>::operator*() const;
template BSPathingLOSGridMap & BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount>::operator*() const;
template BSTTuple3<unsigned int, unsigned int, float> & BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator::operator*();
template BSTArrayConstIterator<CombatStrengthActorData> & BSTArrayConstIterator<CombatStrengthActorData>::operator++();
template BSTArrayIterator<CombatStrengthActorData> & BSTArrayIterator<CombatStrengthActorData>::operator++();
template BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator & BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator::operator++();
template void CombatDelegate<void (CombatActorKilledEvent const &)>::operator()(CombatActorKilledEvent const &) const;
template void CombatDelegate<void (CombatGroupMergedEvent const &)>::operator()(CombatGroupMergedEvent const &) const;
template int TupleUtils::FirstObjectSortingFunctor<float, BGSWorldLocation>::operator()(BSTTuple<float, BGSWorldLocation> const &, BSTTuple<float, BGSWorldLocation> const &) const;
template unsigned int BSTArray<unsigned int, BSScrapArrayAllocator>::AddN(unsigned int const &, unsigned int);
template unsigned int BSTArray<float, BSScrapArrayAllocator>::AddN(float const &, unsigned int);
template unsigned int BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<ClusterMember, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>::AddUninitialized();
template BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Begin() const;
template void BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<ClusterMember, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>::Clear(bool);
template void BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Clear(bool);
template void BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<ClusterMember, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::End() const;
template CombatStrengthActorData const & BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>::GetAt(unsigned int) const;
template BSTTuple<float, BGSWorldLocation> & BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>::GetLast();
template bool BSTArray<ClusterMember, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template char const * BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::PageEnd(BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Page const *);
template BSTTuple3<unsigned int, unsigned int, float> const * BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::PageEndT(BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Page const *);
template bool BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::QEmpty() const;
template unsigned int BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::QSize() const;
template void BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::RemoveHeadPage(bool);
template void * BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Reserve();
template bool BSTArray<float, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template void BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template BSTArrayIterator<CombatStrengthActorData> BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>::begin();
template BSTArrayConstIterator<CombatStrengthActorData> BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>::begin() const;
template BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::begin() const;
template BSTArrayIterator<CombatStrengthActorData> BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>::end();
template BSTArrayConstIterator<CombatStrengthActorData> BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>::end() const;
template BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::end() const;
