// The inline functions and templates of headers that the original's compiler wrote out for MovementAvoidanceManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) MovementAvoidancePriority;
class __declspec(dllexport) IMovementAvoidanceManager;
struct __declspec(dllexport) IMovementState;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/imovementavoidancemanager.h"
#include "bspathfinding/imovementstate.h"
#include "bspathfinding/movementavoidancepriority.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/movement/movementavoidancemanager.h"
#include "game/ai/movement/movementavoidancemanager.local.h"
#include "game/ai/processlists.h"

template unsigned int BSTArray<BSTTuple<IMovementAvoidanceManager::AvoidanceData, float>, BSScrapArrayAllocator>::Add<IMovementAvoidanceManager::AvoidanceData, float>(IMovementAvoidanceManager::AvoidanceData, float);
template unsigned int ArrayPartitionRecursive<BSTTuple<IMovementAvoidanceManager::AvoidanceData, float>, TupleUtils::SecondObjectSortingFunctor<IMovementAvoidanceManager::AvoidanceData, float>, BSScrapArrayAllocator>(BSTArray<BSTTuple<IMovementAvoidanceManager::AvoidanceData, float>, BSScrapArrayAllocator> &, TupleUtils::SecondObjectSortingFunctor<IMovementAvoidanceManager::AvoidanceData, float> const &, unsigned int, unsigned int);
template void ArrayQuickSortRecursive<BSTTuple<IMovementAvoidanceManager::AvoidanceData, float>, TupleUtils::SecondObjectSortingFunctor<IMovementAvoidanceManager::AvoidanceData, float>, BSScrapArrayAllocator>(BSTArray<BSTTuple<IMovementAvoidanceManager::AvoidanceData, float>, BSScrapArrayAllocator> &, TupleUtils::SecondObjectSortingFunctor<IMovementAvoidanceManager::AvoidanceData, float> const &, unsigned int, unsigned int);
template void BSTArray<IMovementAvoidanceManager::AvoidanceData, BSTArrayHeapAllocator>::ConstructItems<IMovementAvoidanceManager::AvoidanceData const &>(unsigned int, unsigned int, IMovementAvoidanceManager::AvoidanceData const &);
template void BSTArray<BSTTuple<IMovementAvoidanceManager::AvoidanceData, float>, BSScrapArrayAllocator>::ConstructItems<IMovementAvoidanceManager::AvoidanceData, float>(unsigned int, unsigned int, IMovementAvoidanceManager::AvoidanceData, float);
template bool BSTArray<IMovementAvoidanceManager::AvoidanceData, BSScrapArrayAllocator>::CopyTo<IMovementAvoidanceManager::AvoidanceData, BSTArrayHeapAllocator>(BSTArray<IMovementAvoidanceManager::AvoidanceData, BSTArrayHeapAllocator> &) const;
template void ProcessLists::ForHighProcessArray<CollectHighActorsAvoidanceData>(CollectHighActorsAvoidanceData &) const;
template void QuickSort<BSTTuple<IMovementAvoidanceManager::AvoidanceData, float>, TupleUtils::SecondObjectSortingFunctor<IMovementAvoidanceManager::AvoidanceData, float>, BSScrapArrayAllocator>(BSTArray<BSTTuple<IMovementAvoidanceManager::AvoidanceData, float>, BSScrapArrayAllocator> &, TupleUtils::SecondObjectSortingFunctor<IMovementAvoidanceManager::AvoidanceData, float> const &);
template BSScrapArray<BSTTuple<IMovementAvoidanceManager::AvoidanceData, float>>::BSScrapArray();
template BSScrapArray<IMovementAvoidanceManager::AvoidanceData>::BSScrapArray(unsigned int);
template BSTArray<BSTTuple<IMovementAvoidanceManager::AvoidanceData, float>, BSScrapArrayAllocator>::BSTArray();
template BSTArray<IMovementAvoidanceManager::AvoidanceData, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<IMovementAvoidanceManager::AvoidanceData, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<IMovementAvoidanceManager::AvoidanceData>::BSTArrayConstIterator(IMovementAvoidanceManager::AvoidanceData const *);
template BSTSingletonExplicit<IMovementAvoidanceManager>::BSTSingletonExplicit();
template BSTSingletonSDM<MovementAvoidanceManager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidanceManager, BSTSingletonSDMOpStaticBuffer<MovementAvoidanceManager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<MovementAvoidanceManager>::BSTSingletonSDMOpStaticBuffer();
template BSTTuple<IMovementAvoidanceManager::AvoidanceData, float>::BSTTuple(IMovementAvoidanceManager::AvoidanceData const &, float const &);
template TupleUtils::SecondObjectSortingFunctor<IMovementAvoidanceManager::AvoidanceData, float>::SecondObjectSortingFunctor();
template BSTArray<BSTTuple<IMovementAvoidanceManager::AvoidanceData, float>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<IMovementAvoidanceManager::AvoidanceData, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<IMovementAvoidanceManager::AvoidanceData, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<IMovementAvoidanceManager::AvoidanceData>::~BSTArrayConstIterator();
template BSTSingletonExplicit<IMovementAvoidanceManager>::~BSTSingletonExplicit();
template BSTSingletonSDM<MovementAvoidanceManager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidanceManager, BSTSingletonSDMOpStaticBuffer<MovementAvoidanceManager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<MovementAvoidanceManager>::~BSTSingletonSDMOpStaticBuffer();
template BSTTuple<IMovementAvoidanceManager::AvoidanceData, float>::~BSTTuple();
template bool BSTArrayConstIterator<IMovementAvoidanceManager::AvoidanceData>::operator!=(BSTArrayConstIterator<IMovementAvoidanceManager::AvoidanceData> const &) const;
template BSTTuple<IMovementAvoidanceManager::AvoidanceData, float> & BSTArray<BSTTuple<IMovementAvoidanceManager::AvoidanceData, float>, BSScrapArrayAllocator>::operator[](unsigned int);
template IMovementAvoidanceManager::AvoidanceData & BSTArray<IMovementAvoidanceManager::AvoidanceData, BSScrapArrayAllocator>::operator[](unsigned int);
template IMovementAvoidanceManager::AvoidanceData & BSTArray<IMovementAvoidanceManager::AvoidanceData, BSTArrayHeapAllocator>::operator[](unsigned int);
template IMovementAvoidanceManager::AvoidanceData const & BSTArray<IMovementAvoidanceManager::AvoidanceData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template IMovementAvoidanceManager::AvoidanceData const & BSTArrayConstIterator<IMovementAvoidanceManager::AvoidanceData>::operator*() const;
template BSTArrayConstIterator<IMovementAvoidanceManager::AvoidanceData> & BSTArrayConstIterator<IMovementAvoidanceManager::AvoidanceData>::operator++();
template int TupleUtils::SecondObjectSortingFunctor<IMovementAvoidanceManager::AvoidanceData, float>::operator()(BSTTuple<IMovementAvoidanceManager::AvoidanceData, float> const &, BSTTuple<IMovementAvoidanceManager::AvoidanceData, float> const &) const;
template unsigned int BSTArray<IMovementAvoidanceManager::AvoidanceData, BSScrapArrayAllocator>::Add();
template unsigned int BSTArray<IMovementAvoidanceManager::AvoidanceData, BSTArrayHeapAllocator>::Add(IMovementAvoidanceManager::AvoidanceData const &);
template unsigned int BSTArray<BSTTuple<IMovementAvoidanceManager::AvoidanceData, float>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<IMovementAvoidanceManager::AvoidanceData, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<IMovementAvoidanceManager::AvoidanceData, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTTuple<IMovementAvoidanceManager::AvoidanceData, float>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<IMovementAvoidanceManager::AvoidanceData, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<IMovementAvoidanceManager::AvoidanceData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<IMovementAvoidanceManager::AvoidanceData, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<IMovementAvoidanceManager::AvoidanceData, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<IMovementAvoidanceManager::AvoidanceData, float>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<IMovementAvoidanceManager::AvoidanceData, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<IMovementAvoidanceManager::AvoidanceData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<IMovementAvoidanceManager::AvoidanceData, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template unsigned int BSTArray<IMovementAvoidanceManager::AvoidanceData, BSTArrayHeapAllocator>::QAllocSize() const;
template IMovementAvoidanceManager & BSTSingletonExplicit<IMovementAvoidanceManager>::QInstance();
template IMovementAvoidanceManager *& BSTSingletonExplicit<IMovementAvoidanceManager>::QinstancePtr();
template bool BSTArray<BSTTuple<IMovementAvoidanceManager::AvoidanceData, float>, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<IMovementAvoidanceManager::AvoidanceData, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<IMovementAvoidanceManager::AvoidanceData, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTArray<BSTTuple<IMovementAvoidanceManager::AvoidanceData, float>, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<BSTTuple<IMovementAvoidanceManager::AvoidanceData, float>, 48>::Swap(BSTTuple<IMovementAvoidanceManager::AvoidanceData, float> *, BSTTuple<IMovementAvoidanceManager::AvoidanceData, float> *);
template BSTArrayConstIterator<IMovementAvoidanceManager::AvoidanceData> BSTArray<IMovementAvoidanceManager::AvoidanceData, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<IMovementAvoidanceManager::AvoidanceData> BSTArray<IMovementAvoidanceManager::AvoidanceData, BSScrapArrayAllocator>::end() const;
