// The inline functions and templates of headers that the original's compiler wrote out for MovementHandlerArbiter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) MovementUpdateDataLargeDelta;
struct __declspec(dllexport) MovementUpdateDataSmallDelta;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bststatichashmap.h"
#include "bspathfinding/imovementhandleragent.h"
#include "bspathfinding/movementagentdatatracker.h"
#include "bspathfinding/movementarbiter.h"
#include "bspathfinding/movementhandlerarbiter.h"
#include "bspathfinding/movementhandleroutputdata.h"
#include "bspathfinding/movementhandlerupdatedata.h"
#include "bspathfinding/movementupdatedata.h"
#include "bspathfinding/velocityobstacle.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#ifdef BETAVERSION
#include "bspathfinding/bspathingdebugmanager.h"
#endif

template void BSTArray<IMovementHandlerAgent *, BSTArrayHeapAllocator>::ConstructItems<IMovementHandlerAgent *const &>(unsigned int, unsigned int, IMovementHandlerAgent *const &);
template unsigned int Find<IMovementHandlerAgent *, bool (IMovementHandlerAgent *, BSFixedString const &), BSTArrayHeapAllocator, BSFixedString>(BSTArray<IMovementHandlerAgent *, BSTArrayHeapAllocator> const &, BSFixedString const &, unsigned int, bool (&)(IMovementHandlerAgent *, BSFixedString const &));
template unsigned int Find<IMovementHandlerAgent *, ArrayEqualFunctor<IMovementHandlerAgent *, IMovementHandlerAgent *>, BSTArrayHeapAllocator, IMovementHandlerAgent *>(BSTArray<IMovementHandlerAgent *, BSTArrayHeapAllocator> const &, IMovementHandlerAgent *const &, unsigned int, ArrayEqualFunctor<IMovementHandlerAgent *, IMovementHandlerAgent *> const &);
template unsigned int Find<IMovementHandlerAgent *, BSTArrayHeapAllocator, IMovementHandlerAgent *>(BSTArray<IMovementHandlerAgent *, BSTArrayHeapAllocator> const &, IMovementHandlerAgent *const &);
template AutoRegisterCreator<MovementHandlerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::AutoRegisterCreator<MovementHandlerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerArbiter, MovementArbiter>, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::AutoRegisterFactory<BSTDerivedCreator<MovementHandlerArbiter, MovementArbiter>, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>(BSFixedString const &);
template BSTArray<IMovementHandlerAgent *, BSTArrayHeapAllocator>::BSTArray();
template BSTDerivedCreator<MovementHandlerArbiter, MovementArbiter>::BSTDerivedCreator();
template BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<MovementArbiter> const *>::BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<MovementArbiter> const *>(BSFixedString const &, IBSTCreator<MovementArbiter> const *const &);
template BSTSingletonImplicit<MovementAgentNullTracker<IMovementHandlerAgent, MovementHandlerOutputDataSmallDelta>>::BSTSingletonImplicit();
template BSTSingletonImplicit<MovementAgentNullTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta>>::BSTSingletonImplicit();
template IBSTCreator<MovementArbiter>::IBSTCreator();
template IMovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerOutputDataSmallDelta>::IMovementAgentDataTracker();
template IMovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta>::IMovementAgentDataTracker();
template MovementAgentNullTracker<IMovementHandlerAgent, MovementHandlerOutputDataSmallDelta>::MovementAgentNullTracker();
template MovementAgentNullTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta>::MovementAgentNullTracker();
template AutoRegisterCreator<MovementHandlerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::~AutoRegisterCreator<MovementHandlerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>();
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerArbiter, MovementArbiter>, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::~AutoRegisterFactory<BSTDerivedCreator<MovementHandlerArbiter, MovementArbiter>, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>();
template BSTArray<IMovementHandlerAgent *, BSTArrayHeapAllocator>::~BSTArray();
template BSTDerivedCreator<MovementHandlerArbiter, MovementArbiter>::~BSTDerivedCreator();
template BSTSingletonImplicit<MovementAgentNullTracker<IMovementHandlerAgent, MovementHandlerOutputDataSmallDelta>>::~BSTSingletonImplicit();
template BSTSingletonImplicit<MovementAgentNullTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta>>::~BSTSingletonImplicit();
template IBSTCreator<MovementArbiter>::~IBSTCreator();
template IMovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerOutputDataSmallDelta>::~IMovementAgentDataTracker();
template IMovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta>::~IMovementAgentDataTracker();
template MovementAgentNullTracker<IMovementHandlerAgent, MovementHandlerOutputDataSmallDelta>::~MovementAgentNullTracker();
template MovementAgentNullTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta>::~MovementAgentNullTracker();
template IMovementHandlerAgent *& BSTArray<IMovementHandlerAgent *, BSTArrayHeapAllocator>::operator[](unsigned int);
template IMovementHandlerAgent *const & BSTArray<IMovementHandlerAgent *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template unsigned int BSTArray<IMovementHandlerAgent *, BSTArrayHeapAllocator>::Add(IMovementHandlerAgent *const &);
template unsigned int BSTArray<IMovementHandlerAgent *, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, BSTScatterTableDefaultKVStorage> * StaticAllocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, BSTScatterTableDefaultKVStorage>, 32>::Allocate(unsigned int) const;
template void BSTArray<IMovementHandlerAgent *, BSTArrayHeapAllocator>::Clear(bool);
template MovementArbiter * BSTDerivedCreator<MovementHandlerArbiter, MovementArbiter>::Create() const;
template void BSTDerivedCreator<MovementHandlerArbiter, MovementArbiter>::Destroy(MovementArbiter const *) const;
template void BSTArray<IMovementHandlerAgent *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, BSTScatterTableDefaultKVStorage>>, 32>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, BSTScatterTableDefaultKVStorage>>, 32>>::HashToEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, BSTScatterTableDefaultKVStorage> *, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, BSTScatterTableDefaultKVStorage>>, 32>>::InitializeTable(BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, BSTScatterTableDefaultKVStorage> *);
template MovementAgentNullTracker<IMovementHandlerAgent, MovementHandlerOutputDataSmallDelta> & BSTSingletonImplicit<MovementAgentNullTracker<IMovementHandlerAgent, MovementHandlerOutputDataSmallDelta>>::QInstance();
template MovementAgentNullTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta> & BSTSingletonImplicit<MovementAgentNullTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta>>::QInstance();
template bool BSTFactoryManager<BSFixedString, IBSTCreator<MovementArbiter>, 32, BSTSingletonImplicit>::RegisterFactory(BSFixedString const &, IBSTCreator<MovementArbiter> const *);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, BSTScatterTableDefaultKVStorage>>, 32>>::Rehash();
template void BSTArray<IMovementHandlerAgent *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<MovementArbiter> const *>>>::SetAt(BSFixedString const &, IBSTCreator<MovementArbiter> const *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, BSTScatterTableDefaultKVStorage>>, 32>>::SetAtImpl(BSFixedString const &, IBSTCreator<MovementArbiter> const *const &);
template bool BSTArray<BSFixedString, BSScrapArrayAllocator>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, BSTScatterTableDefaultKVStorage>>, 32>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<MovementArbiter> const *>::SetValue(IBSTCreator<MovementArbiter> const *const &);
template void BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, BSTScatterTableDefaultKVStorage>::SetValue(IBSTCreator<MovementArbiter> const *const &);
template void BSTArray<IMovementHandlerAgent *, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void MovementAgentNullTracker<IMovementHandlerAgent, MovementHandlerOutputDataSmallDelta>::TrackAgentData(IMovementHandlerAgent const &, MovementHandlerOutputDataSmallDelta const &);
template void MovementAgentNullTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta>::TrackAgentData(IMovementHandlerAgent const &, MovementHandlerUpdateDataSmallDelta const &);

#ifdef BETAVERSION
template bool BSTSingletonSDMBase<BSTSDMTraits<BSPathingDebugManager, BSTSingletonSDMOpStaticBuffer<BSPathingDebugManager>>>::QInitialized();
#endif
