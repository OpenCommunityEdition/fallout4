// The inline functions and templates of headers that the original's compiler wrote out for HUDDirectionalHitIndicatorDataModel.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstsingleton.h"
#include "game/interface/hud/hudmodes.h"

template void BSTArray<BSTEventSink<HUDModeEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<HUDModeEvent> *const &>(unsigned int, unsigned int, BSTEventSink<HUDModeEvent> *const &);
template BSTGlobalEvent::EventSource<HUDModeEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDModeEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template unsigned int Find<BSTEventSink<HUDModeEvent> *, ArrayEqualFunctor<BSTEventSink<HUDModeEvent> *, BSTEventSink<HUDModeEvent> *>, BSTArrayHeapAllocator, BSTEventSink<HUDModeEvent> *>(BSTArray<BSTEventSink<HUDModeEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDModeEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<HUDModeEvent> *, BSTEventSink<HUDModeEvent> *> const &);
template unsigned int Find<BSTEventSink<HUDModeEvent> *, BSTArrayHeapAllocator, BSTEventSink<HUDModeEvent> *>(BSTArray<BSTEventSink<HUDModeEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDModeEvent> *const &);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDModeEvent>, BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDModeEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDModeEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template bool IsInArray<BSTEventSink<HUDModeEvent> *, ArrayEqualFunctor<BSTEventSink<HUDModeEvent> *, BSTEventSink<HUDModeEvent> *>, BSTArrayHeapAllocator, BSTEventSink<HUDModeEvent> *>(BSTArray<BSTEventSink<HUDModeEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDModeEvent> *const &, ArrayEqualFunctor<BSTEventSink<HUDModeEvent> *, BSTEventSink<HUDModeEvent> *> const &);
template bool IsInArray<BSTEventSink<HUDModeEvent> *, BSTArrayHeapAllocator, BSTEventSink<HUDModeEvent> *>(BSTArray<BSTEventSink<HUDModeEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDModeEvent> *const &);
template void BSTGlobalEvent::RegisterSink<HUDModeEvent>(BSTEventSink<HUDModeEvent> *);
template void BSTGlobalEvent::UnregisterSink<HUDModeEvent>(BSTEventSink<HUDModeEvent> *);
template BSTArray<BSTEventSink<HUDModeEvent> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<HUDModeEvent> *, BSTArrayHeapAllocator>();
template BSTEventSource<HUDModeEvent>::BSTEventSource<HUDModeEvent>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDModeEvent>, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDModeEvent>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDModeEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDModeEvent>>>>::BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDModeEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDModeEvent>>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDModeEvent>>::BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDModeEvent>>();
template BSTGlobalEvent::EventSource<HUDModeEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTArray<BSTEventSink<HUDModeEvent> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<HUDModeEvent> *, BSTArrayHeapAllocator>();
template BSTEventSink<HUDModeEvent>::~BSTEventSink<HUDModeEvent>();
template BSTEventSource<HUDModeEvent>::~BSTEventSource<HUDModeEvent>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDModeEvent>, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDModeEvent>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDModeEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDModeEvent>>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDModeEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDModeEvent>>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDModeEvent>>::~BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDModeEvent>>();
template BSTGlobalEvent::EventSource<HUDModeEvent>::~EventSource<HUDModeEvent>();
template BSTEventSink<HUDModeEvent> *const & BSTArray<BSTEventSink<HUDModeEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<BSTEventSink<HUDModeEvent> *, BSTEventSink<HUDModeEvent> *>::operator()(BSTEventSink<HUDModeEvent> *const &, BSTEventSink<HUDModeEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<HUDModeEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<HUDModeEvent> *const &);
template unsigned int BSTArray<BSTEventSink<HUDModeEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<HUDModeEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDModeEvent>>::Destroy(BSTGlobalEvent::EventSource<HUDModeEvent> *);
template void BSTArray<BSTEventSink<HUDModeEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDModeEvent>, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDModeEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDModeEvent>>>>::KillSDM();
template void BSTArray<BSTEventSink<HUDModeEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template BSEventNotifyControl BSTGlobalEvent::EventSource<HUDModeEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDModeEvent>>::QBuffer();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDModeEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDModeEvent>>>>::QInitialized();
template BSTGlobalEvent::EventSource<HUDModeEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDModeEvent>, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<HUDModeEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDModeEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDModeEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<HUDModeEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDModeEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDModeEvent>>>>::QInstancePtr();
template void BSTArray<BSTEventSink<HUDModeEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
