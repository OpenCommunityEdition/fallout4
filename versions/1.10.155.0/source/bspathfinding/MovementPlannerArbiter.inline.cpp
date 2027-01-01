// The inline functions and templates of headers that the original's compiler wrote out for MovementPlannerArbiter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IMovementPlannerSetArbitration;
namespace VelocityObstacle { struct __declspec(dllexport) MovingSphere; }
struct __declspec(dllexport) MovementUpdateDataLargeDelta;
struct __declspec(dllexport) MovementUpdateDataSmallDelta;
namespace VelocityObstacle { class __declspec(dllexport) ObstacleMovingSphere; }
class __declspec(dllexport) MovementVector;

#include <new>
#include "bscore/bscoremath.h"
#include "bscore/bstalignedscraparrayallocator.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bspathfinding/imovementparameters.h"
#include "bspathfinding/imovementplanneragent.h"
#include "bspathfinding/imovementplannersetarbitration.h"
#include "bspathfinding/movementagentdatatracker.h"
#include "bspathfinding/movementarbiter.h"
#include "bspathfinding/movementarbitrationmaxweight.h"
#include "bspathfinding/movementarbitrationscheme.h"
#include "bspathfinding/movementarbitrationvectoradd.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementmodifiers.h"
#include "bspathfinding/movementplanneragentreturndata.h"
#include "bspathfinding/movementplannerarbiter.h"
#include "bspathfinding/movementplannerarbiter.local.h"
#include "bspathfinding/movementtypes.h"
#include "bspathfinding/movementupdatedata.h"
#include "bspathfinding/velocityobstacle.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

template BSTSmartPointer<MovementArbitrationScheme<BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>>, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<MovementArbitrationMaxWeightParameters, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<MovementArbitrationScheme<NiPoint3>, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<MovementArbitrationMaxWeightPoint, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<MovementArbitrationScheme<MovementVector>, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<MovementArbitrationVectorAdd, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTArray<IMovementPlannerAgent *, BSTArrayHeapAllocator>::ConstructItems<IMovementPlannerAgent *const &>(unsigned int, unsigned int, IMovementPlannerAgent *const &);
template unsigned int Find<IMovementPlannerAgent *, ArrayEqualFunctor<IMovementPlannerAgent *, IMovementPlannerAgent *>, BSTArrayHeapAllocator, IMovementPlannerAgent *>(BSTArray<IMovementPlannerAgent *, BSTArrayHeapAllocator> const &, IMovementPlannerAgent *const &, unsigned int, ArrayEqualFunctor<IMovementPlannerAgent *, IMovementPlannerAgent *> const &);
template unsigned int Find<IMovementPlannerAgent *, BSTArrayHeapAllocator, IMovementPlannerAgent *>(BSTArray<IMovementPlannerAgent *, BSTArrayHeapAllocator> const &, IMovementPlannerAgent *const &);
template AutoRegisterCreator<MovementPlannerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter>, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::AutoRegisterFactory(BSFixedString const &);
template BSTArray<IMovementPlannerAgent *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<VelocitySample, BSTSmallArrayHeapAllocator<120>>::BSTArray(unsigned int);
template BSTArray<MovementPlannerAgentReturnDataSmallDelta, BSTAlignedScrapArrayAllocator<16>::Allocator>::BSTArray(unsigned int);
template BSTArrayConstIterator<IMovementPlannerAgent *>::BSTArrayConstIterator(IMovementPlannerAgent *const *);
template BSTArrayIterator<IMovementPlannerAgent *>::BSTArrayIterator(IMovementPlannerAgent **);
template BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter>::BSTDerivedCreator();
template BSTSingletonImplicit<MovementAgentNullTracker<IMovementPlannerAgent, MovementPlannerAgentReturnDataSmallDelta>>::BSTSingletonImplicit();
template BSTSmallArray<VelocitySample, 10>::BSTSmallArray(unsigned int);
template BSTSmartPointer<MovementArbitrationScheme<BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>>, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<MovementArbitrationScheme<MovementVector>, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<MovementArbitrationScheme<NiPoint3>, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template IMovementAgentDataTracker<IMovementPlannerAgent, MovementPlannerAgentReturnDataSmallDelta>::IMovementAgentDataTracker();
template MovementAgentNullTracker<IMovementPlannerAgent, MovementPlannerAgentReturnDataSmallDelta>::MovementAgentNullTracker();
template WeightedModifier<MovementVector>::WeightedModifier();
template WeightedModifierVisitor<BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>>::WeightedModifierVisitor();
template WeightedModifierVisitor<MovementVector>::WeightedModifierVisitor();
template WeightedModifierVisitor<NiPoint3>::WeightedModifierVisitor();
template BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(VelocityObstacle::ObstacleMovingSphere *, BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(VelocityObstacle::ObstaclePolygon *, BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template AutoRegisterCreator<MovementPlannerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter>, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::~AutoRegisterFactory();
template BSTArray<IMovementPlannerAgent *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<VelocitySample, BSTSmallArrayHeapAllocator<120>>::~BSTArray();
template BSTArrayConstIterator<IMovementPlannerAgent *>::~BSTArrayConstIterator();
template BSTArrayIterator<IMovementPlannerAgent *>::~BSTArrayIterator();
template BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter>::~BSTDerivedCreator();
template BSTSingletonImplicit<MovementAgentNullTracker<IMovementPlannerAgent, MovementPlannerAgentReturnDataSmallDelta>>::~BSTSingletonImplicit();
template BSTSmartPointer<MovementArbitrationScheme<BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>>, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<MovementArbitrationScheme<MovementVector>, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<MovementArbitrationScheme<NiPoint3>, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template IMovementAgentDataTracker<IMovementPlannerAgent, MovementPlannerAgentReturnDataSmallDelta>::~IMovementAgentDataTracker();
template MovementAgentNullTracker<IMovementPlannerAgent, MovementPlannerAgentReturnDataSmallDelta>::~MovementAgentNullTracker();
template WeightedModifierVisitor<BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>>::~WeightedModifierVisitor();
template WeightedModifierVisitor<MovementVector>::~WeightedModifierVisitor();
template WeightedModifierVisitor<NiPoint3>::~WeightedModifierVisitor();
template BSTSmartPointer<MovementArbitrationScheme<BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>>, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<MovementArbitrationScheme<BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>>, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<MovementArbitrationScheme<BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>>, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<MovementArbitrationScheme<MovementVector>, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<MovementArbitrationScheme<MovementVector>, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<MovementArbitrationScheme<MovementVector>, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<MovementArbitrationScheme<NiPoint3>, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<MovementArbitrationScheme<NiPoint3>, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<MovementArbitrationScheme<NiPoint3>, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTSmartPointer<MovementArbitrationScheme<BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>>, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<MovementArbitrationScheme<MovementVector>, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<MovementArbitrationScheme<NiPoint3>, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTArrayConstIterator<IMovementPlannerAgent *>::operator!=(BSTArrayConstIterator<IMovementPlannerAgent *> const &) const;
template bool BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template IMovementPlannerAgent *& BSTArray<IMovementPlannerAgent *, BSTArrayHeapAllocator>::operator[](unsigned int);
template IMovementPlannerAgent *const & BSTArray<IMovementPlannerAgent *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template VelocitySample & BSTArray<VelocitySample, BSTSmallArrayHeapAllocator<120>>::operator[](unsigned int);
template MovementPlannerAgentReturnDataSmallDelta & BSTArray<MovementPlannerAgentReturnDataSmallDelta, BSTAlignedScrapArrayAllocator<16>::Allocator>::operator[](unsigned int);
template MovementArbitrationScheme<BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>> * BSTSmartPointer<MovementArbitrationScheme<BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>>, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template MovementArbitrationScheme<MovementVector> * BSTSmartPointer<MovementArbitrationScheme<MovementVector>, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template MovementArbitrationScheme<NiPoint3> * BSTSmartPointer<MovementArbitrationScheme<NiPoint3>, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template IMovementPlannerAgent *& BSTArrayIterator<IMovementPlannerAgent *>::operator*() const;
template VelocityObstacle::ObstacleMovingSphere & BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template VelocityObstacle::ObstaclePolygon & BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTArrayIterator<IMovementPlannerAgent *> & BSTArrayIterator<IMovementPlannerAgent *>::operator++();
template BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template bool ArrayEqualFunctor<IMovementPlannerAgent *, IMovementPlannerAgent *>::operator()(IMovementPlannerAgent *const &, IMovementPlannerAgent *const &) const;
template MovementArbitrationScheme<BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>> * BSTSmartPointerIntrusiveRefCount<MovementArbitrationScheme<BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>>>::Acquire(MovementArbitrationScheme<BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>> *);
template MovementArbitrationScheme<MovementVector> * BSTSmartPointerIntrusiveRefCount<MovementArbitrationScheme<MovementVector>>::Acquire(MovementArbitrationScheme<MovementVector> *);
template MovementArbitrationScheme<NiPoint3> * BSTSmartPointerIntrusiveRefCount<MovementArbitrationScheme<NiPoint3>>::Acquire(MovementArbitrationScheme<NiPoint3> *);
template unsigned int BSTArray<IMovementPlannerAgent *, BSTArrayHeapAllocator>::Add(IMovementPlannerAgent *const &);
template unsigned int BSTArray<IMovementPlannerAgent *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<VelocitySample, BSTSmallArrayHeapAllocator<120>>::AddUninitialized();
template unsigned int BSTArray<MovementPlannerAgentReturnDataSmallDelta, BSTAlignedScrapArrayAllocator<16>::Allocator>::AddUninitialized();
template BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTArray<IMovementPlannerAgent *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<VelocitySample, BSTSmallArrayHeapAllocator<120>>::Clear(bool);
template MovementArbiter * BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter>::Create() const;
template void BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter>::Destroy(MovementArbiter const *) const;
template void BSTArray<IMovementPlannerAgent *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<VelocitySample, BSTSmallArrayHeapAllocator<120>>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::End() const;
template bool BSTArray<VelocitySample, BSTSmallArrayHeapAllocator<120>>::InitialReserve(unsigned int);
template bool BSTArray<MovementPlannerAgentReturnDataSmallDelta, BSTAlignedScrapArrayAllocator<16>::Allocator>::InitialReserve(unsigned int);
template void BSTArray<IMovementPlannerAgent *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template char const * BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Page const *);
template VelocityObstacle::ObstacleMovingSphere const * BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Page const *);
template VelocityObstacle::ObstaclePolygon const * BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Page const *);
template MovementAgentNullTracker<IMovementPlannerAgent, MovementPlannerAgentReturnDataSmallDelta> & BSTSingletonImplicit<MovementAgentNullTracker<IMovementPlannerAgent, MovementPlannerAgentReturnDataSmallDelta>>::QInstance();
template void BSTSmartPointerIntrusiveRefCount<MovementArbitrationScheme<BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>>>::Release(MovementArbitrationScheme<BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>> *);
template void BSTSmartPointerIntrusiveRefCount<MovementArbitrationScheme<MovementVector>>::Release(MovementArbitrationScheme<MovementVector> *);
template void BSTSmartPointerIntrusiveRefCount<MovementArbitrationScheme<NiPoint3>>::Release(MovementArbitrationScheme<NiPoint3> *);
template void BSTArray<IMovementPlannerAgent *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void MovementAgentNullTracker<IMovementPlannerAgent, MovementPlannerAgentReturnDataSmallDelta>::TrackAgentData(IMovementPlannerAgent const &, MovementPlannerAgentReturnDataSmallDelta const &);
template BSTArrayIterator<IMovementPlannerAgent *> BSTArray<IMovementPlannerAgent *, BSTArrayHeapAllocator>::begin();
template BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTArrayIterator<IMovementPlannerAgent *> BSTArray<IMovementPlannerAgent *, BSTArrayHeapAllocator>::end();
template BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::end() const;
template BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::end() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) MovementPlannerArbiter::StateData(); }
#pragma inline_depth()
