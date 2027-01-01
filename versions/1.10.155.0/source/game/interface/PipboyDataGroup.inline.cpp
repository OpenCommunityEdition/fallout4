// The inline functions and templates of headers that the original's compiler wrote out for PipboyDataGroup.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) PipboyDataGroup;

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "game/interface/pipboydatagroup.h"

template void BSTArray<BSTEventSink<PipboyValueChangedEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<PipboyValueChangedEvent> *const &>(unsigned int, unsigned int, BSTEventSink<PipboyValueChangedEvent> *const &);
template unsigned int Find<BSTEventSink<PipboyValueChangedEvent> *, ArrayEqualFunctor<BSTEventSink<PipboyValueChangedEvent> *, BSTEventSink<PipboyValueChangedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<PipboyValueChangedEvent> *>(BSTArray<BSTEventSink<PipboyValueChangedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PipboyValueChangedEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<PipboyValueChangedEvent> *, BSTEventSink<PipboyValueChangedEvent> *> const &);
template unsigned int Find<BSTEventSink<PipboyValueChangedEvent> *, BSTArrayHeapAllocator, BSTEventSink<PipboyValueChangedEvent> *>(BSTArray<BSTEventSink<PipboyValueChangedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PipboyValueChangedEvent> *const &);
template bool IsInArray<BSTEventSink<PipboyValueChangedEvent> *, ArrayEqualFunctor<BSTEventSink<PipboyValueChangedEvent> *, BSTEventSink<PipboyValueChangedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<PipboyValueChangedEvent> *>(BSTArray<BSTEventSink<PipboyValueChangedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PipboyValueChangedEvent> *const &, ArrayEqualFunctor<BSTEventSink<PipboyValueChangedEvent> *, BSTEventSink<PipboyValueChangedEvent> *> const &);
template bool IsInArray<BSTEventSink<PipboyValueChangedEvent> *, BSTArrayHeapAllocator, BSTEventSink<PipboyValueChangedEvent> *>(BSTArray<BSTEventSink<PipboyValueChangedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PipboyValueChangedEvent> *const &);
template BSTArray<BSTEventSink<PipboyValueChangedEvent> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<PipboyValueChangedEvent> *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<PipboyValueChangedEvent> *>::BSTArrayConstIterator(BSTEventSink<PipboyValueChangedEvent> *const *);
template BSTArrayIterator<BSTEventSink<PipboyValueChangedEvent> *>::BSTArrayIterator(BSTEventSink<PipboyValueChangedEvent> **);
template BSTEventSource<PipboyValueChangedEvent>::BSTEventSource<PipboyValueChangedEvent>();
template BSTArray<BSTEventSink<PipboyValueChangedEvent> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<PipboyValueChangedEvent> *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<PipboyValueChangedEvent> *>::~BSTArrayConstIterator<BSTEventSink<PipboyValueChangedEvent> *>();
template BSTArrayIterator<BSTEventSink<PipboyValueChangedEvent> *>::~BSTArrayIterator<BSTEventSink<PipboyValueChangedEvent> *>();
template BSTEventSource<PipboyValueChangedEvent>::~BSTEventSource<PipboyValueChangedEvent>();
template bool BSTArrayConstIterator<BSTEventSink<PipboyValueChangedEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<PipboyValueChangedEvent> *> const &) const;
template BSTEventSink<PipboyValueChangedEvent> *const & BSTArray<BSTEventSink<PipboyValueChangedEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<PipboyValueChangedEvent> *& BSTArrayIterator<BSTEventSink<PipboyValueChangedEvent> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<PipboyValueChangedEvent> *> & BSTArrayIterator<BSTEventSink<PipboyValueChangedEvent> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<PipboyValueChangedEvent> *, BSTEventSink<PipboyValueChangedEvent> *>::operator()(BSTEventSink<PipboyValueChangedEvent> *const &, BSTEventSink<PipboyValueChangedEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<PipboyValueChangedEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<PipboyValueChangedEvent> *const &);
template unsigned int BSTArray<BSTEventSink<PipboyValueChangedEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<PipboyValueChangedEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<PipboyValueChangedEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<PipboyValueChangedEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<PipboyValueChangedEvent>::Notify(PipboyValueChangedEvent const &);
template void BSTArray<BSTEventSink<PipboyValueChangedEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<BSTEventSink<PipboyValueChangedEvent> *> BSTArray<BSTEventSink<PipboyValueChangedEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<PipboyValueChangedEvent> *> BSTArray<BSTEventSink<PipboyValueChangedEvent> *, BSTArrayHeapAllocator>::end();
