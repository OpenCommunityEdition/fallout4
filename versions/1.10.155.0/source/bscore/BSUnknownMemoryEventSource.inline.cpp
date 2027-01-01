// The inline functions and templates of headers that the original's compiler wrote out for BSUnknownMemoryEventSource.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#endif

#ifdef BETAVERSION
// template void BSTArray<BSTEventSink<UnknownMemory::UnknownMemoryEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<UnknownMemory::UnknownMemoryEvent> *const &>(unsigned int, unsigned int, BSTEventSink<UnknownMemory::UnknownMemoryEvent> *const &);
#ifndef BETAVERSION
template unsigned int Find<BSTEventSink<UnknownMemory::UnknownMemoryEvent> *, ArrayEqualFunctor<BSTEventSink<UnknownMemory::UnknownMemoryEvent> *, BSTEventSink<UnknownMemory::UnknownMemoryEvent> *>, BSTArrayHeapAllocator, BSTEventSink<UnknownMemory::UnknownMemoryEvent> *>(BSTArray<BSTEventSink<UnknownMemory::UnknownMemoryEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<UnknownMemory::UnknownMemoryEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<UnknownMemory::UnknownMemoryEvent> *, BSTEventSink<UnknownMemory::UnknownMemoryEvent> *> const &);
#endif
#ifndef BETAVERSION
template unsigned int Find<BSTEventSink<UnknownMemory::UnknownMemoryEvent> *, BSTArrayHeapAllocator, BSTEventSink<UnknownMemory::UnknownMemoryEvent> *>(BSTArray<BSTEventSink<UnknownMemory::UnknownMemoryEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<UnknownMemory::UnknownMemoryEvent> *const &);
#endif
#ifndef BETAVERSION
template bool IsInArray<BSTEventSink<UnknownMemory::UnknownMemoryEvent> *, ArrayEqualFunctor<BSTEventSink<UnknownMemory::UnknownMemoryEvent> *, BSTEventSink<UnknownMemory::UnknownMemoryEvent> *>, BSTArrayHeapAllocator, BSTEventSink<UnknownMemory::UnknownMemoryEvent> *>(BSTArray<BSTEventSink<UnknownMemory::UnknownMemoryEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<UnknownMemory::UnknownMemoryEvent> *const &, ArrayEqualFunctor<BSTEventSink<UnknownMemory::UnknownMemoryEvent> *, BSTEventSink<UnknownMemory::UnknownMemoryEvent> *> const &);
#endif
#ifndef BETAVERSION
template bool IsInArray<BSTEventSink<UnknownMemory::UnknownMemoryEvent> *, BSTArrayHeapAllocator, BSTEventSink<UnknownMemory::UnknownMemoryEvent> *>(BSTArray<BSTEventSink<UnknownMemory::UnknownMemoryEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<UnknownMemory::UnknownMemoryEvent> *const &);
#endif
#ifndef BETAVERSION
template BSTArray<BSTEventSink<UnknownMemory::UnknownMemoryEvent> *, BSTArrayHeapAllocator>::BSTArray();
#endif
#ifndef BETAVERSION
template BSTArrayConstIterator<BSTEventSink<UnknownMemory::UnknownMemoryEvent> *>::BSTArrayConstIterator(BSTEventSink<UnknownMemory::UnknownMemoryEvent> *const *);
#endif
#ifndef BETAVERSION
template BSTArrayIterator<BSTEventSink<UnknownMemory::UnknownMemoryEvent> *>::BSTArrayIterator(BSTEventSink<UnknownMemory::UnknownMemoryEvent> **);
#endif
#ifndef BETAVERSION
template BSTEventSource<UnknownMemory::UnknownMemoryEvent>::BSTEventSource();
#endif
#ifndef BETAVERSION
template BSTSingletonImplicit<UnknownMemory::UnknownMemoryEventSource>::BSTSingletonImplicit();
#endif
#ifndef BETAVERSION
template BSTArray<BSTEventSink<UnknownMemory::UnknownMemoryEvent> *, BSTArrayHeapAllocator>::~BSTArray();
#endif
#ifndef BETAVERSION
template BSTArrayConstIterator<BSTEventSink<UnknownMemory::UnknownMemoryEvent> *>::~BSTArrayConstIterator();
#endif
#ifndef BETAVERSION
template BSTArrayIterator<BSTEventSink<UnknownMemory::UnknownMemoryEvent> *>::~BSTArrayIterator();
#endif
#ifndef BETAVERSION
template BSTEventSource<UnknownMemory::UnknownMemoryEvent>::~BSTEventSource();
#endif
#ifndef BETAVERSION
template BSTSingletonImplicit<UnknownMemory::UnknownMemoryEventSource>::~BSTSingletonImplicit();
#endif
#ifndef BETAVERSION
template bool BSTArrayConstIterator<BSTEventSink<UnknownMemory::UnknownMemoryEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<UnknownMemory::UnknownMemoryEvent> *> const &) const;
#endif
#ifndef BETAVERSION
template BSTEventSink<UnknownMemory::UnknownMemoryEvent> *const & BSTArray<BSTEventSink<UnknownMemory::UnknownMemoryEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
#endif
#ifndef BETAVERSION
template BSTEventSink<UnknownMemory::UnknownMemoryEvent> *& BSTArrayIterator<BSTEventSink<UnknownMemory::UnknownMemoryEvent> *>::operator*() const;
#endif
#ifndef BETAVERSION
template BSTArrayIterator<BSTEventSink<UnknownMemory::UnknownMemoryEvent> *> & BSTArrayIterator<BSTEventSink<UnknownMemory::UnknownMemoryEvent> *>::operator++();
#endif
#ifndef BETAVERSION
template bool ArrayEqualFunctor<BSTEventSink<UnknownMemory::UnknownMemoryEvent> *, BSTEventSink<UnknownMemory::UnknownMemoryEvent> *>::operator()(BSTEventSink<UnknownMemory::UnknownMemoryEvent> *const &, BSTEventSink<UnknownMemory::UnknownMemoryEvent> *const &) const;
#endif
#ifndef BETAVERSION
template unsigned int BSTArray<BSTEventSink<UnknownMemory::UnknownMemoryEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<UnknownMemory::UnknownMemoryEvent> *const &);
#endif
#ifndef BETAVERSION
template unsigned int BSTArray<BSTEventSink<UnknownMemory::UnknownMemoryEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
#endif
#ifndef BETAVERSION
template void BSTArray<BSTEventSink<UnknownMemory::UnknownMemoryEvent> *, BSTArrayHeapAllocator>::Clear(bool);
#endif
#ifndef BETAVERSION
template void BSTArray<BSTEventSink<UnknownMemory::UnknownMemoryEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
#endif
#ifndef BETAVERSION
template void BSTArray<BSTEventSink<UnknownMemory::UnknownMemoryEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
#endif
#ifndef BETAVERSION
template void BSTEventSource<UnknownMemory::UnknownMemoryEvent>::Notify(UnknownMemory::UnknownMemoryEvent const &);
#endif
#ifndef BETAVERSION
template void BSTEventSource<UnknownMemory::UnknownMemoryEvent>::RegisterSink(BSTEventSink<UnknownMemory::UnknownMemoryEvent> *);
#endif
#ifndef BETAVERSION
template void BSTArray<BSTEventSink<UnknownMemory::UnknownMemoryEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
#endif
#ifndef BETAVERSION
template void BSTEventSource<UnknownMemory::UnknownMemoryEvent>::UnregisterSink(BSTEventSink<UnknownMemory::UnknownMemoryEvent> *);
#endif
#ifndef BETAVERSION
template BSTArrayIterator<BSTEventSink<UnknownMemory::UnknownMemoryEvent> *> BSTArray<BSTEventSink<UnknownMemory::UnknownMemoryEvent> *, BSTArrayHeapAllocator>::begin();
#endif
#ifndef BETAVERSION
template BSTArrayIterator<BSTEventSink<UnknownMemory::UnknownMemoryEvent> *> BSTArray<BSTEventSink<UnknownMemory::UnknownMemoryEvent> *, BSTArrayHeapAllocator>::end();
#endif
#endif
