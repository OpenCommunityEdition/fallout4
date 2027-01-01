// The inline functions and templates of headers that the original's compiler wrote out for CompanionListener.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CompanionMenuEnabled;

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstvalueevent.h"
#include "game/interface/hud/hudevents.h"

template void BSTArray<BSTEventSink<CompanionMenuEnabled> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<CompanionMenuEnabled> *const &>(unsigned int, unsigned int, BSTEventSink<CompanionMenuEnabled> *const &);
template BSTGlobalEvent::EventSource<CompanionMenuEnabled> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CompanionMenuEnabled>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template unsigned int Find<BSTEventSink<CompanionMenuEnabled> *, ArrayEqualFunctor<BSTEventSink<CompanionMenuEnabled> *, BSTEventSink<CompanionMenuEnabled> *>, BSTArrayHeapAllocator, BSTEventSink<CompanionMenuEnabled> *>(BSTArray<BSTEventSink<CompanionMenuEnabled> *, BSTArrayHeapAllocator> const &, BSTEventSink<CompanionMenuEnabled> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<CompanionMenuEnabled> *, BSTEventSink<CompanionMenuEnabled> *> const &);
template unsigned int Find<BSTEventSink<CompanionMenuEnabled> *, BSTArrayHeapAllocator, BSTEventSink<CompanionMenuEnabled> *>(BSTArray<BSTEventSink<CompanionMenuEnabled> *, BSTArrayHeapAllocator> const &, BSTEventSink<CompanionMenuEnabled> *const &);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<CompanionMenuEnabled>, BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CompanionMenuEnabled>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CompanionMenuEnabled>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template bool IsInArray<BSTEventSink<CompanionMenuEnabled> *, ArrayEqualFunctor<BSTEventSink<CompanionMenuEnabled> *, BSTEventSink<CompanionMenuEnabled> *>, BSTArrayHeapAllocator, BSTEventSink<CompanionMenuEnabled> *>(BSTArray<BSTEventSink<CompanionMenuEnabled> *, BSTArrayHeapAllocator> const &, BSTEventSink<CompanionMenuEnabled> *const &, ArrayEqualFunctor<BSTEventSink<CompanionMenuEnabled> *, BSTEventSink<CompanionMenuEnabled> *> const &);
template bool IsInArray<BSTEventSink<CompanionMenuEnabled> *, BSTArrayHeapAllocator, BSTEventSink<CompanionMenuEnabled> *>(BSTArray<BSTEventSink<CompanionMenuEnabled> *, BSTArrayHeapAllocator> const &, BSTEventSink<CompanionMenuEnabled> *const &);
template void BSTGlobalEvent::Notify<CompanionMenuEnabled>(CompanionMenuEnabled const &);
template BSTArray<BSTEventSink<CompanionMenuEnabled> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<CompanionMenuEnabled> *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<CompanionMenuEnabled> *>::BSTArrayConstIterator(BSTEventSink<CompanionMenuEnabled> *const *);
template BSTArrayIterator<BSTEventSink<CompanionMenuEnabled> *>::BSTArrayIterator(BSTEventSink<CompanionMenuEnabled> **);
template BSTEventSource<CompanionMenuEnabled>::BSTEventSource<CompanionMenuEnabled>();
template BSTOptional<bool>::BSTOptional(bool const &);
template BSTOptional<bool>::BSTOptional<bool>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<CompanionMenuEnabled>, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSTGlobalEvent::EventSource<CompanionMenuEnabled>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CompanionMenuEnabled>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CompanionMenuEnabled>>>>::BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CompanionMenuEnabled>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CompanionMenuEnabled>>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CompanionMenuEnabled>>::BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CompanionMenuEnabled>>();
template BSTValueEvent<bool>::BSTValueEvent(bool const &);
template BSTValueEvent<bool>::BSTValueEvent<bool>();
template BSTGlobalEvent::EventSource<CompanionMenuEnabled>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTArray<BSTEventSink<CompanionMenuEnabled> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<CompanionMenuEnabled> *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<CompanionMenuEnabled> *>::~BSTArrayConstIterator<BSTEventSink<CompanionMenuEnabled> *>();
template BSTArrayIterator<BSTEventSink<CompanionMenuEnabled> *>::~BSTArrayIterator<BSTEventSink<CompanionMenuEnabled> *>();
template BSTEventSource<CompanionMenuEnabled>::~BSTEventSource<CompanionMenuEnabled>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<CompanionMenuEnabled>, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSTGlobalEvent::EventSource<CompanionMenuEnabled>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CompanionMenuEnabled>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CompanionMenuEnabled>>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CompanionMenuEnabled>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CompanionMenuEnabled>>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CompanionMenuEnabled>>::~BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CompanionMenuEnabled>>();
template BSTGlobalEvent::EventSource<CompanionMenuEnabled>::~EventSource<CompanionMenuEnabled>();
template bool BSTArrayConstIterator<BSTEventSink<CompanionMenuEnabled> *>::operator!=(BSTArrayConstIterator<BSTEventSink<CompanionMenuEnabled> *> const &) const;
template BSTEventSink<CompanionMenuEnabled> *const & BSTArray<BSTEventSink<CompanionMenuEnabled> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<CompanionMenuEnabled> *& BSTArrayIterator<BSTEventSink<CompanionMenuEnabled> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<CompanionMenuEnabled> *> & BSTArrayIterator<BSTEventSink<CompanionMenuEnabled> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<CompanionMenuEnabled> *, BSTEventSink<CompanionMenuEnabled> *>::operator()(BSTEventSink<CompanionMenuEnabled> *const &, BSTEventSink<CompanionMenuEnabled> *const &) const;
template unsigned int BSTArray<BSTEventSink<CompanionMenuEnabled> *, BSTArrayHeapAllocator>::Add(BSTEventSink<CompanionMenuEnabled> *const &);
template unsigned int BSTArray<BSTEventSink<CompanionMenuEnabled> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTValueEventSource<CompanionMenuEnabled>::BroadcastEvent();
template void BSTArray<BSTEventSink<CompanionMenuEnabled> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTOptional<bool>::Create(bool const &);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CompanionMenuEnabled>>::Destroy(BSTGlobalEvent::EventSource<CompanionMenuEnabled> *);
template void BSTArray<BSTEventSink<CompanionMenuEnabled> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTOptional<bool>::IsEqualValue(bool const &) const;
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<CompanionMenuEnabled>, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CompanionMenuEnabled>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CompanionMenuEnabled>>>>::KillSDM();
template void BSTArray<BSTEventSink<CompanionMenuEnabled> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<CompanionMenuEnabled>::Notify(CompanionMenuEnabled const &);
template BSEventNotifyControl BSTGlobalEvent::EventSource<CompanionMenuEnabled>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template void const * BSTOptional<bool>::QBuffer() const;
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CompanionMenuEnabled>>::QBuffer();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CompanionMenuEnabled>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CompanionMenuEnabled>>>>::QInitialized();
template BSTGlobalEvent::EventSource<CompanionMenuEnabled> & BSTSingletonSDM<BSTGlobalEvent::EventSource<CompanionMenuEnabled>, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<CompanionMenuEnabled> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CompanionMenuEnabled>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CompanionMenuEnabled>>>>::QInstance();
template BSTGlobalEvent::EventSource<CompanionMenuEnabled> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CompanionMenuEnabled>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CompanionMenuEnabled>>>>::QInstancePtr();
template bool const & BSTOptional<bool>::QValue() const;
template bool const & BSTValueEventSource<CompanionMenuEnabled>::QValue() const;
template void BSTArray<BSTEventSink<CompanionMenuEnabled> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTOptional<bool>::SetValue(bool const &);
template bool BSTOptional<bool>::SetValueIfDifferent(bool const &);
template bool BSTValueEventSource<CompanionMenuEnabled>::SetValueIfDifferent(bool const &);
template BSTArrayIterator<BSTEventSink<CompanionMenuEnabled> *> BSTArray<BSTEventSink<CompanionMenuEnabled> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<CompanionMenuEnabled> *> BSTArray<BSTEventSink<CompanionMenuEnabled> *, BSTArrayHeapAllocator>::end();
