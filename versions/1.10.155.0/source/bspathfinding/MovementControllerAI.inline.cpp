// The inline functions and templates of headers that the original's compiler wrote out for MovementControllerAI.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSPathingStreamSimpleBufferRead;
class __declspec(dllexport) IMovementControllerDataTracker;
class __declspec(dllexport) MovementControllerNullDataTracker;
struct __declspec(dllexport) MovementHandlerOutputDataSmallDelta;
struct __declspec(dllexport) MovementHandlerUpdateDataLargeDelta;
struct __declspec(dllexport) MovementPathManagerUpdateData;
struct __declspec(dllexport) MovementPlannerUpdateDataLargeDelta;
struct __declspec(dllexport) MovementPlannerUpdateDataSmallDelta;
struct __declspec(dllexport) MovementUpdateDataSmallDelta;
class __declspec(dllexport) MovementAgent;
class __declspec(dllexport) MovementArbiter;
#ifdef BETAVERSION
class __declspec(dllexport) MovementControllerAI;
#endif

#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bspathfinding/bspathingstreamsimplebuffer.h"
#include "bspathfinding/imovementinterface.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementagentdatatracker.h"
#include "bspathfinding/movementarbiter.h"
#include "bspathfinding/movementcontrollerai.h"
#include "bspathfinding/movementcontrollerai.local.h"
#include "bspathfinding/movementcontrollerdescription.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementhandleroutputdata.h"
#include "bspathfinding/movementhandlerupdatedata.h"
#include "bspathfinding/movementpathmanagerupdatedata.h"
#include "bspathfinding/movementplannerupdatedata.h"
#include "bspathfinding/movementupdatedata.h"
#include "bspathfinding/velocityobstacle.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstpointerandflags.h"
#include "bssystem/bstsmartpointer.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A constructor that is a template, used for an object of the same type, cannot be named in an explicit instantiation.
template <class Object>
Object EmitCopy(const Object &aOther) {
    return aOther;
}

template BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount> EmitCopy<BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>>(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount> &);
template BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount> EmitCopy<BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>>(const BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount> &);
template unsigned int BSTArray<BSTTuple<BSFixedString, IMovementInterface *>, BSTSmallArrayHeapAllocator<176>>::Add<BSFixedString const &, IMovementInterface *>(BSFixedString const &, IMovementInterface *);
template unsigned int BSTArray<BSTSmartPointer<MovementArbiter, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::Add<MovementArbiter *>(MovementArbiter *);
template unsigned int BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator>::Add<char const *, unsigned int>(char const *, unsigned int);
template void BSTSmallArray<MovementControllerAI::ActiveAgentSmartPtr, 1>::Adopt<1>(BSTSmallArray<MovementControllerAI::ActiveAgentSmartPtr, 1> &);
template void BSTSmallArray<MovementControllerAI::ActiveArbiterSmartPtr, 2>::Adopt<2>(BSTSmallArray<MovementControllerAI::ActiveArbiterSmartPtr, 2> &);
template void BSTSmallArrayHeapAllocator<8>::Adopt<8>(BSTSmallArrayHeapAllocator<8> &, unsigned int, unsigned int);
template void BSTSmallArrayHeapAllocator<16>::Adopt<16>(BSTSmallArrayHeapAllocator<16> &, unsigned int, unsigned int);
template void BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::ConstructItems<BSTTuple<unsigned int, unsigned int> const &>(unsigned int, unsigned int, BSTTuple<unsigned int, unsigned int> const &);
template void BSTArray<BSTTuple<BSFixedString, IMovementInterface *>, BSTSmallArrayHeapAllocator<176>>::ConstructItems<BSFixedString const &, IMovementInterface *>(unsigned int, unsigned int, BSFixedString const &, IMovementInterface *);
template void BSTArray<BSTSmartPointer<MovementArbiter, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::ConstructItems<MovementArbiter *>(unsigned int, unsigned int, MovementArbiter *);
template void BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator>::ConstructItems<char const *, unsigned int>(unsigned int, unsigned int, char const *, unsigned int);
template unsigned int Find<BSTTuple<char const *, unsigned int>, TupleUtils::FirstObjectComparisonFunctor<char const *, unsigned int>, BSScrapArrayAllocator, char const *>(BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator> const &, char const *const &, unsigned int, TupleUtils::FirstObjectComparisonFunctor<char const *, unsigned int> const &);
template unsigned int Find<BSTTuple<BSFixedString, IMovementInterface *>, TupleUtils::FirstObjectComparisonFunctor<BSFixedString, IMovementInterface *>, BSTSmallArrayHeapAllocator<176>, BSFixedString>(BSTArray<BSTTuple<BSFixedString, IMovementInterface *>, BSTSmallArrayHeapAllocator<176>> const &, BSFixedString const &, unsigned int, TupleUtils::FirstObjectComparisonFunctor<BSFixedString, IMovementInterface *> const &);
template unsigned int Find<MovementControllerAI::ActiveAgentSmartPtr, bool (MovementAgent const *, BSFixedString const &), BSTSmallArrayHeapAllocator<8>, BSFixedString>(BSTArray<MovementControllerAI::ActiveAgentSmartPtr, BSTSmallArrayHeapAllocator<8>> const &, BSFixedString const &, unsigned int, bool (&)(MovementAgent const *, BSFixedString const &));
template unsigned int Find<MovementControllerAI::ActiveArbiterSmartPtr, bool (MovementArbiter const *, BSFixedString const &), BSTSmallArrayHeapAllocator<16>, BSFixedString>(BSTArray<MovementControllerAI::ActiveArbiterSmartPtr, BSTSmallArrayHeapAllocator<16>> const &, BSFixedString const &, unsigned int, bool (&)(MovementArbiter const *, BSFixedString const &));
template BSScrapArray<BSTTuple<char const *, unsigned int>>::BSScrapArray(unsigned int);
template BSScrapArray<BSTSmartPointer<MovementArbiter, ::BSTSmartPointerIntrusiveRefCount>>::BSScrapArray(unsigned int);
template BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSTTuple<BSFixedString, IMovementInterface *>, BSTSmallArrayHeapAllocator<176>>::BSTArray();
template BSTArray<BSTSmartPointer<MovementArbiter, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<MovementControllerAI::ActiveAgentSmartPtr, BSTSmallArrayHeapAllocator<8>>::BSTArray(unsigned int);
template BSTArray<MovementControllerAI::ActiveAgentSmartPtr, BSTSmallArrayHeapAllocator<8>>::BSTArray();
template BSTArray<MovementControllerAI::ActiveArbiterSmartPtr, BSTSmallArrayHeapAllocator<16>>::BSTArray(unsigned int);
template BSTArray<MovementControllerAI::ActiveArbiterSmartPtr, BSTSmallArrayHeapAllocator<16>>::BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<176>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<176> *);
template BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTPointerAndFlags<BSTSmartPointer<MovementAgent, ::BSTSmartPointerIntrusiveRefCount>, 1>::BSTPointerAndFlags(BSTPointerAndFlags<BSTSmartPointer<MovementAgent, ::BSTSmartPointerIntrusiveRefCount>, 1> const &);
template BSTPointerAndFlags<BSTSmartPointer<MovementAgent, ::BSTSmartPointerIntrusiveRefCount>, 1>::BSTPointerAndFlags(BSTSmartPointer<MovementAgent, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTPointerAndFlags<BSTSmartPointer<MovementArbiter, ::BSTSmartPointerIntrusiveRefCount>, 1>::BSTPointerAndFlags(BSTPointerAndFlags<BSTSmartPointer<MovementArbiter, ::BSTSmartPointerIntrusiveRefCount>, 1> const &);
template BSTPointerAndFlags<BSTSmartPointer<MovementArbiter, ::BSTSmartPointerIntrusiveRefCount>, 1>::BSTPointerAndFlags(BSTSmartPointer<MovementArbiter, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSingletonImplicit<MovementControllerNullDataTracker>::BSTSingletonImplicit();
template BSTSmallArray<BSTTuple<BSFixedString, IMovementInterface *>, 11>::BSTSmallArray();
template BSTSmallArray<MovementControllerAI::ActiveAgentSmartPtr, 1>::BSTSmallArray(unsigned int);
template BSTSmallArray<MovementControllerAI::ActiveAgentSmartPtr, 1>::BSTSmallArray();
template BSTSmallArray<MovementControllerAI::ActiveArbiterSmartPtr, 2>::BSTSmallArray(unsigned int);
template BSTSmallArray<MovementControllerAI::ActiveArbiterSmartPtr, 2>::BSTSmallArray();
template BSTSmallArrayHeapAllocator<176>::BSTSmallArrayHeapAllocator();
template BSTSmartPointer<MovementAgent, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MovementAgent *);
template BSTSmartPointer<MovementArbiter, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MovementArbiter *);
template BSTTuple<char const *, unsigned int>::BSTTuple(char const *const &, unsigned int const &);
template BSTTuple<BSFixedString, IMovementInterface *>::BSTTuple(BSFixedString const &, IMovementInterface *const &);
template TupleUtils::FirstObjectComparisonFunctor<char const *, unsigned int>::FirstObjectComparisonFunctor();
template TupleUtils::FirstObjectComparisonFunctor<BSFixedString, IMovementInterface *>::FirstObjectComparisonFunctor();
template BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTTuple<BSFixedString, IMovementInterface *>, BSTSmallArrayHeapAllocator<176>>::~BSTArray();
template BSTArray<BSTSmartPointer<MovementArbiter, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<MovementControllerAI::ActiveAgentSmartPtr, BSTSmallArrayHeapAllocator<8>>::~BSTArray();
template BSTArray<MovementControllerAI::ActiveArbiterSmartPtr, BSTSmallArrayHeapAllocator<16>>::~BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<176>>::~BSTArrayAllocatorFunctor();
template BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTPointerAndFlags<BSTSmartPointer<MovementAgent, ::BSTSmartPointerIntrusiveRefCount>, 1>::~BSTPointerAndFlags();
template BSTPointerAndFlags<BSTSmartPointer<MovementArbiter, ::BSTSmartPointerIntrusiveRefCount>, 1>::~BSTPointerAndFlags();
template BSTSingletonImplicit<MovementControllerNullDataTracker>::~BSTSingletonImplicit();
template BSTTuple<BSFixedString, IMovementInterface *>::~BSTTuple();
template bool BSTSmartPointer<MovementAgent, ::BSTSmartPointerIntrusiveRefCount>::operator==(MovementAgent const *) const;
template bool BSTSmartPointer<MovementArbiter, ::BSTSmartPointerIntrusiveRefCount>::operator==(MovementArbiter const *) const;
template bool BSTSmartPointer<MovementAgent, ::BSTSmartPointerIntrusiveRefCount>::operator!=(MovementAgent const *) const;
template bool BSTSmartPointer<MovementArbiter, ::BSTSmartPointerIntrusiveRefCount>::operator!=(MovementArbiter const *) const;
template BSTTuple<unsigned int, unsigned int> const & BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSTTuple<char const *, unsigned int> & BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTTuple<char const *, unsigned int> const & BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSTTuple<BSFixedString, IMovementInterface *> & BSTArray<BSTTuple<BSFixedString, IMovementInterface *>, BSTSmallArrayHeapAllocator<176>>::operator[](unsigned int);
template BSTTuple<BSFixedString, IMovementInterface *> const & BSTArray<BSTTuple<BSFixedString, IMovementInterface *>, BSTSmallArrayHeapAllocator<176>>::operator[](unsigned int) const;
template MovementControllerActiveSetDescription::Description const & BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<256>>::operator[](unsigned int) const;
template MovementControllerActiveSetDescription::Description const & BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<1024>>::operator[](unsigned int) const;
template BSTSmartPointer<MovementArbiter, ::BSTSmartPointerIntrusiveRefCount> & BSTArray<BSTSmartPointer<MovementArbiter, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::operator[](unsigned int);
template MovementControllerAI::ActiveAgentSmartPtr & BSTArray<MovementControllerAI::ActiveAgentSmartPtr, BSTSmallArrayHeapAllocator<8>>::operator[](unsigned int);
template MovementControllerAI::ActiveAgentSmartPtr const & BSTArray<MovementControllerAI::ActiveAgentSmartPtr, BSTSmallArrayHeapAllocator<8>>::operator[](unsigned int) const;
template MovementControllerAI::ActiveArbiterSmartPtr & BSTArray<MovementControllerAI::ActiveArbiterSmartPtr, BSTSmallArrayHeapAllocator<16>>::operator[](unsigned int);
template MovementControllerAI::ActiveArbiterSmartPtr const & BSTArray<MovementControllerAI::ActiveArbiterSmartPtr, BSTSmallArrayHeapAllocator<16>>::operator[](unsigned int) const;
template BSFixedString const & BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<256>>::operator[](unsigned int) const;
template BSFixedString const & BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<64>>::operator[](unsigned int) const;
template MovementAgent * BSTPointerAndFlags<BSTSmartPointer<MovementAgent, ::BSTSmartPointerIntrusiveRefCount>, 1>::operator->() const;
template MovementArbiter * BSTPointerAndFlags<BSTSmartPointer<MovementArbiter, ::BSTSmartPointerIntrusiveRefCount>, 1>::operator->() const;
template bool TupleUtils::FirstObjectComparisonFunctor<char const *, unsigned int>::operator()(BSTTuple<char const *, unsigned int> const &, char const *const &) const;
template bool TupleUtils::FirstObjectComparisonFunctor<BSFixedString, IMovementInterface *>::operator()(BSTTuple<BSFixedString, IMovementInterface *> const &, BSFixedString const &) const;
template unsigned int BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::Add(BSTTuple<unsigned int, unsigned int> const &);
template unsigned int BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<BSFixedString, IMovementInterface *>, BSTSmallArrayHeapAllocator<176>>::AddUninitialized();
template unsigned int BSTArray<BSTSmartPointer<MovementArbiter, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<MovementControllerAI::ActiveAgentSmartPtr, BSTSmallArrayHeapAllocator<8>>::AddUninitialized();
template unsigned int BSTArray<MovementControllerAI::ActiveArbiterSmartPtr, BSTSmallArrayHeapAllocator<16>>::AddUninitialized();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<176>>::Allocate(unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<176>::Allocate(unsigned int, unsigned int);
template void BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<BSFixedString, IMovementInterface *>, BSTSmallArrayHeapAllocator<176>>::Clear(bool);
template void BSTArray<BSTSmartPointer<MovementArbiter, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<MovementControllerAI::ActiveAgentSmartPtr, BSTSmallArrayHeapAllocator<8>>::Clear(bool);
template void BSTArray<MovementControllerAI::ActiveArbiterSmartPtr, BSTSmallArrayHeapAllocator<16>>::Clear(bool);
template void BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<176>>::Deallocate() const;
template void BSTSmallArrayHeapAllocator<176>::Deallocate();
template void BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<BSFixedString, IMovementInterface *>, BSTSmallArrayHeapAllocator<176>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<MovementArbiter, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<MovementControllerAI::ActiveAgentSmartPtr, BSTSmallArrayHeapAllocator<8>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<MovementControllerAI::ActiveArbiterSmartPtr, BSTSmallArrayHeapAllocator<16>>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTSmartPointer<MovementArbiter, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<MovementControllerAI::ActiveAgentSmartPtr, BSTSmallArrayHeapAllocator<8>>::InitialReserve(unsigned int);
template bool BSTArray<MovementControllerAI::ActiveArbiterSmartPtr, BSTSmallArrayHeapAllocator<16>>::InitialReserve(unsigned int);
template void BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTTuple<BSFixedString, IMovementInterface *>, BSTSmallArrayHeapAllocator<176>>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<MovementControllerAI::ActiveAgentSmartPtr, BSTSmallArrayHeapAllocator<8>>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<MovementControllerAI::ActiveArbiterSmartPtr, BSTSmallArrayHeapAllocator<16>>::MoveItems(unsigned int, unsigned int, unsigned int);
template struct Emit<bool (MovementControllerAI::ActiveAgentSmartPtr::*)() const, &MovementControllerAI::ActiveAgentSmartPtr::QActive>;
template struct Emit<bool (MovementControllerAI::ActiveArbiterSmartPtr::*)() const, &MovementControllerAI::ActiveArbiterSmartPtr::QActive>;
template unsigned int BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::QAllocSize() const;
template unsigned int BSTSmallArrayHeapAllocator<176>::QAllocSize() const;
template void * BSTSmallArrayHeapAllocator<176>::QBuffer();
template void const * BSTSmallArrayHeapAllocator<176>::QBuffer() const;
template bool BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTPointerAndFlags<BSTSmartPointer<MovementAgent, ::BSTSmartPointerIntrusiveRefCount>, 1>::QFlag(unsigned int) const;
template bool BSTPointerAndFlags<BSTSmartPointer<MovementArbiter, ::BSTSmartPointerIntrusiveRefCount>, 1>::QFlag(unsigned int) const;
template MovementControllerNullDataTracker & BSTSingletonImplicit<MovementControllerNullDataTracker>::QInstance();
template MovementAgent * BSTPointerAndFlags<BSTSmartPointer<MovementAgent, ::BSTSmartPointerIntrusiveRefCount>, 1>::QPtr() const;
template MovementArbiter * BSTPointerAndFlags<BSTSmartPointer<MovementArbiter, ::BSTSmartPointerIntrusiveRefCount>, 1>::QPtr() const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<176>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<176>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTTuple<BSFixedString, IMovementInterface *>, BSTSmallArrayHeapAllocator<176>>::Remove(unsigned int, unsigned int);
template void BSTArray<BSTTuple<char const *, unsigned int>, BSScrapArrayAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<MovementControllerAI::ActiveAgentSmartPtr, BSTSmallArrayHeapAllocator<8>>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<MovementControllerAI::ActiveArbiterSmartPtr, BSTSmallArrayHeapAllocator<16>>::RemoveFast(unsigned int, unsigned int);
template void BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template bool BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template void BSTPointerAndFlags<BSTSmartPointer<MovementAgent, ::BSTSmartPointerIntrusiveRefCount>, 1>::SetFlag(unsigned int, bool);
template void BSTPointerAndFlags<BSTSmartPointer<MovementArbiter, ::BSTSmartPointerIntrusiveRefCount>, 1>::SetFlag(unsigned int, bool);
template BSTArrayConstIterator<BSTTuple<unsigned int, unsigned int>> BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<BSTTuple<unsigned int, unsigned int>> BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::end() const;

#ifdef BETAVERSION
template unsigned int BSTArray<MovementControllerAI::ActiveAgentSmartPtr, BSTSmallArrayHeapAllocator<8>>::Add<BSTSmartPointer<MovementAgent, ::BSTSmartPointerIntrusiveRefCount>, bool>(BSTSmartPointer<MovementAgent, ::BSTSmartPointerIntrusiveRefCount>, bool);
template unsigned int BSTArray<MovementControllerAI::ActiveArbiterSmartPtr, BSTSmallArrayHeapAllocator<16>>::Add<BSTSmartPointer<MovementArbiter, ::BSTSmartPointerIntrusiveRefCount>, bool>(BSTSmartPointer<MovementArbiter, ::BSTSmartPointerIntrusiveRefCount>, bool);
template bool BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::AppendTo<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>(BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator> &) const;
template BSTArrayIterator<MovementControllerAI::ActiveAgentSmartPtr>::BSTArrayIterator(MovementControllerAI::ActiveAgentSmartPtr *);
template BSTArrayIterator<MovementControllerAI::ActiveArbiterSmartPtr>::BSTArrayIterator(MovementControllerAI::ActiveArbiterSmartPtr *);
template BSTArrayIterator<MovementControllerAI::ActiveAgentSmartPtr>::~BSTArrayIterator();
template BSTArrayIterator<MovementControllerAI::ActiveArbiterSmartPtr>::~BSTArrayIterator();
template MovementControllerAI::ActiveAgentSmartPtr & BSTArrayIterator<MovementControllerAI::ActiveAgentSmartPtr>::operator*() const;
template MovementControllerAI::ActiveArbiterSmartPtr & BSTArrayIterator<MovementControllerAI::ActiveArbiterSmartPtr>::operator*() const;
template BSTArrayIterator<MovementControllerAI::ActiveAgentSmartPtr> & BSTArrayIterator<MovementControllerAI::ActiveAgentSmartPtr>::operator++();
template BSTArrayIterator<MovementControllerAI::ActiveArbiterSmartPtr> & BSTArrayIterator<MovementControllerAI::ActiveArbiterSmartPtr>::operator++();
template BSTArrayIterator<MovementControllerAI::ActiveAgentSmartPtr> BSTArray<MovementControllerAI::ActiveAgentSmartPtr, BSTSmallArrayHeapAllocator<8>>::begin();
template BSTArrayIterator<MovementControllerAI::ActiveArbiterSmartPtr> BSTArray<MovementControllerAI::ActiveArbiterSmartPtr, BSTSmallArrayHeapAllocator<16>>::begin();
template BSTArrayIterator<MovementControllerAI::ActiveAgentSmartPtr> BSTArray<MovementControllerAI::ActiveAgentSmartPtr, BSTSmallArrayHeapAllocator<8>>::end();
template BSTArrayIterator<MovementControllerAI::ActiveArbiterSmartPtr> BSTArray<MovementControllerAI::ActiveArbiterSmartPtr, BSTSmallArrayHeapAllocator<16>>::end();
#endif
