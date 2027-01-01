// The inline functions and templates of headers that the original's compiler wrote out for PathingStreamSaveLoadGame.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bspathfinding/imovementselectidle.h"
#include "bssystem/bstsmartpointer.h"

template unsigned int BSTArray<BSTTuple<BSPathingRequest *, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>>, BSScrapArrayAllocator>::Add<BSPathingRequest *, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>>(BSPathingRequest *, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>);
template void BSTArray<BSTTuple<BSPathingRequest *, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>>, BSScrapArrayAllocator>::ConstructItems<BSPathingRequest *, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>>(unsigned int, unsigned int, BSPathingRequest *, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>);
template BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount>();
template BSTTuple<BSPathingRequest *, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>>::BSTTuple(BSPathingRequest *const &, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> const &);
template TupleUtils::FirstObjectComparisonFunctor<BSPathingRequest *, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>>::FirstObjectComparisonFunctor<BSPathingRequest *, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>>();
template TupleUtils::FirstObjectComparisonFunctor<IMovementPlayIdleResult *, BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount>>::FirstObjectComparisonFunctor<IMovementPlayIdleResult *, BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount>>();
template BSTTuple<BSPathingRequest *, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>> & BSTArray<BSTTuple<BSPathingRequest *, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTTuple<BSPathingRequest *, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>> const & BSTArray<BSTTuple<BSPathingRequest *, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSTTuple<IMovementPlayIdleResult *, BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount>> & BSTArray<BSTTuple<IMovementPlayIdleResult *, BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount>>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTTuple<IMovementPlayIdleResult *, BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount>> const & BSTArray<BSTTuple<IMovementPlayIdleResult *, BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount>>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template bool TupleUtils::FirstObjectComparisonFunctor<BSPathingRequest *, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>>::operator()(BSTTuple<BSPathingRequest *, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>> const &, BSPathingRequest *const &) const;
template bool TupleUtils::FirstObjectComparisonFunctor<IMovementPlayIdleResult *, BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount>>::operator()(BSTTuple<IMovementPlayIdleResult *, BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount>> const &, IMovementPlayIdleResult *const &) const;
template unsigned int BSTArray<BSTTuple<BSPathingRequest *, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<IMovementPlayIdleResult *, BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount>>, BSScrapArrayAllocator>::AddUninitialized();
template bool BSTPathingFactoryManager<BSPathingRequest, BSTSmartPointerIntrusiveRefCount, 64>::Write(BSPathingStreamWrite &, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> const &);
