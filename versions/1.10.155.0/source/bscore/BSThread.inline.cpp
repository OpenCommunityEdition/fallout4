// The inline functions and templates of headers that the original's compiler wrote out for BSThread.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSThreadEvent { struct __declspec(dllexport) ThreadEvent; }

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bsthread.h"

template void BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSThreadEvent::ThreadEvent> *const &>(unsigned int, unsigned int, BSTEventSink<BSThreadEvent::ThreadEvent> *const &);
template unsigned int Find<BSTEventSink<BSThreadEvent::ThreadEvent> *, ArrayEqualFunctor<BSTEventSink<BSThreadEvent::ThreadEvent> *, BSTEventSink<BSThreadEvent::ThreadEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSThreadEvent::ThreadEvent> *>(BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSThreadEvent::ThreadEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSThreadEvent::ThreadEvent> *, BSTEventSink<BSThreadEvent::ThreadEvent> *> const &);
template unsigned int Find<BSTEventSink<BSThreadEvent::ThreadEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSThreadEvent::ThreadEvent> *>(BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSThreadEvent::ThreadEvent> *const &);
template bool IsInArray<BSTEventSink<BSThreadEvent::ThreadEvent> *, ArrayEqualFunctor<BSTEventSink<BSThreadEvent::ThreadEvent> *, BSTEventSink<BSThreadEvent::ThreadEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSThreadEvent::ThreadEvent> *>(BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSThreadEvent::ThreadEvent> *const &, ArrayEqualFunctor<BSTEventSink<BSThreadEvent::ThreadEvent> *, BSTEventSink<BSThreadEvent::ThreadEvent> *> const &);
template bool IsInArray<BSTEventSink<BSThreadEvent::ThreadEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSThreadEvent::ThreadEvent> *>(BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSThreadEvent::ThreadEvent> *const &);
template BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent> *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<BSThreadEvent::ThreadEvent> *>::BSTArrayConstIterator(BSTEventSink<BSThreadEvent::ThreadEvent> *const *);
template BSTArrayIterator<BSTEventSink<BSThreadEvent::ThreadEvent> *>::BSTArrayIterator(BSTEventSink<BSThreadEvent::ThreadEvent> **);
template BSTEventSource<BSThreadEvent::ThreadEvent>::BSTEventSource<BSThreadEvent::ThreadEvent>();
template BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent> *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<BSThreadEvent::ThreadEvent> *>::~BSTArrayConstIterator<BSTEventSink<BSThreadEvent::ThreadEvent> *>();
template BSTArrayIterator<BSTEventSink<BSThreadEvent::ThreadEvent> *>::~BSTArrayIterator<BSTEventSink<BSThreadEvent::ThreadEvent> *>();
template bool BSTArrayConstIterator<BSTEventSink<BSThreadEvent::ThreadEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSThreadEvent::ThreadEvent> *> const &) const;
template BSTEventSink<BSThreadEvent::ThreadEvent> *const & BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSThreadEvent::ThreadEvent> *& BSTArrayIterator<BSTEventSink<BSThreadEvent::ThreadEvent> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<BSThreadEvent::ThreadEvent> *> & BSTArrayIterator<BSTEventSink<BSThreadEvent::ThreadEvent> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<BSThreadEvent::ThreadEvent> *, BSTEventSink<BSThreadEvent::ThreadEvent> *>::operator()(BSTEventSink<BSThreadEvent::ThreadEvent> *const &, BSTEventSink<BSThreadEvent::ThreadEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSThreadEvent::ThreadEvent> *const &);
template unsigned int BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<BSThreadEvent::ThreadEvent>::Notify(BSThreadEvent::ThreadEvent const &);
template void BSTEventSource<BSThreadEvent::ThreadEvent>::RegisterSink(BSTEventSink<BSThreadEvent::ThreadEvent> *);
template void BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<BSThreadEvent::ThreadEvent>::UnregisterSink(BSTEventSink<BSThreadEvent::ThreadEvent> *);
template BSTArrayIterator<BSTEventSink<BSThreadEvent::ThreadEvent> *> BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSThreadEvent::ThreadEvent> *> BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent> *, BSTArrayHeapAllocator>::end();
