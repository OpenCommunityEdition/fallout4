// The inline functions and templates of headers that the original's compiler wrote out for HUDSubtitleText.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ShowingLongSubtitleEvent;
class __declspec(dllexport) ShowingWideSubtitleEvent;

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
#include "bsmenu/components/bsgfxobject.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/subtitlemanager.h"
#include "scaleform/gfx/gfx_player.h"

template void BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *const &>(unsigned int, unsigned int, BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *const &);
template void BSTArray<BSTEventSink<HUDSubtitleDisplayEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<HUDSubtitleDisplayEvent> *const &>(unsigned int, unsigned int, BSTEventSink<HUDSubtitleDisplayEvent> *const &);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *, BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *, BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *> const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *const &);
template unsigned int Find<BSTEventSink<HUDSubtitleDisplayEvent> *, ArrayEqualFunctor<BSTEventSink<HUDSubtitleDisplayEvent> *, BSTEventSink<HUDSubtitleDisplayEvent> *>, BSTArrayHeapAllocator, BSTEventSink<HUDSubtitleDisplayEvent> *>(BSTArray<BSTEventSink<HUDSubtitleDisplayEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDSubtitleDisplayEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<HUDSubtitleDisplayEvent> *, BSTEventSink<HUDSubtitleDisplayEvent> *> const &);
template unsigned int Find<BSTEventSink<HUDSubtitleDisplayEvent> *, BSTArrayHeapAllocator, BSTEventSink<HUDSubtitleDisplayEvent> *>(BSTArray<BSTEventSink<HUDSubtitleDisplayEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDSubtitleDisplayEvent> *const &);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template Scaleform::GFx::Value BSGFxObject::InvokeAndReturnT<Scaleform::GFx::Value>(char const *);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *, BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *const &, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *, BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *> const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *const &);
template bool IsInArray<BSTEventSink<HUDSubtitleDisplayEvent> *, ArrayEqualFunctor<BSTEventSink<HUDSubtitleDisplayEvent> *, BSTEventSink<HUDSubtitleDisplayEvent> *>, BSTArrayHeapAllocator, BSTEventSink<HUDSubtitleDisplayEvent> *>(BSTArray<BSTEventSink<HUDSubtitleDisplayEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDSubtitleDisplayEvent> *const &, ArrayEqualFunctor<BSTEventSink<HUDSubtitleDisplayEvent> *, BSTEventSink<HUDSubtitleDisplayEvent> *> const &);
template bool IsInArray<BSTEventSink<HUDSubtitleDisplayEvent> *, BSTArrayHeapAllocator, BSTEventSink<HUDSubtitleDisplayEvent> *>(BSTArray<BSTEventSink<HUDSubtitleDisplayEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDSubtitleDisplayEvent> *const &);
template void BSTGlobalEvent::Notify<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>(BSTValueRequestEvent<HUDSubtitleDisplayEvent> const &);
template void BSTGlobalEvent::Notify<ShowingLongSubtitleEvent>(ShowingLongSubtitleEvent const &);
template void BSTGlobalEvent::Notify<ShowingWideSubtitleEvent>(ShowingWideSubtitleEvent const &);
template void BSTGlobalEvent::RegisterSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>>(BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *);
template void BSTGlobalEvent::RegisterSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>>(BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *);
template void BSTGlobalEvent::RegisterSink<HUDSubtitleDisplayEvent>(BSTEventSink<HUDSubtitleDisplayEvent> *);
template void BSTGlobalEvent::UnregisterSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>>(BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *);
template void BSTGlobalEvent::UnregisterSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>>(BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *);
template void BSTGlobalEvent::UnregisterSink<HUDSubtitleDisplayEvent>(BSTEventSink<HUDSubtitleDisplayEvent> *);
template BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<HUDSubtitleDisplayEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *>::BSTArrayConstIterator(BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *const *);
template BSTArrayConstIterator<BSTEventSink<ShowingLongSubtitleEvent> *>::BSTArrayConstIterator(BSTEventSink<ShowingLongSubtitleEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<ShowingWideSubtitleEvent> *>::BSTArrayConstIterator(BSTEventSink<ShowingWideSubtitleEvent> *const *);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *>::BSTArrayIterator(BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> **);
template BSTArrayIterator<BSTEventSink<ShowingLongSubtitleEvent> *>::BSTArrayIterator(BSTEventSink<ShowingLongSubtitleEvent> **);
template BSTArrayIterator<BSTEventSink<ShowingWideSubtitleEvent> *>::BSTArrayIterator(BSTEventSink<ShowingWideSubtitleEvent> **);
template BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>>::BSTEventSink();
template BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>>::BSTEventSink();
template BSTEventSink<HUDSubtitleDisplayEvent>::BSTEventSink();
template BSTEventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>::BSTEventSource();
template BSTEventSource<HUDSubtitleDisplayEvent>::BSTEventSource();
template BSTOptional<HUDSubtitleDisplayData>::BSTOptional(BSTOptional<HUDSubtitleDisplayData> const &);
template BSTOptional<HUDSubtitleDisplayData>::BSTOptional();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>>::BSTSingletonSDMOpStaticBuffer();
template BSTValueEventSink<HUDSubtitleDisplayEvent>::BSTValueEventSink();
template BSTValueEventSource<ShowingLongSubtitleEvent>::BSTValueEventSource(bool const &);
template BSTValueEventSource<ShowingWideSubtitleEvent>::BSTValueEventSource(bool const &);
template BSTValueRequestEvent<HUDSubtitleDisplayEvent>::BSTValueRequestEvent(BSTValueEventSink<HUDSubtitleDisplayEvent> &);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTValueEventSink<HUDSubtitleDisplayEvent>::BSTEventValueData::BSTEventValueData(BSTValueEventSink<HUDSubtitleDisplayEvent>::BSTEventValueData const &);
template BSTValueEventSink<HUDSubtitleDisplayEvent>::BSTEventValueData::BSTEventValueData();
template BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<HUDSubtitleDisplayEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<ShowingLongSubtitleEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<ShowingWideSubtitleEvent> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<ShowingLongSubtitleEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<ShowingWideSubtitleEvent> *>::~BSTArrayIterator();
template BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>>::~BSTEventSink();
template BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>>::~BSTEventSink();
template BSTEventSink<HUDSubtitleDisplayEvent>::~BSTEventSink();
template BSTEventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>::~BSTEventSource();
template BSTEventSource<HUDSubtitleDisplayEvent>::~BSTEventSource();
template BSTOptional<HUDSubtitleDisplayData>::~BSTOptional();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>>::~BSTSingletonSDMOpStaticBuffer();
template BSTValueEventSink<HUDSubtitleDisplayEvent>::~BSTValueEventSink();
template BSTValueEventSource<ShowingLongSubtitleEvent>::~BSTValueEventSource();
template BSTValueEventSource<ShowingWideSubtitleEvent>::~BSTValueEventSource();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>::~EventSource();
template BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>::~EventSource();
template BSTValueEventSink<HUDSubtitleDisplayEvent>::BSTEventValueData::~BSTEventValueData();
template BSTOptional<HUDSubtitleDisplayData> & BSTOptional<HUDSubtitleDisplayData>::operator=(BSTOptional<HUDSubtitleDisplayData> const &);
template bool BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<ShowingLongSubtitleEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<ShowingLongSubtitleEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<ShowingWideSubtitleEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<ShowingWideSubtitleEvent> *> const &) const;
template BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *const & BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<HUDSubtitleDisplayEvent> *const & BSTArray<BSTEventSink<HUDSubtitleDisplayEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *& BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *>::operator*() const;
template BSTEventSink<ShowingLongSubtitleEvent> *& BSTArrayIterator<BSTEventSink<ShowingLongSubtitleEvent> *>::operator*() const;
template BSTEventSink<ShowingWideSubtitleEvent> *& BSTArrayIterator<BSTEventSink<ShowingWideSubtitleEvent> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *> & BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *>::operator++();
template BSTArrayIterator<BSTEventSink<ShowingLongSubtitleEvent> *> & BSTArrayIterator<BSTEventSink<ShowingLongSubtitleEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<ShowingWideSubtitleEvent> *> & BSTArrayIterator<BSTEventSink<ShowingWideSubtitleEvent> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *, BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *>::operator()(BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *const &, BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<HUDSubtitleDisplayEvent> *, BSTEventSink<HUDSubtitleDisplayEvent> *>::operator()(BSTEventSink<HUDSubtitleDisplayEvent> *const &, BSTEventSink<HUDSubtitleDisplayEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *const &);
template unsigned int BSTArray<BSTEventSink<HUDSubtitleDisplayEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<HUDSubtitleDisplayEvent> *const &);
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<HUDSubtitleDisplayEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTValueEventSource<ShowingLongSubtitleEvent>::BroadcastEvent();
template void BSTValueEventSource<ShowingWideSubtitleEvent>::BroadcastEvent();
template void BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<HUDSubtitleDisplayEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTOptional<HUDSubtitleDisplayData>::ClearValue();
template void BSTValueEventSource<ShowingLongSubtitleEvent>::ClearValue();
template void BSTValueEventSource<ShowingWideSubtitleEvent>::ClearValue();
template BSTValueEventSink<HUDSubtitleDisplayEvent>::BSTEventValueData BSTValueEventSink<HUDSubtitleDisplayEvent>::CopyEventData(CopyEventDataAction);
template void BSTOptional<HUDSubtitleDisplayData>::Create(HUDSubtitleDisplayData const &);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>>::Destroy(BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>>::Destroy(BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent> *);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<HUDSubtitleDisplayEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTOptional<HUDSubtitleDisplayData>::DestructValue();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>>>>::KillSDM();
template void BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<HUDSubtitleDisplayEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>::Notify(BSTValueRequestEvent<HUDSubtitleDisplayEvent> const &);
template void BSTEventSource<ShowingLongSubtitleEvent>::Notify(ShowingLongSubtitleEvent const &);
template void BSTEventSource<ShowingWideSubtitleEvent>::Notify(ShowingWideSubtitleEvent const &);
template void BSTOptional<HUDSubtitleDisplayData>::OnCreated();
template void BSTOptional<HUDSubtitleDisplayData>::OnDestructed();
template void BSTValueEventSink<HUDSubtitleDisplayEvent>::OnEventReceived(BSTOptional<HUDSubtitleDisplayData> const &);
template BSEventNotifyControl BSTValueEventSink<HUDSubtitleDisplayEvent>::ProcessEvent(HUDSubtitleDisplayEvent const &, BSTEventSource<HUDSubtitleDisplayEvent> *);
template BSEventNotifyControl BSTValueEventSource<ShowingLongSubtitleEvent>::ProcessEvent(BSTValueRequestEvent<ShowingLongSubtitleEvent> const &, BSTEventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *);
template BSEventNotifyControl BSTValueEventSource<ShowingWideSubtitleEvent>::ProcessEvent(BSTValueRequestEvent<ShowingWideSubtitleEvent> const &, BSTEventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template void * BSTOptional<HUDSubtitleDisplayData>::QBuffer();
template void const * BSTOptional<HUDSubtitleDisplayData>::QBuffer() const;
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>>::QBuffer();
template bool BSTValueEventSink<HUDSubtitleDisplayEvent>::BSTEventValueData::QEventReceived() const;
template BSTOptional<HUDSubtitleDisplayData> const & BSTValueEvent<HUDSubtitleDisplayData>::QEventValue() const;
template bool BSTOptional<HUDSubtitleDisplayData>::QHasValue() const;
template bool BSTValueEventSink<HUDSubtitleDisplayEvent>::BSTEventValueData::QHasValue() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>>>>::QInitialized();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> & BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>>>>::QInstance();
template BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>>>>::QInstancePtr();
template HUDSubtitleDisplayData & BSTOptional<HUDSubtitleDisplayData>::QValue();
template HUDSubtitleDisplayData const & BSTOptional<HUDSubtitleDisplayData>::QValue() const;
template HUDSubtitleDisplayData const & BSTValueEventSink<HUDSubtitleDisplayEvent>::BSTEventValueData::QValue() const;
template void BSTEventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>::RegisterSink(BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *);
template void BSTEventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>::RegisterSink(BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *);
template void BSTEventSource<HUDSubtitleDisplayEvent>::RegisterSink(BSTEventSink<HUDSubtitleDisplayEvent> *);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<HUDSubtitleDisplayEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTOptional<HUDSubtitleDisplayData>::SetValue(HUDSubtitleDisplayData const &);
template bool BSTValueEventSource<ShowingLongSubtitleEvent>::SetValueIfDifferent(bool const &);
template bool BSTValueEventSource<ShowingWideSubtitleEvent>::SetValueIfDifferent(bool const &);
template void BSTEventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>::UnregisterSink(BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *);
template void BSTEventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>::UnregisterSink(BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>> *);
template void BSTEventSource<HUDSubtitleDisplayEvent>::UnregisterSink(BSTEventSink<HUDSubtitleDisplayEvent> *);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<ShowingLongSubtitleEvent> *> BSTArray<BSTEventSink<ShowingLongSubtitleEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<ShowingWideSubtitleEvent> *> BSTArray<BSTEventSink<ShowingWideSubtitleEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<ShowingLongSubtitleEvent> *> BSTArray<BSTEventSink<ShowingLongSubtitleEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<ShowingWideSubtitleEvent> *> BSTArray<BSTEventSink<ShowingWideSubtitleEvent> *, BSTArrayHeapAllocator>::end();
