// The inline functions and templates of headers that the original's compiler wrote out for CombatPathUtilities.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace CombatMathUtilities { class __declspec(dllexport) LineSegment; }

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bsmain/bspointerhandle.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingstart.h"
#include "bspathfinding/bsvirtualpathingnode.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatutilities.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/tesforms/world/bgsworldlocation.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>, BSTArrayHeapAllocator>::BSTArray(BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator> const &);
template BSTArray<BSTTuple<BGSWorldLocation, float>, BSTArrayHeapAllocator>::BSTArray(BSTArray<BSTTuple<BGSWorldLocation, float>, BSScrapArrayAllocator> const &);
template unsigned int BSTArray<BSTTuple3<unsigned int, float, NiPoint3>, BSTArrayHeapAllocator>::Add<unsigned int, float, NiPoint3>(unsigned int, float, NiPoint3);
template unsigned int BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>>::Add<BSPathingLocation, unsigned char>(BSPathingLocation, unsigned char);
template float CombatUtilities::CalculateDistance<CombatHandlePtr<Actor>, CombatHandlePtr<Actor>>(CombatHandlePtr<Actor> const &, CombatHandlePtr<Actor> const &);
template bool CombatUtilities::CheckDistanceCloser<NiPoint3, NiPoint3, NiPoint3>(NiPoint3 const &, NiPoint3 const &, NiPoint3 const &);
template void BSTArray<BSTTuple3<unsigned int, float, NiPoint3>, BSTArrayHeapAllocator>::ConstructItems<BSTTuple3<unsigned int, float, NiPoint3> const &>(unsigned int, unsigned int, BSTTuple3<unsigned int, float, NiPoint3> const &);
template void BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>, BSTArrayHeapAllocator>::ConstructItems<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float> const &>(unsigned int, unsigned int, BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float> const &);
template void BSTArray<BSTTuple<BGSWorldLocation, float>, BSTArrayHeapAllocator>::ConstructItems<BSTTuple<BGSWorldLocation, float> const &>(unsigned int, unsigned int, BSTTuple<BGSWorldLocation, float> const &);
template void BSTArray<BSTTuple<NiPoint3, float>, BSScrapArrayAllocator>::ConstructItems<BSTTuple<NiPoint3, float> const &>(unsigned int, unsigned int, BSTTuple<NiPoint3, float> const &);
template void BSTArray<BSTTuple3<unsigned int, float, NiPoint3>, BSTArrayHeapAllocator>::ConstructItems<unsigned int, float, NiPoint3>(unsigned int, unsigned int, unsigned int, float, NiPoint3);
template void BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>>::ConstructItems<BSPathingLocation, unsigned char>(unsigned int, unsigned int, BSPathingLocation, unsigned char);
template unsigned int FindFirstGreaterEqualSorted<BSTTuple<NiPoint3, float>, TupleUtils::SecondObjectSortingFunctor<NiPoint3, float>, BSScrapArrayAllocator, BSTTuple<NiPoint3, float>>(BSTArray<BSTTuple<NiPoint3, float>, BSScrapArrayAllocator> const &, BSTTuple<NiPoint3, float> const &, TupleUtils::SecondObjectSortingFunctor<NiPoint3, float> const &);
template unsigned int FindFirstGreaterEqualSorted<BSTTuple<NiPoint3, float>, TupleUtils::SecondObjectSortingFunctor<NiPoint3, float>, BSScrapArrayAllocator, BSTTuple<NiPoint3, float>>(BSTArray<BSTTuple<NiPoint3, float>, BSScrapArrayAllocator> const &, BSTTuple<NiPoint3, float> const &, TupleUtils::SecondObjectSortingFunctor<NiPoint3, float> const &, bool &);
template unsigned int SortedInsert<BSTTuple<NiPoint3, float>, TupleUtils::SecondObjectSortingFunctor<NiPoint3, float>, BSScrapArrayAllocator>(BSTArray<BSTTuple<NiPoint3, float>, BSScrapArrayAllocator> &, BSTTuple<NiPoint3, float> const &, TupleUtils::SecondObjectSortingFunctor<NiPoint3, float> const &);
template BSTTuple3<unsigned int, float, NiPoint3> && std::move<BSTTuple3<unsigned int, float, NiPoint3> &>(BSTTuple3<unsigned int, float, NiPoint3> &);
template BSTArray<float, BSTArrayHeapAllocator>::BSTArray(BSTArray<float, BSTArrayHeapAllocator> const &);
template BSTArray<BSTTuple3<unsigned int, float, NiPoint3>, BSTArrayHeapAllocator>::BSTArray(BSTArray<BSTTuple3<unsigned int, float, NiPoint3>, BSTArrayHeapAllocator> const &);
template BSTArray<BSTTuple3<unsigned int, float, NiPoint3>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>, BSTArrayHeapAllocator>::BSTArray(BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>, BSTArrayHeapAllocator> const &);
template BSTArray<BSTTuple<BGSWorldLocation, float>, BSTArrayHeapAllocator>::BSTArray(BSTArray<BSTTuple<BGSWorldLocation, float>, BSTArrayHeapAllocator> const &);
template BSTArray<BSTTuple<BGSWorldLocation, float>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTTuple3<unsigned int, float, NiPoint3>>::BSTArrayConstIterator(BSTTuple3<unsigned int, float, NiPoint3> const *);
template BSTTuple3<unsigned int, float, NiPoint3>::BSTTuple3(unsigned int const &, float const &, NiPoint3 const &);
template BSTTuple3<unsigned int, float, NiPoint3>::BSTTuple3(BSTTuple3<unsigned int, float, NiPoint3> const &);
template BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>::BSTTuple(BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float> const &);
template BSTTuple<BGSWorldLocation, float>::BSTTuple(BSTTuple<BGSWorldLocation, float> const &);
template BSTTuple<NiPoint3, float>::BSTTuple(BSTTuple<NiPoint3, float> const &);
template BSTArray<BSTTuple3<unsigned int, float, NiPoint3>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTTuple<BGSWorldLocation, float>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTTuple3<unsigned int, float, NiPoint3>>::~BSTArrayConstIterator();
template BSTTuple3<unsigned int, float, NiPoint3> & BSTTuple3<unsigned int, float, NiPoint3>::operator=(BSTTuple3<unsigned int, float, NiPoint3> &&);
template bool BSTArrayConstIterator<BSTTuple3<unsigned int, float, NiPoint3>>::operator!=(BSTArrayConstIterator<BSTTuple3<unsigned int, float, NiPoint3>> const &) const;
template BSTTuple3<unsigned int, float, NiPoint3> & BSTArray<BSTTuple3<unsigned int, float, NiPoint3>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple3<unsigned int, float, NiPoint3> const & BSTArray<BSTTuple3<unsigned int, float, NiPoint3>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float> const & BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSTTuple<BGSWorldLocation, float> const & BSTArray<BSTTuple<BGSWorldLocation, float>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSTTuple<NiPoint3, float> const & BSTArray<BSTTuple<NiPoint3, float>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template unsigned int BSTArray<BSTTuple3<unsigned int, float, NiPoint3>, BSTArrayHeapAllocator>::Add(BSTTuple3<unsigned int, float, NiPoint3> const &);
template unsigned int BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>, BSTArrayHeapAllocator>::Add(BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float> const &);
template unsigned int BSTArray<BSTTuple<BGSWorldLocation, float>, BSTArrayHeapAllocator>::Add(BSTTuple<BGSWorldLocation, float> const &);
template unsigned int BSTArray<BSTTuple3<unsigned int, float, NiPoint3>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<BGSWorldLocation, float>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSPathingStart, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<BSTTuple3<unsigned int, float, NiPoint3>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple3<unsigned int, float, NiPoint3>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSPathingStart const & BSTArray<BSPathingStart, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool BSTArray<BSTTuple3<unsigned int, float, NiPoint3>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTTuple<BGSWorldLocation, float>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTTuple3<unsigned int, float, NiPoint3>, BSTArrayHeapAllocator>::Insert(unsigned int, BSTTuple3<unsigned int, float, NiPoint3> const &);
template bool BSTArray<BSTTuple<NiPoint3, float>, BSScrapArrayAllocator>::Insert(unsigned int, BSTTuple<NiPoint3, float> const &);
template bool BSTArray<BSTTuple3<unsigned int, float, NiPoint3>, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template bool BSTArray<BSTTuple<NiPoint3, float>, BSScrapArrayAllocator>::InsertUninitialized(unsigned int);
template void BSTTuple3<unsigned int, float, NiPoint3>::Set(BSTTuple3<unsigned int, float, NiPoint3> &&);
template void BSTTuple<unsigned int, float>::Set(BSTTuple<unsigned int, float> &&);
template BSTArrayConstIterator<BSTTuple3<unsigned int, float, NiPoint3>> BSTArray<BSTTuple3<unsigned int, float, NiPoint3>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>> BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>> BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSTTuple<BGSWorldLocation, float>> BSTArray<BSTTuple<BGSWorldLocation, float>, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<BSTTuple3<unsigned int, float, NiPoint3>> BSTArray<BSTTuple3<unsigned int, float, NiPoint3>, BSTArrayHeapAllocator>::end() const;
template BSTArrayConstIterator<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>> BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator>::end() const;
template BSTArrayConstIterator<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>> BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>, BSTArrayHeapAllocator>::end() const;
template BSTArrayConstIterator<BSTTuple<BGSWorldLocation, float>> BSTArray<BSTTuple<BGSWorldLocation, float>, BSScrapArrayAllocator>::end() const;
