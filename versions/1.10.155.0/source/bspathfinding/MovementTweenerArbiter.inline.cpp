// The inline functions and templates of headers that the original's compiler wrote out for MovementTweenerArbiter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IMovementQueryTweener;
class __declspec(dllexport) IMovementSetTweener;
struct __declspec(dllexport) MovementTweenerAgentOutputData;
struct __declspec(dllexport) IMovementSetCorrectionData;
class __declspec(dllexport) MovementCorrection;

#include <new>
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsingleton.h"
#include "bspathfinding/imovementquerytweener.h"
#include "bspathfinding/imovementsettweener.h"
#include "bspathfinding/imovementtweeneragent.h"
#include "bspathfinding/movementagentdatatracker.h"
#include "bspathfinding/movementarbiter.h"
#include "bspathfinding/movementcorrection.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementtweeneragentoutputdata.h"
#include "bspathfinding/movementtweenerarbiter.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"

template void BSTArray<IMovementTweenerAgent *, BSTArrayHeapAllocator>::ConstructItems<IMovementTweenerAgent *const &>(unsigned int, unsigned int, IMovementTweenerAgent *const &);
template unsigned int Find<IMovementTweenerAgent *, ArrayEqualFunctor<IMovementTweenerAgent *, IMovementTweenerAgent *>, BSTArrayHeapAllocator, IMovementTweenerAgent *>(BSTArray<IMovementTweenerAgent *, BSTArrayHeapAllocator> const &, IMovementTweenerAgent *const &, unsigned int, ArrayEqualFunctor<IMovementTweenerAgent *, IMovementTweenerAgent *> const &);
template unsigned int Find<IMovementTweenerAgent *, BSTArrayHeapAllocator, IMovementTweenerAgent *>(BSTArray<IMovementTweenerAgent *, BSTArrayHeapAllocator> const &, IMovementTweenerAgent *const &);
template AutoRegisterCreator<MovementTweenerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter>, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::AutoRegisterFactory(BSFixedString const &);
template BSTArray<IMovementTweenerAgent *, BSTArrayHeapAllocator>::BSTArray();
template BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter>::BSTDerivedCreator();
template BSTSingletonImplicit<MovementAgentNullTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData>>::BSTSingletonImplicit();
template IMovementAgentDataTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData>::IMovementAgentDataTracker();
template MovementAgentNullTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData>::MovementAgentNullTracker();
template AutoRegisterCreator<MovementTweenerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter>, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::~AutoRegisterFactory();
template BSTArray<IMovementTweenerAgent *, BSTArrayHeapAllocator>::~BSTArray();
template BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter>::~BSTDerivedCreator();
template BSTSingletonImplicit<MovementAgentNullTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData>>::~BSTSingletonImplicit();
template IMovementAgentDataTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData>::~IMovementAgentDataTracker();
template MovementAgentNullTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData>::~MovementAgentNullTracker();
template IMovementTweenerAgent *& BSTArray<IMovementTweenerAgent *, BSTArrayHeapAllocator>::operator[](unsigned int);
template IMovementTweenerAgent *const & BSTArray<IMovementTweenerAgent *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<IMovementTweenerAgent *, IMovementTweenerAgent *>::operator()(IMovementTweenerAgent *const &, IMovementTweenerAgent *const &) const;
template unsigned int BSTArray<IMovementTweenerAgent *, BSTArrayHeapAllocator>::Add(IMovementTweenerAgent *const &);
template unsigned int BSTArray<IMovementTweenerAgent *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<IMovementTweenerAgent *, BSTArrayHeapAllocator>::Clear(bool);
template MovementArbiter * BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter>::Create() const;
template void BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter>::Destroy(MovementArbiter const *) const;
template void BSTArray<IMovementTweenerAgent *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<IMovementTweenerAgent *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template MovementAgentNullTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData> & BSTSingletonImplicit<MovementAgentNullTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData>>::QInstance();
template void BSTArray<IMovementTweenerAgent *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void MovementAgentNullTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData>::TrackAgentData(IMovementTweenerAgent const &, MovementTweenerAgentOutputData const &);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) MovementTweenerArbiter::StateData(); }
#pragma inline_depth()
