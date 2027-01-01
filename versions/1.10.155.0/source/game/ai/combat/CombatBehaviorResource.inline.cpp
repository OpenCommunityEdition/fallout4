// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorResource.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatBehaviorAcquireResource;
class __declspec(dllexport) CombatBehaviorResource;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/combat/combatbehaviorresource.h"
#include "game/ai/combat/combatbehaviorthread.h"

template unsigned int BSTArray<BSTTuple<unsigned int, CombatBehaviorThread *>, BSTArrayHeapAllocator>::Add<unsigned int, CombatBehaviorThread *>(unsigned int, CombatBehaviorThread *);
template void BSTArray<BSTTuple<unsigned int, CombatBehaviorThread *>, BSTArrayHeapAllocator>::ConstructItems<BSTTuple<unsigned int, CombatBehaviorThread *> const &>(unsigned int, unsigned int, BSTTuple<unsigned int, CombatBehaviorThread *> const &);
template void BSTArray<BSTTuple<unsigned int, CombatBehaviorThread *>, BSTArrayHeapAllocator>::ConstructItems<unsigned int, CombatBehaviorThread *>(unsigned int, unsigned int, unsigned int, CombatBehaviorThread *);
template unsigned int Find<BSTTuple<unsigned int, CombatBehaviorThread *>, TupleUtils::SecondObjectComparisonFunctor<unsigned int, CombatBehaviorThread *>, BSTArrayHeapAllocator, CombatBehaviorThread *>(BSTArray<BSTTuple<unsigned int, CombatBehaviorThread *>, BSTArrayHeapAllocator> const &, CombatBehaviorThread *const &, unsigned int, TupleUtils::SecondObjectComparisonFunctor<unsigned int, CombatBehaviorThread *> const &);
template unsigned int FindFirstGreaterEqualSorted<BSTTuple<unsigned int, CombatBehaviorThread *>, TupleUtils::FirstObjectSortingFunctor<unsigned int, CombatBehaviorThread *>, BSTArrayHeapAllocator, BSTTuple<unsigned int, CombatBehaviorThread *>>(BSTArray<BSTTuple<unsigned int, CombatBehaviorThread *>, BSTArrayHeapAllocator> const &, BSTTuple<unsigned int, CombatBehaviorThread *> const &, TupleUtils::FirstObjectSortingFunctor<unsigned int, CombatBehaviorThread *> const &);
template unsigned int FindFirstGreaterEqualSorted<BSTTuple<unsigned int, CombatBehaviorThread *>, TupleUtils::FirstObjectSortingFunctor<unsigned int, CombatBehaviorThread *>, BSTArrayHeapAllocator, BSTTuple<unsigned int, CombatBehaviorThread *>>(BSTArray<BSTTuple<unsigned int, CombatBehaviorThread *>, BSTArrayHeapAllocator> const &, BSTTuple<unsigned int, CombatBehaviorThread *> const &, TupleUtils::FirstObjectSortingFunctor<unsigned int, CombatBehaviorThread *> const &, bool &);
template bool RemoveFirstEqual<BSTTuple<unsigned int, CombatBehaviorThread *>, TupleUtils::SecondObjectComparisonFunctor<unsigned int, CombatBehaviorThread *>, BSTArrayHeapAllocator, CombatBehaviorThread *>(BSTArray<BSTTuple<unsigned int, CombatBehaviorThread *>, BSTArrayHeapAllocator> &, CombatBehaviorThread *const &, TupleUtils::SecondObjectComparisonFunctor<unsigned int, CombatBehaviorThread *> const &);
template unsigned int SortedInsert<BSTTuple<unsigned int, CombatBehaviorThread *>, TupleUtils::FirstObjectSortingFunctor<unsigned int, CombatBehaviorThread *>, BSTArrayHeapAllocator>(BSTArray<BSTTuple<unsigned int, CombatBehaviorThread *>, BSTArrayHeapAllocator> &, BSTTuple<unsigned int, CombatBehaviorThread *> const &, TupleUtils::FirstObjectSortingFunctor<unsigned int, CombatBehaviorThread *> const &);
template BSTArray<CombatBehaviorThread *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTTuple<unsigned int, CombatBehaviorThread *>, BSTArrayHeapAllocator>::BSTArray();
template BSTTuple<unsigned int, CombatBehaviorThread *>::BSTTuple(unsigned int const &, CombatBehaviorThread *const &);
template BSTTuple<unsigned int, CombatBehaviorThread *>::BSTTuple(BSTTuple<unsigned int, CombatBehaviorThread *> const &);
template BSTTuple<unsigned int, CombatBehaviorThread *>::BSTTuple();
template TupleUtils::FirstObjectSortingFunctor<unsigned int, CombatBehaviorThread *>::FirstObjectSortingFunctor();
template TupleUtils::SecondObjectComparisonFunctor<unsigned int, CombatBehaviorThread *>::SecondObjectComparisonFunctor();
template BSTArray<BSTTuple<unsigned int, CombatBehaviorThread *>, BSTArrayHeapAllocator>::~BSTArray();
template BSTTuple<unsigned int, CombatBehaviorThread *> & BSTArray<BSTTuple<unsigned int, CombatBehaviorThread *>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<unsigned int, CombatBehaviorThread *> const & BSTArray<BSTTuple<unsigned int, CombatBehaviorThread *>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template int TupleUtils::FirstObjectSortingFunctor<unsigned int, CombatBehaviorThread *>::operator()(BSTTuple<unsigned int, CombatBehaviorThread *> const &, BSTTuple<unsigned int, CombatBehaviorThread *> const &) const;
template bool TupleUtils::SecondObjectComparisonFunctor<unsigned int, CombatBehaviorThread *>::operator()(BSTTuple<unsigned int, CombatBehaviorThread *> const &, CombatBehaviorThread *const &) const;
template unsigned int BSTArray<BSTTuple<unsigned int, CombatBehaviorThread *>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTTuple<unsigned int, CombatBehaviorThread *>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<unsigned int, CombatBehaviorThread *>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<unsigned int, CombatBehaviorThread *>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTTuple<unsigned int, CombatBehaviorThread *> & BSTArray<BSTTuple<unsigned int, CombatBehaviorThread *>, BSTArrayHeapAllocator>::GetLast();
template bool BSTArray<BSTTuple<unsigned int, CombatBehaviorThread *>, BSTArrayHeapAllocator>::Insert(unsigned int, BSTTuple<unsigned int, CombatBehaviorThread *> const &);
template bool BSTArray<BSTTuple<unsigned int, CombatBehaviorThread *>, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template void BSTArray<BSTTuple<unsigned int, CombatBehaviorThread *>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTTuple<unsigned int, CombatBehaviorThread *>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template bool BSTArray<BSTTuple<unsigned int, CombatBehaviorThread *>, BSTArrayHeapAllocator>::SetSize(unsigned int);
