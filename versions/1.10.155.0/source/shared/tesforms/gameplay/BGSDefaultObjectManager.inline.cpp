// The inline functions and templates of headers that the original's compiler wrote out for BGSDefaultObjectManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"

template void BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<DefaultObjectsReadyEvent::Event> *const &>(unsigned int, unsigned int, BSTEventSink<DefaultObjectsReadyEvent::Event> *const &);
template unsigned int Find<BSTEventSink<DefaultObjectsReadyEvent::Event> *, ArrayEqualFunctor<BSTEventSink<DefaultObjectsReadyEvent::Event> *, BSTEventSink<DefaultObjectsReadyEvent::Event> *>, BSTArrayHeapAllocator, BSTEventSink<DefaultObjectsReadyEvent::Event> *>(BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<DefaultObjectsReadyEvent::Event> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<DefaultObjectsReadyEvent::Event> *, BSTEventSink<DefaultObjectsReadyEvent::Event> *> const &);
template unsigned int Find<BSTEventSink<DefaultObjectsReadyEvent::Event> *, BSTArrayHeapAllocator, BSTEventSink<DefaultObjectsReadyEvent::Event> *>(BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<DefaultObjectsReadyEvent::Event> *const &);
template bool IsInArray<BSTEventSink<DefaultObjectsReadyEvent::Event> *, ArrayEqualFunctor<BSTEventSink<DefaultObjectsReadyEvent::Event> *, BSTEventSink<DefaultObjectsReadyEvent::Event> *>, BSTArrayHeapAllocator, BSTEventSink<DefaultObjectsReadyEvent::Event> *>(BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<DefaultObjectsReadyEvent::Event> *const &, ArrayEqualFunctor<BSTEventSink<DefaultObjectsReadyEvent::Event> *, BSTEventSink<DefaultObjectsReadyEvent::Event> *> const &);
template bool IsInArray<BSTEventSink<DefaultObjectsReadyEvent::Event> *, BSTArrayHeapAllocator, BSTEventSink<DefaultObjectsReadyEvent::Event> *>(BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<DefaultObjectsReadyEvent::Event> *const &);
template BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event> *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<DefaultObjectsReadyEvent::Event> *>::BSTArrayConstIterator(BSTEventSink<DefaultObjectsReadyEvent::Event> *const *);
template BSTArrayIterator<BSTEventSink<DefaultObjectsReadyEvent::Event> *>::BSTArrayIterator(BSTEventSink<DefaultObjectsReadyEvent::Event> **);
template BSTEventSource<DefaultObjectsReadyEvent::Event>::BSTEventSource<DefaultObjectsReadyEvent::Event>();
template BSTSingletonImplicit<BGSDefaultObjectManager>::BSTSingletonImplicit<BGSDefaultObjectManager>();
template BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event> *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<DefaultObjectsReadyEvent::Event> *>::~BSTArrayConstIterator<BSTEventSink<DefaultObjectsReadyEvent::Event> *>();
template BSTArrayIterator<BSTEventSink<DefaultObjectsReadyEvent::Event> *>::~BSTArrayIterator<BSTEventSink<DefaultObjectsReadyEvent::Event> *>();
template BSTSingletonImplicit<BGSDefaultObjectManager>::~BSTSingletonImplicit<BGSDefaultObjectManager>();
template bool BSTArrayConstIterator<BSTEventSink<DefaultObjectsReadyEvent::Event> *>::operator!=(BSTArrayConstIterator<BSTEventSink<DefaultObjectsReadyEvent::Event> *> const &) const;
template BSTEventSink<DefaultObjectsReadyEvent::Event> *const & BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<DefaultObjectsReadyEvent::Event> *& BSTArrayIterator<BSTEventSink<DefaultObjectsReadyEvent::Event> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<DefaultObjectsReadyEvent::Event> *> & BSTArrayIterator<BSTEventSink<DefaultObjectsReadyEvent::Event> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<DefaultObjectsReadyEvent::Event> *, BSTEventSink<DefaultObjectsReadyEvent::Event> *>::operator()(BSTEventSink<DefaultObjectsReadyEvent::Event> *const &, BSTEventSink<DefaultObjectsReadyEvent::Event> *const &) const;
template unsigned int BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event> *, BSTArrayHeapAllocator>::Add(BSTEventSink<DefaultObjectsReadyEvent::Event> *const &);
template unsigned int BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<DefaultObjectsReadyEvent::Event>::Notify(DefaultObjectsReadyEvent::Event const &);
template void BSTEventSource<DefaultObjectsReadyEvent::Event>::RegisterSink(BSTEventSink<DefaultObjectsReadyEvent::Event> *);
template void BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<DefaultObjectsReadyEvent::Event>::UnregisterSink(BSTEventSink<DefaultObjectsReadyEvent::Event> *);
template BSTArrayIterator<BSTEventSink<DefaultObjectsReadyEvent::Event> *> BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<DefaultObjectsReadyEvent::Event> *> BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event> *, BSTArrayHeapAllocator>::end();
