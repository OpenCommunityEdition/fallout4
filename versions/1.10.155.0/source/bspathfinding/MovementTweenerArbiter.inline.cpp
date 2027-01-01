// The inline functions and templates of headers that the original's compiler wrote out for MovementTweenerArbiter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) IMovementSetCorrectionData;
class __declspec(dllexport) MovementCorrection;

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsingleton.h"
#include "bspathfinding/imovementsettweener.h"
#include "bspathfinding/imovementtweeneragent.h"
#include "bspathfinding/movementagentdatatracker.h"
#include "bspathfinding/movementarbiter.h"
#include "bspathfinding/movementcorrection.h"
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
template BSTArray<IMovementTweenerAgent *, BSTArrayHeapAllocator>::BSTArray<IMovementTweenerAgent *, BSTArrayHeapAllocator>();
template BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter>::BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter>();
template BSTSingletonImplicit<MovementAgentNullTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData>>::BSTSingletonImplicit<MovementAgentNullTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData>>();
template IMovementAgentDataTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData>::IMovementAgentDataTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData>();
template MovementAgentNullTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData>::MovementAgentNullTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData>();
template AutoRegisterCreator<MovementTweenerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::~AutoRegisterCreator<MovementTweenerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>();
template AutoRegisterFactory<BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter>, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::~AutoRegisterFactory<BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter>, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>();
template BSTArray<IMovementTweenerAgent *, BSTArrayHeapAllocator>::~BSTArray<IMovementTweenerAgent *, BSTArrayHeapAllocator>();
template BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter>::~BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter>();
template BSTSingletonImplicit<MovementAgentNullTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData>>::~BSTSingletonImplicit<MovementAgentNullTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData>>();
template IMovementAgentDataTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData>::~IMovementAgentDataTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData>();
template MovementAgentNullTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData>::~MovementAgentNullTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData>();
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
