// The inline functions and templates of headers that the original's compiler wrote out for BSAVObjectEvent.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BSAVObjectEvent;
#endif

#ifdef BETAVERSION
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#endif

#ifdef BETAVERSION
template BSTArray<BSTEventSink<BSAVObjectEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSAVObjectEvent> *>::BSTArrayConstIterator(BSTEventSink<BSAVObjectEvent> *const *);
template BSTArrayIterator<BSTEventSink<BSAVObjectEvent> *>::BSTArrayIterator(BSTEventSink<BSAVObjectEvent> **);
template BSTEventSource<BSAVObjectEvent>::BSTEventSource();
template BSTArray<BSTEventSink<BSAVObjectEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSAVObjectEvent> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<BSAVObjectEvent> *>::~BSTArrayIterator();
template bool BSTArrayConstIterator<BSTEventSink<BSAVObjectEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSAVObjectEvent> *> const &) const;
template BSTEventSink<BSAVObjectEvent> *& BSTArrayIterator<BSTEventSink<BSAVObjectEvent> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<BSAVObjectEvent> *> & BSTArrayIterator<BSTEventSink<BSAVObjectEvent> *>::operator++();
template void BSTArray<BSTEventSink<BSAVObjectEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTEventSource<BSAVObjectEvent>::Notify(BSAVObjectEvent const &);
template BSTArrayIterator<BSTEventSink<BSAVObjectEvent> *> BSTArray<BSTEventSink<BSAVObjectEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSAVObjectEvent> *> BSTArray<BSTEventSink<BSAVObjectEvent> *, BSTArrayHeapAllocator>::end();
#endif
