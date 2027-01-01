// The inline functions and templates of headers that the original's compiler wrote out for HUDMessagesModel.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstsingleton.h"
#include "game/interface/hud/scopedhudinventorychangemessagehelper.h"

template void BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<HUDInventoryChangeMessageEvent> *const &>(unsigned int, unsigned int, BSTEventSink<HUDInventoryChangeMessageEvent> *const &);
template BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template unsigned int Find<BSTEventSink<HUDInventoryChangeMessageEvent> *, ArrayEqualFunctor<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTEventSink<HUDInventoryChangeMessageEvent> *>, BSTArrayHeapAllocator, BSTEventSink<HUDInventoryChangeMessageEvent> *>(BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDInventoryChangeMessageEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTEventSink<HUDInventoryChangeMessageEvent> *> const &);
template unsigned int Find<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTArrayHeapAllocator, BSTEventSink<HUDInventoryChangeMessageEvent> *>(BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDInventoryChangeMessageEvent> *const &);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>, BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template bool IsInArray<BSTEventSink<HUDInventoryChangeMessageEvent> *, ArrayEqualFunctor<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTEventSink<HUDInventoryChangeMessageEvent> *>, BSTArrayHeapAllocator, BSTEventSink<HUDInventoryChangeMessageEvent> *>(BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDInventoryChangeMessageEvent> *const &, ArrayEqualFunctor<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTEventSink<HUDInventoryChangeMessageEvent> *> const &);
template bool IsInArray<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTArrayHeapAllocator, BSTEventSink<HUDInventoryChangeMessageEvent> *>(BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDInventoryChangeMessageEvent> *const &);
template void BSTGlobalEvent::RegisterSink<HUDInventoryChangeMessageEvent>(BSTEventSink<HUDInventoryChangeMessageEvent> *);
template void BSTGlobalEvent::UnregisterSink<HUDInventoryChangeMessageEvent>(BSTEventSink<HUDInventoryChangeMessageEvent> *);
template BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTArrayHeapAllocator>();
template BSTEventSource<HUDInventoryChangeMessageEvent>::BSTEventSource<HUDInventoryChangeMessageEvent>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>>>>::BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>>::BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>>();
template BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTArrayHeapAllocator>();
template BSTEventSink<HUDInventoryChangeMessageEvent>::~BSTEventSink<HUDInventoryChangeMessageEvent>();
template BSTEventSource<HUDInventoryChangeMessageEvent>::~BSTEventSource<HUDInventoryChangeMessageEvent>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>>::~BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>>();
template BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>::~EventSource<HUDInventoryChangeMessageEvent>();
template BSTEventSink<HUDInventoryChangeMessageEvent> *const & BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTEventSink<HUDInventoryChangeMessageEvent> *>::operator()(BSTEventSink<HUDInventoryChangeMessageEvent> *const &, BSTEventSink<HUDInventoryChangeMessageEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<HUDInventoryChangeMessageEvent> *const &);
template unsigned int BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>>::Destroy(BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent> *);
template void BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>>>>::KillSDM();
template void BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template BSEventNotifyControl BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>>::QBuffer();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>>>>::QInitialized();
template BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>>>>::QInstancePtr();
template void BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
