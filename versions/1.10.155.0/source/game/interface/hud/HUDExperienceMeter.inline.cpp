// The inline functions and templates of headers that the original's compiler wrote out for HUDExperienceMeter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) HUDComponentBase;

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstvalueevent.h"
#include "game/interface/hud/hudcomponentbase.h"
#include "game/interface/hud/hudnotificationevents.h"

template void BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *const &>(unsigned int, unsigned int, BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *const &);
template void BSTArray<BSTEventSink<ExperienceMeterDisplayEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<ExperienceMeterDisplayEvent> *const &>(unsigned int, unsigned int, BSTEventSink<ExperienceMeterDisplayEvent> *const &);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *, BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *, BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *> const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *const &);
template unsigned int Find<BSTEventSink<ExperienceMeterDisplayEvent> *, ArrayEqualFunctor<BSTEventSink<ExperienceMeterDisplayEvent> *, BSTEventSink<ExperienceMeterDisplayEvent> *>, BSTArrayHeapAllocator, BSTEventSink<ExperienceMeterDisplayEvent> *>(BSTArray<BSTEventSink<ExperienceMeterDisplayEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ExperienceMeterDisplayEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<ExperienceMeterDisplayEvent> *, BSTEventSink<ExperienceMeterDisplayEvent> *> const &);
template unsigned int Find<BSTEventSink<ExperienceMeterDisplayEvent> *, BSTArrayHeapAllocator, BSTEventSink<ExperienceMeterDisplayEvent> *>(BSTArray<BSTEventSink<ExperienceMeterDisplayEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ExperienceMeterDisplayEvent> *const &);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>, BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>, BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *, BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *const &, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *, BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *> const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *const &);
template bool IsInArray<BSTEventSink<ExperienceMeterDisplayEvent> *, ArrayEqualFunctor<BSTEventSink<ExperienceMeterDisplayEvent> *, BSTEventSink<ExperienceMeterDisplayEvent> *>, BSTArrayHeapAllocator, BSTEventSink<ExperienceMeterDisplayEvent> *>(BSTArray<BSTEventSink<ExperienceMeterDisplayEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ExperienceMeterDisplayEvent> *const &, ArrayEqualFunctor<BSTEventSink<ExperienceMeterDisplayEvent> *, BSTEventSink<ExperienceMeterDisplayEvent> *> const &);
template bool IsInArray<BSTEventSink<ExperienceMeterDisplayEvent> *, BSTArrayHeapAllocator, BSTEventSink<ExperienceMeterDisplayEvent> *>(BSTArray<BSTEventSink<ExperienceMeterDisplayEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ExperienceMeterDisplayEvent> *const &);
template void BSTGlobalEvent::Notify<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>(BSTValueRequestEvent<ExperienceMeterDisplayEvent> const &);
template void BSTGlobalEvent::RegisterSink<ExperienceMeterDisplayEvent>(BSTEventSink<ExperienceMeterDisplayEvent> *);
template void BSTGlobalEvent::UnregisterSink<ExperienceMeterDisplayEvent>(BSTEventSink<ExperienceMeterDisplayEvent> *);
template BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<ExperienceMeterDisplayEvent> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<ExperienceMeterDisplayEvent> *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *>::BSTArrayConstIterator(BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *const *);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *>::BSTArrayIterator(BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> **);
template BSTEventSink<ExperienceMeterDisplayEvent>::BSTEventSink<ExperienceMeterDisplayEvent>();
template BSTEventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>::BSTEventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>();
template BSTEventSource<ExperienceMeterDisplayEvent>::BSTEventSource<ExperienceMeterDisplayEvent>();
template BSTOptional<ExperienceMeterDisplayData>::BSTOptional(BSTOptional<ExperienceMeterDisplayData> const &);
template BSTOptional<ExperienceMeterDisplayData>::BSTOptional<ExperienceMeterDisplayData>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>>>>::BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>>>>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>>>>::BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>>::BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>>::BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>>();
template BSTValueEventSink<ExperienceMeterDisplayEvent>::BSTValueEventSink<ExperienceMeterDisplayEvent>();
template BSTValueRequestEvent<ExperienceMeterDisplayEvent>::BSTValueRequestEvent(BSTValueEventSink<ExperienceMeterDisplayEvent> &);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTValueEventSink<ExperienceMeterDisplayEvent>::BSTEventValueData::BSTEventValueData(BSTValueEventSink<ExperienceMeterDisplayEvent>::BSTEventValueData const &);
template BSTValueEventSink<ExperienceMeterDisplayEvent>::BSTEventValueData::BSTEventValueData();
template BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<ExperienceMeterDisplayEvent> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<ExperienceMeterDisplayEvent> *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *>::~BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *>();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *>::~BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *>();
template BSTEventSink<ExperienceMeterDisplayEvent>::~BSTEventSink<ExperienceMeterDisplayEvent>();
template BSTEventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>::~BSTEventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>();
template BSTEventSource<ExperienceMeterDisplayEvent>::~BSTEventSource<ExperienceMeterDisplayEvent>();
template BSTOptional<ExperienceMeterDisplayData>::~BSTOptional<ExperienceMeterDisplayData>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>>>>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>>::~BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>>::~BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>>();
template BSTValueEventSink<ExperienceMeterDisplayEvent>::~BSTValueEventSink<ExperienceMeterDisplayEvent>();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>::~EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>();
template BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>::~EventSource<ExperienceMeterDisplayEvent>();
template BSTValueEventSink<ExperienceMeterDisplayEvent>::BSTEventValueData::~BSTEventValueData();
template BSTOptional<ExperienceMeterDisplayData> & BSTOptional<ExperienceMeterDisplayData>::operator=(BSTOptional<ExperienceMeterDisplayData> const &);
template bool BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *> const &) const;
template BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *const & BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<ExperienceMeterDisplayEvent> *const & BSTArray<BSTEventSink<ExperienceMeterDisplayEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *& BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *> & BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *, BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *>::operator()(BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *const &, BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<ExperienceMeterDisplayEvent> *, BSTEventSink<ExperienceMeterDisplayEvent> *>::operator()(BSTEventSink<ExperienceMeterDisplayEvent> *const &, BSTEventSink<ExperienceMeterDisplayEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *const &);
template unsigned int BSTArray<BSTEventSink<ExperienceMeterDisplayEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<ExperienceMeterDisplayEvent> *const &);
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<ExperienceMeterDisplayEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<ExperienceMeterDisplayEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTOptional<ExperienceMeterDisplayData>::ClearValue();
template void BSTOptional<ExperienceMeterDisplayData>::Create(ExperienceMeterDisplayData const &);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>>::Destroy(BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>>::Destroy(BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent> *);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ExperienceMeterDisplayEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTOptional<ExperienceMeterDisplayData>::DestructValue();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>>>>::KillSDM();
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ExperienceMeterDisplayEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>::Notify(BSTValueRequestEvent<ExperienceMeterDisplayEvent> const &);
template void BSTOptional<ExperienceMeterDisplayData>::OnCreated();
template void BSTOptional<ExperienceMeterDisplayData>::OnDestructed();
template void BSTValueEventSink<ExperienceMeterDisplayEvent>::OnEventReceived(BSTOptional<ExperienceMeterDisplayData> const &);
template BSEventNotifyControl BSTValueEventSink<ExperienceMeterDisplayEvent>::ProcessEvent(ExperienceMeterDisplayEvent const &, BSTEventSource<ExperienceMeterDisplayEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template void * BSTOptional<ExperienceMeterDisplayData>::QBuffer();
template void const * BSTOptional<ExperienceMeterDisplayData>::QBuffer() const;
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>>::QBuffer();
template bool BSTValueEventSink<ExperienceMeterDisplayEvent>::BSTEventValueData::QEventReceived() const;
template BSTOptional<ExperienceMeterDisplayData> const & BSTValueEvent<ExperienceMeterDisplayData>::QEventValue() const;
template bool BSTOptional<ExperienceMeterDisplayData>::QHasValue() const;
template bool BSTValueEventSink<ExperienceMeterDisplayEvent>::BSTEventValueData::QHasValue() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>>>>::QInitialized();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> & BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>>>>::QInstance();
template BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>>>>::QInstancePtr();
template ExperienceMeterDisplayData & BSTOptional<ExperienceMeterDisplayData>::QValue();
template ExperienceMeterDisplayData const & BSTOptional<ExperienceMeterDisplayData>::QValue() const;
template ExperienceMeterDisplayData const & BSTValueEventSink<ExperienceMeterDisplayEvent>::BSTEventValueData::QValue() const;
template void BSTEventSource<ExperienceMeterDisplayEvent>::RegisterSink(BSTEventSink<ExperienceMeterDisplayEvent> *);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ExperienceMeterDisplayEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTOptional<ExperienceMeterDisplayData>::SetValue(ExperienceMeterDisplayData const &);
template void BSTEventSource<ExperienceMeterDisplayEvent>::UnregisterSink(BSTEventSink<ExperienceMeterDisplayEvent> *);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>> *, BSTArrayHeapAllocator>::end();
