// The inline functions and templates of headers that the original's compiler wrote out for MovementControllerAI.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) MovementAgent;
#endif

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bspathfinding/imovementinterface.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementarbiter.h"
#include "bspathfinding/movementcontrollerdescription.h"
#include "bspathfinding/velocityobstacle.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstpointerandflags.h"
#include "bssystem/bstsmartpointer.h"

template unsigned int BSTArray<BSTTuple<BSFixedString, IMovementInterface *>, BSTSmallArrayHeapAllocator<176>>::Add<BSFixedString const &, IMovementInterface *>(BSFixedString const &, IMovementInterface *);
template unsigned int BSTArray<BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::Add<MovementArbiter *>(MovementArbiter *);
template unsigned int BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator>::Add<char const *, unsigned int>(char const *, unsigned int);
template void BSTSmallArrayHeapAllocator<8>::Adopt<8>(BSTSmallArrayHeapAllocator<8> &, unsigned int, unsigned int);
template void BSTSmallArrayHeapAllocator<16>::Adopt<16>(BSTSmallArrayHeapAllocator<16> &, unsigned int, unsigned int);
template void BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::ConstructItems<BSTTuple<unsigned int, unsigned int> const &>(unsigned int, unsigned int, BSTTuple<unsigned int, unsigned int> const &);
template void BSTArray<BSTTuple<BSFixedString, IMovementInterface *>, BSTSmallArrayHeapAllocator<176>>::ConstructItems<BSFixedString const &, IMovementInterface *>(unsigned int, unsigned int, BSFixedString const &, IMovementInterface *);
template void BSTArray<BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::ConstructItems<MovementArbiter *>(unsigned int, unsigned int, MovementArbiter *);
template void BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator>::ConstructItems<char const *, unsigned int>(unsigned int, unsigned int, char const *, unsigned int);
template BSScrapArray<BSTTuple<char const *, unsigned int>>::BSScrapArray(unsigned int);
template BSScrapArray<BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>>::BSScrapArray(unsigned int);
template BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSTTuple<BSFixedString, IMovementInterface *>, BSTSmallArrayHeapAllocator<176>>::BSTArray<BSTTuple<BSFixedString, IMovementInterface *>, BSTSmallArrayHeapAllocator<176>>();
template BSTArray<BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<176>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<176> *);
template BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>();
template BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>();
template BSTPointerAndFlags<BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>, 1>::BSTPointerAndFlags(BSTPointerAndFlags<BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>, 1> const &);
template BSTPointerAndFlags<BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>, 1>::BSTPointerAndFlags(BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount> const &);
template BSTPointerAndFlags<BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>, 1>::BSTPointerAndFlags(BSTPointerAndFlags<BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>, 1> const &);
template BSTPointerAndFlags<BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>, 1>::BSTPointerAndFlags(BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmallArray<BSTTuple<BSFixedString, IMovementInterface *>, 11>::BSTSmallArray<BSTTuple<BSFixedString, IMovementInterface *>, 11>();
template BSTSmallArrayHeapAllocator<176>::BSTSmallArrayHeapAllocator<176>();
template BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MovementAgent *);
template BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MovementArbiter *);
template BSTTuple<char const *, unsigned int>::BSTTuple(char const *const &, unsigned int const &);
template BSTTuple<BSFixedString, IMovementInterface *>::BSTTuple(BSFixedString const &, IMovementInterface *const &);
template TupleUtils::FirstObjectComparisonFunctor<char const *, unsigned int>::FirstObjectComparisonFunctor<char const *, unsigned int>();
template TupleUtils::FirstObjectComparisonFunctor<BSFixedString, IMovementInterface *>::FirstObjectComparisonFunctor<BSFixedString, IMovementInterface *>();
template BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator>::~BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator>();
template BSTArray<BSTTuple<BSFixedString, IMovementInterface *>, BSTSmallArrayHeapAllocator<176>>::~BSTArray<BSTTuple<BSFixedString, IMovementInterface *>, BSTSmallArrayHeapAllocator<176>>();
template BSTArray<BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::~BSTArray<BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<176>>::~BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<176>>();
template BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>();
template BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>();
template BSTPointerAndFlags<BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>, 1>::~BSTPointerAndFlags<BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>, 1>();
template BSTPointerAndFlags<BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>, 1>::~BSTPointerAndFlags<BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>, 1>();
template BSTTuple<BSFixedString, IMovementInterface *>::~BSTTuple<BSFixedString, IMovementInterface *>();
template bool BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>::operator==(MovementAgent const *) const;
template bool BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>::operator==(MovementArbiter const *) const;
template bool BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>::operator!=(MovementAgent const *) const;
template bool BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>::operator!=(MovementArbiter const *) const;
template BSTTuple<unsigned int, unsigned int> const & BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSTTuple<char const *, unsigned int> & BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTTuple<char const *, unsigned int> const & BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSTTuple<BSFixedString, IMovementInterface *> & BSTArray<BSTTuple<BSFixedString, IMovementInterface *>, BSTSmallArrayHeapAllocator<176>>::operator[](unsigned int);
template BSTTuple<BSFixedString, IMovementInterface *> const & BSTArray<BSTTuple<BSFixedString, IMovementInterface *>, BSTSmallArrayHeapAllocator<176>>::operator[](unsigned int) const;
template MovementControllerActiveSetDescription::Description const & BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<256>>::operator[](unsigned int) const;
template MovementControllerActiveSetDescription::Description const & BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<1024>>::operator[](unsigned int) const;
template BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount> & BSTArray<BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSFixedString const & BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<256>>::operator[](unsigned int) const;
template BSFixedString const & BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<64>>::operator[](unsigned int) const;
template MovementAgent * BSTPointerAndFlags<BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>, 1>::operator->() const;
template MovementArbiter * BSTPointerAndFlags<BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>, 1>::operator->() const;
template bool TupleUtils::FirstObjectComparisonFunctor<char const *, unsigned int>::operator()(BSTTuple<char const *, unsigned int> const &, char const *const &) const;
template bool TupleUtils::FirstObjectComparisonFunctor<BSFixedString, IMovementInterface *>::operator()(BSTTuple<BSFixedString, IMovementInterface *> const &, BSFixedString const &) const;
template unsigned int BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::Add(BSTTuple<unsigned int, unsigned int> const &);
template unsigned int BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<BSFixedString, IMovementInterface *>, BSTSmallArrayHeapAllocator<176>>::AddUninitialized();
template unsigned int BSTArray<BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::AddUninitialized();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<176>>::Allocate(unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<176>::Allocate(unsigned int, unsigned int);
template void BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<BSFixedString, IMovementInterface *>, BSTSmallArrayHeapAllocator<176>>::Clear(bool);
template void BSTArray<BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::Clear(bool);
template void BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<176>>::Deallocate() const;
template void BSTSmallArrayHeapAllocator<176>::Deallocate();
template void BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<BSFixedString, IMovementInterface *>, BSTSmallArrayHeapAllocator<176>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTTuple<BSFixedString, IMovementInterface *>, BSTSmallArrayHeapAllocator<176>>::MoveItems(unsigned int, unsigned int, unsigned int);
template unsigned int BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::QAllocSize() const;
template unsigned int BSTSmallArrayHeapAllocator<176>::QAllocSize() const;
template void * BSTSmallArrayHeapAllocator<176>::QBuffer();
template void const * BSTSmallArrayHeapAllocator<176>::QBuffer() const;
template bool BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTPointerAndFlags<BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>, 1>::QFlag(unsigned int) const;
template bool BSTPointerAndFlags<BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>, 1>::QFlag(unsigned int) const;
template MovementAgent * BSTPointerAndFlags<BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>, 1>::QPtr() const;
template MovementArbiter * BSTPointerAndFlags<BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>, 1>::QPtr() const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<176>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<176>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTTuple<BSFixedString, IMovementInterface *>, BSTSmallArrayHeapAllocator<176>>::Remove(unsigned int, unsigned int);
template void BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template bool BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template void BSTPointerAndFlags<BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>, 1>::SetFlag(unsigned int, bool);
template void BSTPointerAndFlags<BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>, 1>::SetFlag(unsigned int, bool);
template BSTArrayConstIterator<BSTTuple<unsigned int, unsigned int>> BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<BSTTuple<unsigned int, unsigned int>> BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::end() const;

#ifdef BETAVERSION
template bool BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::AppendTo<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>(BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator> &) const;
#endif
