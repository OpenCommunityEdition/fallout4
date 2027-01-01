// The inline functions and templates of headers that the original's compiler wrote out for MovementPlannerArbiter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) MovementUpdateDataLargeDelta;
struct __declspec(dllexport) MovementUpdateDataSmallDelta;
namespace VelocityObstacle { class __declspec(dllexport) ObstacleMovingSphere; }

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstobjectarena.h"
#include "bspathfinding/imovementparameters.h"
#include "bspathfinding/imovementplanneragent.h"
#include "bspathfinding/movementarbiter.h"
#include "bspathfinding/movementarbitrationscheme.h"
#include "bspathfinding/movementplannerarbiter.h"
#include "bspathfinding/movementtypes.h"
#include "bspathfinding/movementupdatedata.h"
#include "bspathfinding/velocityobstacle.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

template void BSTArray<IMovementPlannerAgent *, BSTArrayHeapAllocator>::ConstructItems<IMovementPlannerAgent *const &>(unsigned int, unsigned int, IMovementPlannerAgent *const &);
template unsigned int Find<IMovementPlannerAgent *, ArrayEqualFunctor<IMovementPlannerAgent *, IMovementPlannerAgent *>, BSTArrayHeapAllocator, IMovementPlannerAgent *>(BSTArray<IMovementPlannerAgent *, BSTArrayHeapAllocator> const &, IMovementPlannerAgent *const &, unsigned int, ArrayEqualFunctor<IMovementPlannerAgent *, IMovementPlannerAgent *> const &);
template unsigned int Find<IMovementPlannerAgent *, BSTArrayHeapAllocator, IMovementPlannerAgent *>(BSTArray<IMovementPlannerAgent *, BSTArrayHeapAllocator> const &, IMovementPlannerAgent *const &);
template AutoRegisterCreator<MovementPlannerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter>, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::AutoRegisterFactory(BSFixedString const &);
template BSTArray<IMovementPlannerAgent *, BSTArrayHeapAllocator>::BSTArray<IMovementPlannerAgent *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<IMovementPlannerAgent *>::BSTArrayConstIterator(IMovementPlannerAgent *const *);
template BSTArrayIterator<IMovementPlannerAgent *>::BSTArrayIterator(IMovementPlannerAgent **);
template BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter>::BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter>();
template BSTSmartPointer<MovementArbitrationScheme<BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>>, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<MovementArbitrationScheme<BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>>, BSTSmartPointerIntrusiveRefCount>();
template BSTSmartPointer<MovementArbitrationScheme<MovementVector>, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<MovementArbitrationScheme<MovementVector>, BSTSmartPointerIntrusiveRefCount>();
template BSTSmartPointer<MovementArbitrationScheme<NiPoint3>, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<MovementArbitrationScheme<NiPoint3>, BSTSmartPointerIntrusiveRefCount>();
template WeightedModifierVisitor<BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>>::WeightedModifierVisitor<BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>>();
template WeightedModifierVisitor<MovementVector>::WeightedModifierVisitor<MovementVector>();
template WeightedModifierVisitor<NiPoint3>::WeightedModifierVisitor<NiPoint3>();
template BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(VelocityObstacle::ObstacleMovingSphere *, BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(VelocityObstacle::ObstaclePolygon *, BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template AutoRegisterCreator<MovementPlannerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::~AutoRegisterCreator<MovementPlannerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>();
template AutoRegisterFactory<BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter>, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::~AutoRegisterFactory<BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter>, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>();
template BSTArray<IMovementPlannerAgent *, BSTArrayHeapAllocator>::~BSTArray<IMovementPlannerAgent *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<IMovementPlannerAgent *>::~BSTArrayConstIterator<IMovementPlannerAgent *>();
template BSTArrayIterator<IMovementPlannerAgent *>::~BSTArrayIterator<IMovementPlannerAgent *>();
template BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter>::~BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter>();
template BSTSmartPointer<MovementArbitrationScheme<BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>>, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<MovementArbitrationScheme<BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>>, BSTSmartPointerIntrusiveRefCount>();
template BSTSmartPointer<MovementArbitrationScheme<MovementVector>, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<MovementArbitrationScheme<MovementVector>, BSTSmartPointerIntrusiveRefCount>();
template BSTSmartPointer<MovementArbitrationScheme<NiPoint3>, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<MovementArbitrationScheme<NiPoint3>, BSTSmartPointerIntrusiveRefCount>();
template WeightedModifierVisitor<BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>>::~WeightedModifierVisitor<BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>>();
template WeightedModifierVisitor<MovementVector>::~WeightedModifierVisitor<MovementVector>();
template WeightedModifierVisitor<NiPoint3>::~WeightedModifierVisitor<NiPoint3>();
template BSTSmartPointer<MovementArbitrationScheme<BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>>, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<MovementArbitrationScheme<BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>>, BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<MovementArbitrationScheme<BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>>, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<MovementArbitrationScheme<MovementVector>, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<MovementArbitrationScheme<MovementVector>, BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<MovementArbitrationScheme<MovementVector>, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<MovementArbitrationScheme<NiPoint3>, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<MovementArbitrationScheme<NiPoint3>, BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<MovementArbitrationScheme<NiPoint3>, BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTSmartPointer<MovementArbitrationScheme<BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>>, BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<MovementArbitrationScheme<MovementVector>, BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<MovementArbitrationScheme<NiPoint3>, BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTArrayConstIterator<IMovementPlannerAgent *>::operator!=(BSTArrayConstIterator<IMovementPlannerAgent *> const &) const;
template bool BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template IMovementPlannerAgent *& BSTArray<IMovementPlannerAgent *, BSTArrayHeapAllocator>::operator[](unsigned int);
template IMovementPlannerAgent *const & BSTArray<IMovementPlannerAgent *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template MovementArbitrationScheme<BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>> * BSTSmartPointer<MovementArbitrationScheme<BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>>, BSTSmartPointerIntrusiveRefCount>::operator->() const;
template MovementArbitrationScheme<MovementVector> * BSTSmartPointer<MovementArbitrationScheme<MovementVector>, BSTSmartPointerIntrusiveRefCount>::operator->() const;
template MovementArbitrationScheme<NiPoint3> * BSTSmartPointer<MovementArbitrationScheme<NiPoint3>, BSTSmartPointerIntrusiveRefCount>::operator->() const;
template IMovementPlannerAgent *& BSTArrayIterator<IMovementPlannerAgent *>::operator*() const;
template VelocityObstacle::ObstacleMovingSphere & BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template VelocityObstacle::ObstaclePolygon & BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTArrayIterator<IMovementPlannerAgent *> & BSTArrayIterator<IMovementPlannerAgent *>::operator++();
template BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template bool ArrayEqualFunctor<IMovementPlannerAgent *, IMovementPlannerAgent *>::operator()(IMovementPlannerAgent *const &, IMovementPlannerAgent *const &) const;
template MovementArbitrationScheme<MovementVector> * BSTSmartPointerIntrusiveRefCount<MovementArbitrationScheme<MovementVector>>::Acquire(MovementArbitrationScheme<MovementVector> *);
template MovementArbitrationScheme<NiPoint3> * BSTSmartPointerIntrusiveRefCount<MovementArbitrationScheme<NiPoint3>>::Acquire(MovementArbitrationScheme<NiPoint3> *);
template unsigned int BSTArray<IMovementPlannerAgent *, BSTArrayHeapAllocator>::Add(IMovementPlannerAgent *const &);
template unsigned int BSTArray<IMovementPlannerAgent *, BSTArrayHeapAllocator>::AddUninitialized();
template BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTArray<IMovementPlannerAgent *, BSTArrayHeapAllocator>::Clear(bool);
template MovementArbiter * BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter>::Create() const;
template void BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter>::Destroy(MovementArbiter const *) const;
template void BSTArray<IMovementPlannerAgent *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::End() const;
template void BSTArray<IMovementPlannerAgent *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template char const * BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Page const *);
template VelocityObstacle::ObstacleMovingSphere const * BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Page const *);
template VelocityObstacle::ObstaclePolygon const * BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Page const *);
template void BSTSmartPointerIntrusiveRefCount<MovementArbitrationScheme<MovementVector>>::Release(MovementArbitrationScheme<MovementVector> *);
template void BSTSmartPointerIntrusiveRefCount<MovementArbitrationScheme<NiPoint3>>::Release(MovementArbitrationScheme<NiPoint3> *);
template void BSTArray<IMovementPlannerAgent *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<IMovementPlannerAgent *> BSTArray<IMovementPlannerAgent *, BSTArrayHeapAllocator>::begin();
template BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTArrayIterator<IMovementPlannerAgent *> BSTArray<IMovementPlannerAgent *, BSTArrayHeapAllocator>::end();
template BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::end() const;
template BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::end() const;
