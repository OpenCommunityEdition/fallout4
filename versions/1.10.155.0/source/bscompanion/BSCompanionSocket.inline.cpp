// The inline functions and templates of headers that the original's compiler wrote out for BSCompanionSocket.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSSocket;

#include "bscompanion/bscompanionconnection.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bssystem/bssocket.h"

template void BSTArray<BSTEventSink<OnCompanionDisconnected::Event> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<OnCompanionDisconnected::Event> *const &>(unsigned int, unsigned int, BSTEventSink<OnCompanionDisconnected::Event> *const &);
template unsigned int Find<BSTEventSink<OnCompanionDisconnected::Event> *, ArrayEqualFunctor<BSTEventSink<OnCompanionDisconnected::Event> *, BSTEventSink<OnCompanionDisconnected::Event> *>, BSTArrayHeapAllocator, BSTEventSink<OnCompanionDisconnected::Event> *>(BSTArray<BSTEventSink<OnCompanionDisconnected::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<OnCompanionDisconnected::Event> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<OnCompanionDisconnected::Event> *, BSTEventSink<OnCompanionDisconnected::Event> *> const &);
template unsigned int Find<BSTEventSink<OnCompanionDisconnected::Event> *, BSTArrayHeapAllocator, BSTEventSink<OnCompanionDisconnected::Event> *>(BSTArray<BSTEventSink<OnCompanionDisconnected::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<OnCompanionDisconnected::Event> *const &);
template bool IsInArray<BSTEventSink<OnCompanionDisconnected::Event> *, ArrayEqualFunctor<BSTEventSink<OnCompanionDisconnected::Event> *, BSTEventSink<OnCompanionDisconnected::Event> *>, BSTArrayHeapAllocator, BSTEventSink<OnCompanionDisconnected::Event> *>(BSTArray<BSTEventSink<OnCompanionDisconnected::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<OnCompanionDisconnected::Event> *const &, ArrayEqualFunctor<BSTEventSink<OnCompanionDisconnected::Event> *, BSTEventSink<OnCompanionDisconnected::Event> *> const &);
template bool IsInArray<BSTEventSink<OnCompanionDisconnected::Event> *, BSTArrayHeapAllocator, BSTEventSink<OnCompanionDisconnected::Event> *>(BSTArray<BSTEventSink<OnCompanionDisconnected::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<OnCompanionDisconnected::Event> *const &);
template BSTArray<BSTEventSink<OnCompanionDisconnected::Event> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<OnCompanionDisconnected::Event> *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<OnCompanionDisconnected::Event> *>::BSTArrayConstIterator(BSTEventSink<OnCompanionDisconnected::Event> *const *);
template BSTArrayIterator<BSTEventSink<OnCompanionDisconnected::Event> *>::BSTArrayIterator(BSTEventSink<OnCompanionDisconnected::Event> **);
template BSTEventSource<OnCompanionDisconnected::Event>::BSTEventSource<OnCompanionDisconnected::Event>();
template BSTArray<BSTEventSink<OnCompanionDisconnected::Event> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<OnCompanionDisconnected::Event> *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<OnCompanionDisconnected::Event> *>::~BSTArrayConstIterator<BSTEventSink<OnCompanionDisconnected::Event> *>();
template BSTArrayIterator<BSTEventSink<OnCompanionDisconnected::Event> *>::~BSTArrayIterator<BSTEventSink<OnCompanionDisconnected::Event> *>();
template bool BSTArrayConstIterator<BSTEventSink<OnCompanionDisconnected::Event> *>::operator!=(BSTArrayConstIterator<BSTEventSink<OnCompanionDisconnected::Event> *> const &) const;
template BSTEventSink<OnCompanionDisconnected::Event> *const & BSTArray<BSTEventSink<OnCompanionDisconnected::Event> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<OnCompanionDisconnected::Event> *& BSTArrayIterator<BSTEventSink<OnCompanionDisconnected::Event> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<OnCompanionDisconnected::Event> *> & BSTArrayIterator<BSTEventSink<OnCompanionDisconnected::Event> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<OnCompanionDisconnected::Event> *, BSTEventSink<OnCompanionDisconnected::Event> *>::operator()(BSTEventSink<OnCompanionDisconnected::Event> *const &, BSTEventSink<OnCompanionDisconnected::Event> *const &) const;
template unsigned int BSTArray<BSTEventSink<OnCompanionDisconnected::Event> *, BSTArrayHeapAllocator>::Add(BSTEventSink<OnCompanionDisconnected::Event> *const &);
template unsigned int BSTArray<BSTEventSink<OnCompanionDisconnected::Event> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<OnCompanionDisconnected::Event> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<OnCompanionDisconnected::Event> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<OnCompanionDisconnected::Event> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<OnCompanionDisconnected::Event>::Notify(OnCompanionDisconnected::Event const &);
template void BSTEventSource<OnCompanionDisconnected::Event>::RegisterSink(BSTEventSink<OnCompanionDisconnected::Event> *);
template void BSTArray<BSTEventSink<OnCompanionDisconnected::Event> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<OnCompanionDisconnected::Event>::UnregisterSink(BSTEventSink<OnCompanionDisconnected::Event> *);
template BSTArrayIterator<BSTEventSink<OnCompanionDisconnected::Event> *> BSTArray<BSTEventSink<OnCompanionDisconnected::Event> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<OnCompanionDisconnected::Event> *> BSTArray<BSTEventSink<OnCompanionDisconnected::Event> *, BSTArrayHeapAllocator>::end();
