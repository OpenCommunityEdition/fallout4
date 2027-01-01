// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureSandbox.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstbinaryheap.h"
#include "bscore/bstpriorityqueue.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bspathfinding/bspathingcell.h"
#include "bspathfinding/bspathingstart.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/ai/bgsscenefiller.h"
#include "shared/misc/bgsinteractionutils.h"

template unsigned int BSTArray<int, BSScrapArrayAllocator>::Add<unsigned int>(unsigned int);
template void BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::ConstructItems<BSTTuple<unsigned int, float> const &>(unsigned int, unsigned int, BSTTuple<unsigned int, float> const &);
template void BSTArray<int, BSScrapArrayAllocator>::ConstructItems<unsigned int>(unsigned int, unsigned int, unsigned int);
template BSScrapArray<int>::BSScrapArray(unsigned int);
template BSTArray<int, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTBinaryHeap<BSTTuple<unsigned int, float>, TupleUtils::SecondObjectGreaterThanOperator<unsigned int, float>, BSTArrayHeapAllocator>::BSTBinaryHeap<BSTTuple<unsigned int, float>, TupleUtils::SecondObjectGreaterThanOperator<unsigned int, float>, BSTArrayHeapAllocator>(unsigned int);
template BSTDefaultBinaryHeap<BSTTuple<unsigned int, float>, TupleUtils::SecondObjectGreaterThanOperator<unsigned int, float>>::BSTDefaultBinaryHeap<BSTTuple<unsigned int, float>, TupleUtils::SecondObjectGreaterThanOperator<unsigned int, float>>(unsigned int);
template BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> const &);
template BSTTuple<unsigned int, float>::BSTTuple(unsigned int const &, float const &);
template BSTTuple<unsigned int, float>::BSTTuple(BSTTuple<unsigned int, float> const &);
template BSTTuple<unsigned int, float>::BSTTuple();
template TupleUtils::SecondObjectGreaterThanOperator<unsigned int, float>::SecondObjectGreaterThanOperator();
template BSTArray<int, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::~BSTArray();
template BSTBinaryHeap<BSTTuple<unsigned int, float>, TupleUtils::SecondObjectGreaterThanOperator<unsigned int, float>, BSTArrayHeapAllocator>::~BSTBinaryHeap<BSTTuple<unsigned int, float>, TupleUtils::SecondObjectGreaterThanOperator<unsigned int, float>, BSTArrayHeapAllocator>();
template BSTTuple<unsigned int, float> & BSTTuple<unsigned int, float>::operator=(BSTTuple<unsigned int, float> const &);
template int & BSTArray<int, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTTuple<unsigned int, float> & BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::operator[](unsigned int);
template InteractionUtils::EntryPoint & BSTArray<InteractionUtils::EntryPoint, BSScrapArrayAllocator>::operator[](unsigned int);
template BSPathingStart & BSTArray<BSPathingStart, BSTArrayHeapAllocator>::operator[](unsigned int);
template bool TupleUtils::SecondObjectGreaterThanOperator<unsigned int, float>::operator()(BSTTuple<unsigned int, float> const &, BSTTuple<unsigned int, float> const &) const;
template unsigned int BSTArray<int, BSScrapArrayAllocator>::Add(int &&);
template unsigned int BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::Add(BSTTuple<unsigned int, float> const &);
template unsigned int BSTArray<int, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<int, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<int, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTTuple<unsigned int, float> const & BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool BSTArray<int, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template bool BSTPriorityQueue<BSTTuple<unsigned int, float>, TupleUtils::SecondObjectGreaterThanOperator<unsigned int, float>, BSTDefaultBinaryHeap>::Push(BSTTuple<unsigned int, float> const &);
template bool BSTBinaryHeap<BSTTuple<unsigned int, float>, TupleUtils::SecondObjectGreaterThanOperator<unsigned int, float>, BSTArrayHeapAllocator>::PushImpl(BSTTuple<unsigned int, float> const &);
template BGSSceneFillerSingleton & BSTSingletonSDM<BGSSceneFillerSingleton, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BGSSceneFillerSingleton & BSTSingletonSDMBase<BSTSDMTraits<BGSSceneFillerSingleton, BSTSingletonSDMOpStaticBuffer<BGSSceneFillerSingleton>>>::QInstance();
template BGSSceneFillerSingleton *& BSTSingletonSDMBase<BSTSDMTraits<BGSSceneFillerSingleton, BSTSingletonSDMOpStaticBuffer<BGSSceneFillerSingleton>>>::QInstancePtr();
template unsigned int BSTPriorityQueue<BSTTuple<unsigned int, float>, TupleUtils::SecondObjectGreaterThanOperator<unsigned int, float>, BSTDefaultBinaryHeap>::QSize() const;
template unsigned int BSTBinaryHeap<BSTTuple<unsigned int, float>, TupleUtils::SecondObjectGreaterThanOperator<unsigned int, float>, BSTArrayHeapAllocator>::QSizeImpl() const;
template void BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::RemoveLast();
template void BSTTuple<unsigned int, float>::Set(BSTTuple<unsigned int, float> const &);
template void BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
