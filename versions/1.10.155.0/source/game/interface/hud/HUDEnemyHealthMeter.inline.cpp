// The inline functions and templates of headers that the original's compiler wrote out for HUDEnemyHealthMeter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstvalueevent.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/interface/hud/hudevents.h"

template void BSTArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *const &>(unsigned int, unsigned int, BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *const &);
template void BSTArray<BSTEventSink<HUDEnemyHealthDisplayEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<HUDEnemyHealthDisplayEvent> *const &>(unsigned int, unsigned int, BSTEventSink<HUDEnemyHealthDisplayEvent> *const &);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *, BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *, BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *> const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *const &);
template unsigned int Find<BSTEventSink<HUDEnemyHealthDisplayEvent> *, ArrayEqualFunctor<BSTEventSink<HUDEnemyHealthDisplayEvent> *, BSTEventSink<HUDEnemyHealthDisplayEvent> *>, BSTArrayHeapAllocator, BSTEventSink<HUDEnemyHealthDisplayEvent> *>(BSTArray<BSTEventSink<HUDEnemyHealthDisplayEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDEnemyHealthDisplayEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<HUDEnemyHealthDisplayEvent> *, BSTEventSink<HUDEnemyHealthDisplayEvent> *> const &);
template unsigned int Find<BSTEventSink<HUDEnemyHealthDisplayEvent> *, BSTArrayHeapAllocator, BSTEventSink<HUDEnemyHealthDisplayEvent> *>(BSTArray<BSTEventSink<HUDEnemyHealthDisplayEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDEnemyHealthDisplayEvent> *const &);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *, BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *const &, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *, BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *> const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *const &);
template bool IsInArray<BSTEventSink<HUDEnemyHealthDisplayEvent> *, ArrayEqualFunctor<BSTEventSink<HUDEnemyHealthDisplayEvent> *, BSTEventSink<HUDEnemyHealthDisplayEvent> *>, BSTArrayHeapAllocator, BSTEventSink<HUDEnemyHealthDisplayEvent> *>(BSTArray<BSTEventSink<HUDEnemyHealthDisplayEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDEnemyHealthDisplayEvent> *const &, ArrayEqualFunctor<BSTEventSink<HUDEnemyHealthDisplayEvent> *, BSTEventSink<HUDEnemyHealthDisplayEvent> *> const &);
template bool IsInArray<BSTEventSink<HUDEnemyHealthDisplayEvent> *, BSTArrayHeapAllocator, BSTEventSink<HUDEnemyHealthDisplayEvent> *>(BSTArray<BSTEventSink<HUDEnemyHealthDisplayEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDEnemyHealthDisplayEvent> *const &);
template void BSTGlobalEvent::Notify<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>(BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> const &);
template void BSTGlobalEvent::RegisterSink<HUDEnemyHealthDisplayEvent>(BSTEventSink<HUDEnemyHealthDisplayEvent> *);
template void BSTGlobalEvent::UnregisterSink<HUDEnemyHealthDisplayEvent>(BSTEventSink<HUDEnemyHealthDisplayEvent> *);
template BSTArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<HUDEnemyHealthDisplayEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *>::BSTArrayConstIterator(BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *const *);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *>::BSTArrayIterator(BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> **);
template BSTEventSink<HUDEnemyHealthDisplayEvent>::BSTEventSink();
template BSTEventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>::BSTEventSource();
template BSTEventSource<HUDEnemyHealthDisplayEvent>::BSTEventSource();
template BSTOptional<HUDEnemyHealthDisplayData>::BSTOptional(BSTOptional<HUDEnemyHealthDisplayData> const &);
template BSTOptional<HUDEnemyHealthDisplayData>::BSTOptional();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>>::BSTSingletonSDMOpStaticBuffer();
template BSTValueEventSink<HUDEnemyHealthDisplayEvent>::BSTValueEventSink();
template BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>::BSTValueRequestEvent(BSTValueEventSink<HUDEnemyHealthDisplayEvent> &);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTValueEventSink<HUDEnemyHealthDisplayEvent>::BSTEventValueData::BSTEventValueData(BSTValueEventSink<HUDEnemyHealthDisplayEvent>::BSTEventValueData const &);
template BSTValueEventSink<HUDEnemyHealthDisplayEvent>::BSTEventValueData::BSTEventValueData();
template BSTArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<HUDEnemyHealthDisplayEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *>::~BSTArrayIterator();
template BSTEventSink<HUDEnemyHealthDisplayEvent>::~BSTEventSink();
template BSTEventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>::~BSTEventSource();
template BSTEventSource<HUDEnemyHealthDisplayEvent>::~BSTEventSource();
template BSTOptional<HUDEnemyHealthDisplayData>::~BSTOptional();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>>::~BSTSingletonSDMOpStaticBuffer();
template BSTValueEventSink<HUDEnemyHealthDisplayEvent>::~BSTValueEventSink();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>::~EventSource();
template BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>::~EventSource();
template BSTValueEventSink<HUDEnemyHealthDisplayEvent>::BSTEventValueData::~BSTEventValueData();
template BSTOptional<HUDEnemyHealthDisplayData> & BSTOptional<HUDEnemyHealthDisplayData>::operator=(BSTOptional<HUDEnemyHealthDisplayData> const &);
template bool BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *> const &) const;
template BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *const & BSTArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<HUDEnemyHealthDisplayEvent> *const & BSTArray<BSTEventSink<HUDEnemyHealthDisplayEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *& BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *> & BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *, BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *>::operator()(BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *const &, BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<HUDEnemyHealthDisplayEvent> *, BSTEventSink<HUDEnemyHealthDisplayEvent> *>::operator()(BSTEventSink<HUDEnemyHealthDisplayEvent> *const &, BSTEventSink<HUDEnemyHealthDisplayEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *const &);
template unsigned int BSTArray<BSTEventSink<HUDEnemyHealthDisplayEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<HUDEnemyHealthDisplayEvent> *const &);
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<HUDEnemyHealthDisplayEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<HUDEnemyHealthDisplayEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTOptional<HUDEnemyHealthDisplayData>::ClearValue();
template BSTValueEventSink<HUDEnemyHealthDisplayEvent>::BSTEventValueData BSTValueEventSink<HUDEnemyHealthDisplayEvent>::CopyEventData(CopyEventDataAction);
template void BSTOptional<HUDEnemyHealthDisplayData>::Create(HUDEnemyHealthDisplayData const &);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>>::Destroy(BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>>::Destroy(BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent> *);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<HUDEnemyHealthDisplayEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTOptional<HUDEnemyHealthDisplayData>::DestructValue();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>>>>::KillSDM();
template void BSTArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<HUDEnemyHealthDisplayEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>::Notify(BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> const &);
template void BSTOptional<HUDEnemyHealthDisplayData>::OnCreated();
template void BSTOptional<HUDEnemyHealthDisplayData>::OnDestructed();
template void BSTValueEventSink<HUDEnemyHealthDisplayEvent>::OnEventReceived(BSTOptional<HUDEnemyHealthDisplayData> const &);
template BSEventNotifyControl BSTValueEventSink<HUDEnemyHealthDisplayEvent>::ProcessEvent(HUDEnemyHealthDisplayEvent const &, BSTEventSource<HUDEnemyHealthDisplayEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template void * BSTOptional<HUDEnemyHealthDisplayData>::QBuffer();
template void const * BSTOptional<HUDEnemyHealthDisplayData>::QBuffer() const;
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>>::QBuffer();
template bool BSTValueEventSink<HUDEnemyHealthDisplayEvent>::BSTEventValueData::QEventReceived() const;
template BSTOptional<HUDEnemyHealthDisplayData> const & BSTValueEvent<HUDEnemyHealthDisplayData>::QEventValue() const;
template bool BSTOptional<HUDEnemyHealthDisplayData>::QHasValue() const;
template bool BSTValueEventSink<HUDEnemyHealthDisplayEvent>::BSTEventValueData::QHasValue() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>>>>::QInitialized();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> & BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>>>>::QInstance();
template BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>>>>::QInstancePtr();
template HUDEnemyHealthDisplayData & BSTOptional<HUDEnemyHealthDisplayData>::QValue();
template HUDEnemyHealthDisplayData const & BSTOptional<HUDEnemyHealthDisplayData>::QValue() const;
template HUDEnemyHealthDisplayData const & BSTValueEventSink<HUDEnemyHealthDisplayEvent>::BSTEventValueData::QValue() const;
template void BSTEventSource<HUDEnemyHealthDisplayEvent>::RegisterSink(BSTEventSink<HUDEnemyHealthDisplayEvent> *);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<HUDEnemyHealthDisplayEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTOptional<HUDEnemyHealthDisplayData>::SetValue(HUDEnemyHealthDisplayData const &);
template void BSTEventSource<HUDEnemyHealthDisplayEvent>::UnregisterSink(BSTEventSink<HUDEnemyHealthDisplayEvent> *);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>> *, BSTArrayHeapAllocator>::end();
