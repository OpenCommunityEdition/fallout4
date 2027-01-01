// The inline functions and templates of headers that the original's compiler wrote out for HUDFatigueWarning.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstvalueevent.h"
#include "game/interface/hud/hudevents.h"

template void BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *const &>(unsigned int, unsigned int, BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *const &);
template void BSTArray<BSTEventSink<DisplayFatigueWarningEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<DisplayFatigueWarningEvent> *const &>(unsigned int, unsigned int, BSTEventSink<DisplayFatigueWarningEvent> *const &);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *, BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *, BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *> const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *const &);
template unsigned int Find<BSTEventSink<DisplayFatigueWarningEvent> *, ArrayEqualFunctor<BSTEventSink<DisplayFatigueWarningEvent> *, BSTEventSink<DisplayFatigueWarningEvent> *>, BSTArrayHeapAllocator, BSTEventSink<DisplayFatigueWarningEvent> *>(BSTArray<BSTEventSink<DisplayFatigueWarningEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<DisplayFatigueWarningEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<DisplayFatigueWarningEvent> *, BSTEventSink<DisplayFatigueWarningEvent> *> const &);
template unsigned int Find<BSTEventSink<DisplayFatigueWarningEvent> *, BSTArrayHeapAllocator, BSTEventSink<DisplayFatigueWarningEvent> *>(BSTArray<BSTEventSink<DisplayFatigueWarningEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<DisplayFatigueWarningEvent> *const &);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>, BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>, BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *, BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *const &, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *, BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *> const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *const &);
template bool IsInArray<BSTEventSink<DisplayFatigueWarningEvent> *, ArrayEqualFunctor<BSTEventSink<DisplayFatigueWarningEvent> *, BSTEventSink<DisplayFatigueWarningEvent> *>, BSTArrayHeapAllocator, BSTEventSink<DisplayFatigueWarningEvent> *>(BSTArray<BSTEventSink<DisplayFatigueWarningEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<DisplayFatigueWarningEvent> *const &, ArrayEqualFunctor<BSTEventSink<DisplayFatigueWarningEvent> *, BSTEventSink<DisplayFatigueWarningEvent> *> const &);
template bool IsInArray<BSTEventSink<DisplayFatigueWarningEvent> *, BSTArrayHeapAllocator, BSTEventSink<DisplayFatigueWarningEvent> *>(BSTArray<BSTEventSink<DisplayFatigueWarningEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<DisplayFatigueWarningEvent> *const &);
template void BSTGlobalEvent::Notify<BSTValueRequestEvent<DisplayFatigueWarningEvent>>(BSTValueRequestEvent<DisplayFatigueWarningEvent> const &);
template void BSTGlobalEvent::RegisterSink<DisplayFatigueWarningEvent>(BSTEventSink<DisplayFatigueWarningEvent> *);
template void BSTGlobalEvent::UnregisterSink<DisplayFatigueWarningEvent>(BSTEventSink<DisplayFatigueWarningEvent> *);
template BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<DisplayFatigueWarningEvent> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<DisplayFatigueWarningEvent> *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *>::BSTArrayConstIterator(BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *const *);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *>::BSTArrayIterator(BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> **);
template BSTEventSink<DisplayFatigueWarningEvent>::BSTEventSink<DisplayFatigueWarningEvent>();
template BSTEventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>::BSTEventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>();
template BSTEventSource<DisplayFatigueWarningEvent>::BSTEventSource<DisplayFatigueWarningEvent>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>>>>::BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>>>>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>>>>::BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>>::BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>>::BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>>();
template BSTValueEventSink<DisplayFatigueWarningEvent>::BSTValueEventSink<DisplayFatigueWarningEvent>();
template BSTValueRequestEvent<DisplayFatigueWarningEvent>::BSTValueRequestEvent(BSTValueEventSink<DisplayFatigueWarningEvent> &);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTValueEventSink<DisplayFatigueWarningEvent>::BSTEventValueData::BSTEventValueData(BSTValueEventSink<DisplayFatigueWarningEvent>::BSTEventValueData const &);
template BSTValueEventSink<DisplayFatigueWarningEvent>::BSTEventValueData::BSTEventValueData();
template BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<DisplayFatigueWarningEvent> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<DisplayFatigueWarningEvent> *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *>::~BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *>();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *>::~BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *>();
template BSTEventSink<DisplayFatigueWarningEvent>::~BSTEventSink<DisplayFatigueWarningEvent>();
template BSTEventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>::~BSTEventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>();
template BSTEventSource<DisplayFatigueWarningEvent>::~BSTEventSource<DisplayFatigueWarningEvent>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>>>>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>>::~BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>>::~BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>>();
template BSTValueEventSink<DisplayFatigueWarningEvent>::~BSTValueEventSink<DisplayFatigueWarningEvent>();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>::~EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>();
template BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>::~EventSource<DisplayFatigueWarningEvent>();
template BSTValueEventSink<DisplayFatigueWarningEvent>::BSTEventValueData::~BSTEventValueData();
template bool BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *> const &) const;
template BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *const & BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<DisplayFatigueWarningEvent> *const & BSTArray<BSTEventSink<DisplayFatigueWarningEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *& BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *> & BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *, BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *>::operator()(BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *const &, BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<DisplayFatigueWarningEvent> *, BSTEventSink<DisplayFatigueWarningEvent> *>::operator()(BSTEventSink<DisplayFatigueWarningEvent> *const &, BSTEventSink<DisplayFatigueWarningEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *const &);
template unsigned int BSTArray<BSTEventSink<DisplayFatigueWarningEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<DisplayFatigueWarningEvent> *const &);
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<DisplayFatigueWarningEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<DisplayFatigueWarningEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>>::Destroy(BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>>::Destroy(BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent> *);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<DisplayFatigueWarningEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>>>>::KillSDM();
template void BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<DisplayFatigueWarningEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>::Notify(BSTValueRequestEvent<DisplayFatigueWarningEvent> const &);
template void BSTValueEventSink<DisplayFatigueWarningEvent>::OnEventReceived(BSTOptional<bool> const &);
template BSEventNotifyControl BSTValueEventSink<DisplayFatigueWarningEvent>::ProcessEvent(DisplayFatigueWarningEvent const &, BSTEventSource<DisplayFatigueWarningEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>>::QBuffer();
template bool BSTValueEventSink<DisplayFatigueWarningEvent>::BSTEventValueData::QEventReceived() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>>>>::QInitialized();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>> & BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>>>>::QInstance();
template BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>>>>::QInstancePtr();
template bool const & BSTValueEventSink<DisplayFatigueWarningEvent>::BSTEventValueData::QValue() const;
template void BSTEventSource<DisplayFatigueWarningEvent>::RegisterSink(BSTEventSink<DisplayFatigueWarningEvent> *);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<DisplayFatigueWarningEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<DisplayFatigueWarningEvent>::UnregisterSink(BSTEventSink<DisplayFatigueWarningEvent> *);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>> *, BSTArrayHeapAllocator>::end();
