// The inline functions and templates of headers that the original's compiler wrote out for BSCore.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSTGlobalEvent;

#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstsingleton.h"

template BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *>::BSTArrayConstIterator(BSTEventSink<BSTGlobalEvent::KillSDMEvent> *const *);
template BSTArrayIterator<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *>::BSTArrayIterator(BSTEventSink<BSTGlobalEvent::KillSDMEvent> **);
template BSTEventSource<BSTGlobalEvent::KillSDMEvent>::BSTEventSource();
template BSTSingletonSDM<BSTGlobalEvent, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent>::BSTSingletonSDMOpStaticBuffer();
template BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *>::~BSTArrayIterator();
template BSTEventSource<BSTGlobalEvent::KillSDMEvent>::~BSTEventSource();
template BSTSingletonSDM<BSTGlobalEvent, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent>::~BSTSingletonSDMOpStaticBuffer();
template bool BSTArrayConstIterator<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *> const &) const;
template BSTEventSink<BSTGlobalEvent::KillSDMEvent> *& BSTArrayIterator<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *> & BSTArrayIterator<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *>::operator++();
template void BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template BSTGlobalEvent * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent>::Create();
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent>::Destroy(BSTGlobalEvent *);
template void BSTSingletonSDM<BSTGlobalEvent, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent>>>::InitSDM();
template void BSTSingletonSDM<BSTGlobalEvent, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent>>>::KillSDM();
template void BSTEventSource<BSTGlobalEvent::KillSDMEvent>::Notify(BSTGlobalEvent::KillSDMEvent const &);
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent>::QBuffer();
template BSTArrayIterator<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *> BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *> BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *, BSTArrayHeapAllocator>::end();
