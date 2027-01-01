// The inline functions and templates of headers that the original's compiler wrote out for BSTrashingEventSource.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#endif

#ifdef BETAVERSION
// template void BSTArray<BSTEventSink<MemoryTrashing::TrashEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<MemoryTrashing::TrashEvent> *const &>(unsigned int, unsigned int, BSTEventSink<MemoryTrashing::TrashEvent> *const &);
#ifndef BETAVERSION
template unsigned int Find<BSTEventSink<MemoryTrashing::TrashEvent> *, ArrayEqualFunctor<BSTEventSink<MemoryTrashing::TrashEvent> *, BSTEventSink<MemoryTrashing::TrashEvent> *>, BSTArrayHeapAllocator, BSTEventSink<MemoryTrashing::TrashEvent> *>(BSTArray<BSTEventSink<MemoryTrashing::TrashEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<MemoryTrashing::TrashEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<MemoryTrashing::TrashEvent> *, BSTEventSink<MemoryTrashing::TrashEvent> *> const &);
#endif
#ifndef BETAVERSION
template unsigned int Find<BSTEventSink<MemoryTrashing::TrashEvent> *, BSTArrayHeapAllocator, BSTEventSink<MemoryTrashing::TrashEvent> *>(BSTArray<BSTEventSink<MemoryTrashing::TrashEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<MemoryTrashing::TrashEvent> *const &);
#endif
#ifndef BETAVERSION
template bool IsInArray<BSTEventSink<MemoryTrashing::TrashEvent> *, ArrayEqualFunctor<BSTEventSink<MemoryTrashing::TrashEvent> *, BSTEventSink<MemoryTrashing::TrashEvent> *>, BSTArrayHeapAllocator, BSTEventSink<MemoryTrashing::TrashEvent> *>(BSTArray<BSTEventSink<MemoryTrashing::TrashEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<MemoryTrashing::TrashEvent> *const &, ArrayEqualFunctor<BSTEventSink<MemoryTrashing::TrashEvent> *, BSTEventSink<MemoryTrashing::TrashEvent> *> const &);
#endif
#ifndef BETAVERSION
template bool IsInArray<BSTEventSink<MemoryTrashing::TrashEvent> *, BSTArrayHeapAllocator, BSTEventSink<MemoryTrashing::TrashEvent> *>(BSTArray<BSTEventSink<MemoryTrashing::TrashEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<MemoryTrashing::TrashEvent> *const &);
#endif
#ifndef BETAVERSION
template BSTArray<BSTEventSink<MemoryTrashing::TrashEvent> *, BSTArrayHeapAllocator>::BSTArray();
#endif
#ifndef BETAVERSION
template BSTArrayConstIterator<BSTEventSink<MemoryTrashing::TrashEvent> *>::BSTArrayConstIterator(BSTEventSink<MemoryTrashing::TrashEvent> *const *);
#endif
#ifndef BETAVERSION
template BSTArrayIterator<BSTEventSink<MemoryTrashing::TrashEvent> *>::BSTArrayIterator(BSTEventSink<MemoryTrashing::TrashEvent> **);
#endif
#ifndef BETAVERSION
template BSTEventSource<MemoryTrashing::TrashEvent>::BSTEventSource();
#endif
#ifndef BETAVERSION
template BSTSingletonImplicit<MemoryTrashing::TrashingEventSource>::BSTSingletonImplicit();
#endif
#ifndef BETAVERSION
template BSTArray<BSTEventSink<MemoryTrashing::TrashEvent> *, BSTArrayHeapAllocator>::~BSTArray();
#endif
#ifndef BETAVERSION
template BSTArrayConstIterator<BSTEventSink<MemoryTrashing::TrashEvent> *>::~BSTArrayConstIterator();
#endif
#ifndef BETAVERSION
template BSTArrayIterator<BSTEventSink<MemoryTrashing::TrashEvent> *>::~BSTArrayIterator();
#endif
#ifndef BETAVERSION
template BSTEventSource<MemoryTrashing::TrashEvent>::~BSTEventSource();
#endif
#ifndef BETAVERSION
template BSTSingletonImplicit<MemoryTrashing::TrashingEventSource>::~BSTSingletonImplicit();
#endif
#ifndef BETAVERSION
template bool BSTArrayConstIterator<BSTEventSink<MemoryTrashing::TrashEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<MemoryTrashing::TrashEvent> *> const &) const;
#endif
#ifndef BETAVERSION
template BSTEventSink<MemoryTrashing::TrashEvent> *const & BSTArray<BSTEventSink<MemoryTrashing::TrashEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
#endif
#ifndef BETAVERSION
template BSTEventSink<MemoryTrashing::TrashEvent> *& BSTArrayIterator<BSTEventSink<MemoryTrashing::TrashEvent> *>::operator*() const;
#endif
#ifndef BETAVERSION
template BSTArrayIterator<BSTEventSink<MemoryTrashing::TrashEvent> *> & BSTArrayIterator<BSTEventSink<MemoryTrashing::TrashEvent> *>::operator++();
#endif
#ifndef BETAVERSION
template bool ArrayEqualFunctor<BSTEventSink<MemoryTrashing::TrashEvent> *, BSTEventSink<MemoryTrashing::TrashEvent> *>::operator()(BSTEventSink<MemoryTrashing::TrashEvent> *const &, BSTEventSink<MemoryTrashing::TrashEvent> *const &) const;
#endif
#ifndef BETAVERSION
template unsigned int BSTArray<BSTEventSink<MemoryTrashing::TrashEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<MemoryTrashing::TrashEvent> *const &);
#endif
#ifndef BETAVERSION
template unsigned int BSTArray<BSTEventSink<MemoryTrashing::TrashEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
#endif
#ifndef BETAVERSION
template void BSTArray<BSTEventSink<MemoryTrashing::TrashEvent> *, BSTArrayHeapAllocator>::Clear(bool);
#endif
#ifndef BETAVERSION
template void BSTArray<BSTEventSink<MemoryTrashing::TrashEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
#endif
#ifndef BETAVERSION
template void BSTArray<BSTEventSink<MemoryTrashing::TrashEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
#endif
#ifndef BETAVERSION
template void BSTEventSource<MemoryTrashing::TrashEvent>::Notify(MemoryTrashing::TrashEvent const &);
#endif
#ifndef BETAVERSION
template void BSTEventSource<MemoryTrashing::TrashEvent>::RegisterSink(BSTEventSink<MemoryTrashing::TrashEvent> *);
#endif
#ifndef BETAVERSION
template void BSTArray<BSTEventSink<MemoryTrashing::TrashEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
#endif
#ifndef BETAVERSION
template void BSTEventSource<MemoryTrashing::TrashEvent>::UnregisterSink(BSTEventSink<MemoryTrashing::TrashEvent> *);
#endif
#ifndef BETAVERSION
template BSTArrayIterator<BSTEventSink<MemoryTrashing::TrashEvent> *> BSTArray<BSTEventSink<MemoryTrashing::TrashEvent> *, BSTArrayHeapAllocator>::begin();
#endif
#ifndef BETAVERSION
template BSTArrayIterator<BSTEventSink<MemoryTrashing::TrashEvent> *> BSTArray<BSTEventSink<MemoryTrashing::TrashEvent> *, BSTArrayHeapAllocator>::end();
#endif
#endif
