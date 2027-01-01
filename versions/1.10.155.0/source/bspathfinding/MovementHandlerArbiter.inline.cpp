// The inline functions and templates of headers that the original's compiler wrote out for MovementHandlerArbiter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) MovementHandlerAgentUpdateDataLargeDelta;
struct __declspec(dllexport) MovementHandlerAgentUpdateDataSmallDelta;
struct __declspec(dllexport) MovementHandlerUpdateDataLargeDelta;
struct __declspec(dllexport) MovementUpdateDataLargeDelta;
struct __declspec(dllexport) MovementUpdateDataSmallDelta;
class __declspec(dllexport) MovementArbiter;
#ifdef BETAVERSION
class __declspec(dllexport) IMovementDebugRenderingInterface;
#endif

#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bststatichashmap.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamhelper.h"
#include "bspathfinding/imovementhandleragent.h"
#include "bspathfinding/movementagentdatatracker.h"
#include "bspathfinding/movementarbiter.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementhandleragentupdatedata.h"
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
#include "bspathfinding/imovementdebugrenderinginterface.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSTArray<IMovementHandlerAgent *, BSTArrayHeapAllocator>::ConstructItems<IMovementHandlerAgent *const &>(unsigned int, unsigned int, IMovementHandlerAgent *const &);
template unsigned int Find<IMovementHandlerAgent *, bool (IMovementHandlerAgent *, BSFixedString const &), BSTArrayHeapAllocator, BSFixedString>(BSTArray<IMovementHandlerAgent *, BSTArrayHeapAllocator> const &, BSFixedString const &, unsigned int, bool (&)(IMovementHandlerAgent *, BSFixedString const &));
template unsigned int Find<IMovementHandlerAgent *, ArrayEqualFunctor<IMovementHandlerAgent *, IMovementHandlerAgent *>, BSTArrayHeapAllocator, IMovementHandlerAgent *>(BSTArray<IMovementHandlerAgent *, BSTArrayHeapAllocator> const &, IMovementHandlerAgent *const &, unsigned int, ArrayEqualFunctor<IMovementHandlerAgent *, IMovementHandlerAgent *> const &);
template unsigned int Find<IMovementHandlerAgent *, BSTArrayHeapAllocator, IMovementHandlerAgent *>(BSTArray<IMovementHandlerAgent *, BSTArrayHeapAllocator> const &, IMovementHandlerAgent *const &);
template bool BSPathingStreamRead::Read<BSTArray<BSFixedString, BSScrapArrayAllocator>>(BSTArray<BSFixedString, BSScrapArrayAllocator> &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSFixedString const &, IBSTCreator<MovementArbiter> const *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::NoOpPreviousValueFunctor>(BSFixedString const &, IBSTCreator<MovementArbiter> const *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::NoOpPreviousValueFunctor &);
template AutoRegisterCreator<MovementHandlerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerArbiter, MovementArbiter>, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::AutoRegisterFactory(BSFixedString const &);
template BSTArray<IMovementHandlerAgent *, BSTArrayHeapAllocator>::BSTArray();
template BSTDerivedCreator<MovementHandlerArbiter, MovementArbiter>::BSTDerivedCreator();
template BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<MovementArbiter> const *>::BSTScatterTableDefaultKVStorage(BSFixedString const &, IBSTCreator<MovementArbiter> const *const &);
template BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, IBSTCreator<MovementArbiter> const *const &);
template BSTSingletonImplicit<MovementAgentNullTracker<IMovementHandlerAgent, MovementHandlerOutputDataSmallDelta>>::BSTSingletonImplicit();
template BSTSingletonImplicit<MovementAgentNullTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta>>::BSTSingletonImplicit();
template IBSTCreator<MovementArbiter>::IBSTCreator();
template IMovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerOutputDataSmallDelta>::IMovementAgentDataTracker();
template IMovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta>::IMovementAgentDataTracker();
template MovementAgentNullTracker<IMovementHandlerAgent, MovementHandlerOutputDataSmallDelta>::MovementAgentNullTracker();
template MovementAgentNullTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta>::MovementAgentNullTracker();
template AutoRegisterCreator<MovementHandlerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerArbiter, MovementArbiter>, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::~AutoRegisterFactory();
template BSTArray<IMovementHandlerAgent *, BSTArrayHeapAllocator>::~BSTArray();
template BSTDerivedCreator<MovementHandlerArbiter, MovementArbiter>::~BSTDerivedCreator();
template BSTSingletonImplicit<MovementAgentNullTracker<IMovementHandlerAgent, MovementHandlerOutputDataSmallDelta>>::~BSTSingletonImplicit();
template BSTSingletonImplicit<MovementAgentNullTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta>>::~BSTSingletonImplicit();
template IBSTCreator<MovementArbiter>::~IBSTCreator();
template IMovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerOutputDataSmallDelta>::~IMovementAgentDataTracker();
template IMovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta>::~IMovementAgentDataTracker();
template MovementAgentNullTracker<IMovementHandlerAgent, MovementHandlerOutputDataSmallDelta>::~MovementAgentNullTracker();
template MovementAgentNullTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta>::~MovementAgentNullTracker();
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::NoOpPreviousValueFunctor::operator=(IBSTCreator<MovementArbiter> const *const &);
template IMovementHandlerAgent *& BSTArray<IMovementHandlerAgent *, BSTArrayHeapAllocator>::operator[](unsigned int);
template IMovementHandlerAgent *const & BSTArray<IMovementHandlerAgent *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<IMovementHandlerAgent *, IMovementHandlerAgent *>::operator()(IMovementHandlerAgent *const &, IMovementHandlerAgent *const &) const;
template unsigned int BSTArray<IMovementHandlerAgent *, BSTArrayHeapAllocator>::Add(IMovementHandlerAgent *const &);
template unsigned int BSTArray<IMovementHandlerAgent *, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage> * StaticAllocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage>, 32>::Allocate(unsigned int) const;
template void BSTArray<IMovementHandlerAgent *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::ConstructEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, IBSTCreator<MovementArbiter> const *const &);
template MovementArbiter * BSTDerivedCreator<MovementHandlerArbiter, MovementArbiter>::Create() const;
template void BSTDerivedCreator<MovementHandlerArbiter, MovementArbiter>::Destroy(MovementArbiter const *) const;
template void BSTArray<IMovementHandlerAgent *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::HashToEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::InitializeTable(BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<IMovementHandlerAgent *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template MovementAgentNullTracker<IMovementHandlerAgent, MovementHandlerOutputDataSmallDelta> & BSTSingletonImplicit<MovementAgentNullTracker<IMovementHandlerAgent, MovementHandlerOutputDataSmallDelta>>::QInstance();
template MovementAgentNullTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta> & BSTSingletonImplicit<MovementAgentNullTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta>>::QInstance();
template bool BSPathingStream::Trait<BSTArray<BSFixedString, BSScrapArrayAllocator>>::Read(BSPathingStreamRead &, BSTArray<BSFixedString, BSScrapArrayAllocator> &);
template struct Emit<bool (*)(BSPathingStreamRead &, BSFixedString &), &BSPathingStream::Trait<BSFixedString>::Read>;
template bool BSTFactoryManager<BSFixedString, IBSTCreator<MovementArbiter>, 32, ::BSTSingletonImplicit>::RegisterFactory(BSFixedString const &, IBSTCreator<MovementArbiter> const *);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::Rehash();
template void BSTArray<IMovementHandlerAgent *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<MovementArbiter> const *>>>::SetAt(BSFixedString const &, IBSTCreator<MovementArbiter> const *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::SetAt(BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::SetAtImpl(BSFixedString const &, IBSTCreator<MovementArbiter> const *const &);
template bool BSTArray<BSFixedString, BSScrapArrayAllocator>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<MovementArbiter> const *>::SetValue(IBSTCreator<MovementArbiter> const *const &);
template void BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage>::SetValue(IBSTCreator<MovementArbiter> const *const &);
template void BSTArray<IMovementHandlerAgent *, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<IMovementHandlerAgent *, 8>::Swap(IMovementHandlerAgent **, IMovementHandlerAgent **);
template void MovementAgentNullTracker<IMovementHandlerAgent, MovementHandlerOutputDataSmallDelta>::TrackAgentData(IMovementHandlerAgent const &, MovementHandlerOutputDataSmallDelta const &);
template void MovementAgentNullTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta>::TrackAgentData(IMovementHandlerAgent const &, MovementHandlerUpdateDataSmallDelta const &);

#ifdef BETAVERSION
template bool BSTSingletonSDMBase<BSTSDMTraits<BSPathingDebugManager, BSTSingletonSDMOpStaticBuffer<BSPathingDebugManager>>>::QInitialized();
#endif
