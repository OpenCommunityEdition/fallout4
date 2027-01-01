// The inline functions and templates of headers that the original's compiler wrote out for ActorCause.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ActorCause;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/ai/actorcause.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSTArray<ActorCause *, BSTArrayHeapAllocator>::ConstructItems<ActorCause *const &>(unsigned int, unsigned int, ActorCause *const &);
template unsigned int Find<ActorCause *, ArrayEqualFunctor<ActorCause *, ActorCause *>, BSTArrayHeapAllocator, ActorCause *>(BSTArray<ActorCause *, BSTArrayHeapAllocator> const &, ActorCause *const &, unsigned int, ArrayEqualFunctor<ActorCause *, ActorCause *> const &);
template unsigned int Find<ActorCause *, BSTArrayHeapAllocator, ActorCause *>(BSTArray<ActorCause *, BSTArrayHeapAllocator> const &, ActorCause *const &);
template BSTArray<ActorCause *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<ActorCause *>::BSTArrayConstIterator(ActorCause *const *);
template BSTArrayConstIterator<ActorCause *>::BSTArrayConstIterator(BSTArrayConstIterator<ActorCause *> const &);
template BSTArrayIterator<ActorCause *>::BSTArrayIterator(ActorCause **);
template BSTArrayIterator<ActorCause *>::BSTArrayIterator(BSTArrayIterator<ActorCause *> const &);
template BSTArray<ActorCause *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<ActorCause *>::~BSTArrayConstIterator();
template BSTArrayIterator<ActorCause *>::~BSTArrayIterator();
template BSTArrayIterator<ActorCause *> const & BSTArrayIterator<ActorCause *>::operator=(BSTArrayIterator<ActorCause *> const &);
template bool BSTArrayConstIterator<ActorCause *>::operator!=(BSTArrayConstIterator<ActorCause *> const &) const;
template ActorCause *& BSTArray<ActorCause *, BSTArrayHeapAllocator>::operator[](unsigned int);
template ActorCause *const & BSTArray<ActorCause *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template ActorCause *& BSTArrayIterator<ActorCause *>::operator*() const;
template BSTArrayIterator<ActorCause *> & BSTArrayIterator<ActorCause *>::operator++();
template bool ArrayEqualFunctor<ActorCause *, ActorCause *>::operator()(ActorCause *const &, ActorCause *const &) const;
template unsigned int BSTArray<ActorCause *, BSTArrayHeapAllocator>::Add(ActorCause *const &);
template unsigned int BSTArray<ActorCause *, BSTArrayHeapAllocator>::AddUninitialized();
template struct Emit<int (*)(int *, int), &BSAtomicAdd>;
template struct Emit<int (*)(int *, int, int), &BSAtomicCompareExchange>;
template void BSTArray<ActorCause *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<ActorCause *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<ActorCause *, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<ActorCause *>);
template void BSTArray<ActorCause *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<ActorCause *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<ActorCause *> BSTArray<ActorCause *, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<ActorCause *>);
template BSTArrayIterator<ActorCause *> BSTArray<ActorCause *, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<ActorCause *>);
template void BSTArray<ActorCause *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<ActorCause *> BSTArray<ActorCause *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<ActorCause *> BSTArray<ActorCause *, BSTArrayHeapAllocator>::end();
