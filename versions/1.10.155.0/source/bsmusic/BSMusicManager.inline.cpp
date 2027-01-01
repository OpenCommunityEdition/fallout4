// The inline functions and templates of headers that the original's compiler wrote out for BSMusicManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSIMusicType;

#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstbinaryheap.h"
#include "bscore/bstbinaryheap.inl"
#include "bscore/bstevent.h"
#include "bscore/bstpriorityqueue.h"
#include "bsmusic/bsimusictype.h"
#include "bsmusic/bsmusicevent.h"
#include "bsmusic/bsmusicmanager.local.h"
#ifdef BETAVERSION
#include "bscore/bsscraparray.h"
#include "bscore/bstarrayalg.inl"
#endif

template void BSTArray<BSTEventSink<BSMusicEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSMusicEvent> *const &>(unsigned int, unsigned int, BSTEventSink<BSMusicEvent> *const &);
template void BSTArray<BSIMusicType *, BSTArrayHeapAllocator>::ConstructItems<BSIMusicType *const &>(unsigned int, unsigned int, BSIMusicType *const &);
template unsigned int Find<BSTEventSink<BSMusicEvent> *, ArrayEqualFunctor<BSTEventSink<BSMusicEvent> *, BSTEventSink<BSMusicEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSMusicEvent> *>(BSTArray<BSTEventSink<BSMusicEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSMusicEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSMusicEvent> *, BSTEventSink<BSMusicEvent> *> const &);
template unsigned int Find<BSTEventSink<BSMusicEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSMusicEvent> *>(BSTArray<BSTEventSink<BSMusicEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSMusicEvent> *const &);
template bool IsInArray<BSTEventSink<BSMusicEvent> *, ArrayEqualFunctor<BSTEventSink<BSMusicEvent> *, BSTEventSink<BSMusicEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSMusicEvent> *>(BSTArray<BSTEventSink<BSMusicEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSMusicEvent> *const &, ArrayEqualFunctor<BSTEventSink<BSMusicEvent> *, BSTEventSink<BSMusicEvent> *> const &);
template bool IsInArray<BSTEventSink<BSMusicEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSMusicEvent> *>(BSTArray<BSTEventSink<BSMusicEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSMusicEvent> *const &);
template bool BSTBinaryHeap<BSIMusicType *, TrackPriorityCompareFunctor, BSTArrayHeapAllocator>::RemoveAtImpl<InternalBinaryHeapAlg::FindFunctor<BSIMusicType *>>(InternalBinaryHeapAlg::FindFunctor<BSIMusicType *> const &);
template BSTArray<BSTEventSink<BSMusicEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSIMusicType *, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArrayConstIterator<BSTEventSink<BSMusicEvent> *>::BSTArrayConstIterator(BSTEventSink<BSMusicEvent> *const *);
template BSTArrayIterator<BSTEventSink<BSMusicEvent> *>::BSTArrayIterator(BSTEventSink<BSMusicEvent> **);
template BSTBinaryHeap<BSIMusicType *, TrackPriorityCompareFunctor, BSTArrayHeapAllocator>::BSTBinaryHeap(unsigned int);
template BSTDefaultBinaryHeap<BSIMusicType *, TrackPriorityCompareFunctor>::BSTDefaultBinaryHeap(unsigned int);
template BSTEventSource<BSMusicEvent>::BSTEventSource();
template BSTPriorityQueue<BSIMusicType *, TrackPriorityCompareFunctor, ::BSTDefaultBinaryHeap>::BSTPriorityQueue(unsigned int);
template InternalBinaryHeapAlg::FindFunctor<BSIMusicType *>::FindFunctor(BSIMusicType *const &);
template BSTArray<BSTEventSink<BSMusicEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSIMusicType *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSMusicEvent> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<BSMusicEvent> *>::~BSTArrayIterator();
template BSTBinaryHeap<BSIMusicType *, TrackPriorityCompareFunctor, BSTArrayHeapAllocator>::~BSTBinaryHeap();
template BSTDefaultBinaryHeap<BSIMusicType *, TrackPriorityCompareFunctor>::~BSTDefaultBinaryHeap();
template BSTEventSink<BSMusicEvent>::~BSTEventSink();
template bool BSTArrayConstIterator<BSTEventSink<BSMusicEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSMusicEvent> *> const &) const;
template BSTEventSink<BSMusicEvent> *const & BSTArray<BSTEventSink<BSMusicEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSIMusicType *& BSTArray<BSIMusicType *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSIMusicType *const & BSTArray<BSIMusicType *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSMusicEvent> *& BSTArrayIterator<BSTEventSink<BSMusicEvent> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<BSMusicEvent> *> & BSTArrayIterator<BSTEventSink<BSMusicEvent> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<BSMusicEvent> *, BSTEventSink<BSMusicEvent> *>::operator()(BSTEventSink<BSMusicEvent> *const &, BSTEventSink<BSMusicEvent> *const &) const;
template bool InternalBinaryHeapAlg::FindFunctor<BSIMusicType *>::operator()(BSIMusicType *const &) const;
template unsigned int BSTArray<BSTEventSink<BSMusicEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSMusicEvent> *const &);
template unsigned int BSTArray<BSIMusicType *, BSTArrayHeapAllocator>::Add(BSIMusicType *const &);
template unsigned int BSTArray<BSTEventSink<BSMusicEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSIMusicType *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<BSMusicEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSIMusicType *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTPriorityQueue<BSIMusicType *, TrackPriorityCompareFunctor, ::BSTDefaultBinaryHeap>::Clear(bool);
template void BSTBinaryHeap<BSIMusicType *, TrackPriorityCompareFunctor, BSTArrayHeapAllocator>::ClearImpl(bool);
template void BSTArray<BSTEventSink<BSMusicEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSIMusicType *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSIMusicType *const & BSTArray<BSIMusicType *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool BSTArray<BSIMusicType *, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTArray<BSTEventSink<BSMusicEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<BSMusicEvent>::Notify(BSMusicEvent const &);
template bool BSTPriorityQueue<BSIMusicType *, TrackPriorityCompareFunctor, ::BSTDefaultBinaryHeap>::Peek(BSIMusicType *&) const;
template bool BSTBinaryHeap<BSIMusicType *, TrackPriorityCompareFunctor, BSTArrayHeapAllocator>::PeekImpl(BSIMusicType *&) const;
template bool BSTPriorityQueue<BSIMusicType *, TrackPriorityCompareFunctor, ::BSTDefaultBinaryHeap>::Push(BSIMusicType *const &);
template bool BSTBinaryHeap<BSIMusicType *, TrackPriorityCompareFunctor, BSTArrayHeapAllocator>::PushImpl(BSIMusicType *const &);
template void BSTEventSource<BSMusicEvent>::RegisterSink(BSTEventSink<BSMusicEvent> *);
template void BSTPriorityQueue<BSIMusicType *, TrackPriorityCompareFunctor, ::BSTDefaultBinaryHeap>::Remove(BSIMusicType *const &);
template void BSTArray<BSTEventSink<BSMusicEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTBinaryHeap<BSIMusicType *, TrackPriorityCompareFunctor, BSTArrayHeapAllocator>::RemoveImpl(BSIMusicType *const &);
template void BSTArray<BSIMusicType *, BSTArrayHeapAllocator>::RemoveLast();
template void BSTArray<BSIMusicType *, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<BSIMusicType *, 8>::Swap(BSIMusicType **, BSIMusicType **);
template void BSTEventSource<BSMusicEvent>::UnregisterSink(BSTEventSink<BSMusicEvent> *);
template BSTArrayIterator<BSTEventSink<BSMusicEvent> *> BSTArray<BSTEventSink<BSMusicEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSMusicEvent> *> BSTArray<BSTEventSink<BSMusicEvent> *, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template void BSTArray<BSIMusicType *, BSScrapArrayAllocator>::ConstructItems<BSIMusicType *const &>(unsigned int, unsigned int, BSIMusicType *const &);
template BSScrapArray<BSIMusicType *>::BSScrapArray(unsigned int);
template BSTArray<BSIMusicType *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArrayConstIterator<BSIMusicType *>::BSTArrayConstIterator(BSIMusicType *const *);
template BSTArrayIterator<BSIMusicType *>::BSTArrayIterator(BSIMusicType **);
template BSTArray<BSIMusicType *, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<BSIMusicType *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSIMusicType *>::~BSTArrayIterator();
template bool BSTArrayConstIterator<BSIMusicType *>::operator!=(BSTArrayConstIterator<BSIMusicType *> const &) const;
template BSIMusicType *& BSTArray<BSIMusicType *, BSScrapArrayAllocator>::operator[](unsigned int);
template BSIMusicType *const & BSTArrayConstIterator<BSIMusicType *>::operator*() const;
template BSIMusicType *& BSTArrayIterator<BSIMusicType *>::operator*() const;
template BSTArrayConstIterator<BSIMusicType *> & BSTArrayConstIterator<BSIMusicType *>::operator++();
template BSTArrayIterator<BSIMusicType *> & BSTArrayIterator<BSIMusicType *>::operator++();
template unsigned int BSTArray<BSIMusicType *, BSScrapArrayAllocator>::Add(BSIMusicType *const &);
template unsigned int BSTArray<BSIMusicType *, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<BSIMusicType *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSIMusicType *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BSIMusicType *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template unsigned int BSTPriorityQueue<BSIMusicType *, TrackPriorityCompareFunctor, ::BSTDefaultBinaryHeap>::QSize() const;
template unsigned int BSTBinaryHeap<BSIMusicType *, TrackPriorityCompareFunctor, BSTArrayHeapAllocator>::QSizeImpl() const;
template void BSTArray<BSIMusicType *, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template BSTArrayIterator<BSIMusicType *> BSTArray<BSIMusicType *, BSScrapArrayAllocator>::begin();
template BSTArrayConstIterator<BSIMusicType *> BSTArray<BSIMusicType *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSIMusicType *> BSTArray<BSIMusicType *, BSScrapArrayAllocator>::end();
template BSTArrayConstIterator<BSIMusicType *> BSTArray<BSIMusicType *, BSTArrayHeapAllocator>::end() const;
#endif
