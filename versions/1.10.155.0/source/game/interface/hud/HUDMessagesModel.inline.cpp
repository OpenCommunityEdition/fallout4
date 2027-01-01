// The inline functions and templates of headers that the original's compiler wrote out for HUDMessagesModel.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) HUDMessageDisplayDataEvent;
class __declspec(dllexport) ManualCountdownTimer;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstoptional.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstvalueevent.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/interface/countdowntimer.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/hud/scopedhudinventorychangemessagehelper.h"

template void BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<HUDInventoryChangeMessageEvent> *const &>(unsigned int, unsigned int, BSTEventSink<HUDInventoryChangeMessageEvent> *const &);
template void BSTArray<BSTEventSink<ShowHUDMessageEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<ShowHUDMessageEvent> *const &>(unsigned int, unsigned int, BSTEventSink<ShowHUDMessageEvent> *const &);
template BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<ShowHUDMessageEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template unsigned int Find<BSTEventSink<HUDInventoryChangeMessageEvent> *, ArrayEqualFunctor<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTEventSink<HUDInventoryChangeMessageEvent> *>, BSTArrayHeapAllocator, BSTEventSink<HUDInventoryChangeMessageEvent> *>(BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDInventoryChangeMessageEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTEventSink<HUDInventoryChangeMessageEvent> *> const &);
template unsigned int Find<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTArrayHeapAllocator, BSTEventSink<HUDInventoryChangeMessageEvent> *>(BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDInventoryChangeMessageEvent> *const &);
template unsigned int Find<BSTEventSink<ShowHUDMessageEvent> *, ArrayEqualFunctor<BSTEventSink<ShowHUDMessageEvent> *, BSTEventSink<ShowHUDMessageEvent> *>, BSTArrayHeapAllocator, BSTEventSink<ShowHUDMessageEvent> *>(BSTArray<BSTEventSink<ShowHUDMessageEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ShowHUDMessageEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<ShowHUDMessageEvent> *, BSTEventSink<ShowHUDMessageEvent> *> const &);
template unsigned int Find<BSTEventSink<ShowHUDMessageEvent> *, BSTArrayHeapAllocator, BSTEventSink<ShowHUDMessageEvent> *>(BSTArray<BSTEventSink<ShowHUDMessageEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ShowHUDMessageEvent> *const &);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template bool IsInArray<BSTEventSink<HUDInventoryChangeMessageEvent> *, ArrayEqualFunctor<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTEventSink<HUDInventoryChangeMessageEvent> *>, BSTArrayHeapAllocator, BSTEventSink<HUDInventoryChangeMessageEvent> *>(BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDInventoryChangeMessageEvent> *const &, ArrayEqualFunctor<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTEventSink<HUDInventoryChangeMessageEvent> *> const &);
template bool IsInArray<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTArrayHeapAllocator, BSTEventSink<HUDInventoryChangeMessageEvent> *>(BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDInventoryChangeMessageEvent> *const &);
template bool IsInArray<BSTEventSink<ShowHUDMessageEvent> *, ArrayEqualFunctor<BSTEventSink<ShowHUDMessageEvent> *, BSTEventSink<ShowHUDMessageEvent> *>, BSTArrayHeapAllocator, BSTEventSink<ShowHUDMessageEvent> *>(BSTArray<BSTEventSink<ShowHUDMessageEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ShowHUDMessageEvent> *const &, ArrayEqualFunctor<BSTEventSink<ShowHUDMessageEvent> *, BSTEventSink<ShowHUDMessageEvent> *> const &);
template bool IsInArray<BSTEventSink<ShowHUDMessageEvent> *, BSTArrayHeapAllocator, BSTEventSink<ShowHUDMessageEvent> *>(BSTArray<BSTEventSink<ShowHUDMessageEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ShowHUDMessageEvent> *const &);
template void BSTGlobalEvent::Notify<BSTValueRequestEvent<CanDisplayNextHUDMessage>>(BSTValueRequestEvent<CanDisplayNextHUDMessage> const &);
template void BSTGlobalEvent::Notify<BSTValueRequestEvent<HasHUDMessagesEvent>>(BSTValueRequestEvent<HasHUDMessagesEvent> const &);
template void BSTGlobalEvent::Notify<HUDMessageDisplayDataEvent>(HUDMessageDisplayDataEvent const &);
template void BSTGlobalEvent::RegisterSink<HUDInventoryChangeMessageEvent>(BSTEventSink<HUDInventoryChangeMessageEvent> *);
template void BSTGlobalEvent::RegisterSink<ShowHUDMessageEvent>(BSTEventSink<ShowHUDMessageEvent> *);
template void BSTGlobalEvent::RegisterSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>(BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent>> *);
template void BSTGlobalEvent::RegisterSink<CanDisplayNextHUDMessage>(BSTEventSink<CanDisplayNextHUDMessage> *);
template void BSTGlobalEvent::RegisterSink<HasHUDMessagesEvent>(BSTEventSink<HasHUDMessagesEvent> *);
template void BSTGlobalEvent::UnregisterSink<HUDInventoryChangeMessageEvent>(BSTEventSink<HUDInventoryChangeMessageEvent> *);
template void BSTGlobalEvent::UnregisterSink<ShowHUDMessageEvent>(BSTEventSink<ShowHUDMessageEvent> *);
template void BSTGlobalEvent::UnregisterSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>(BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent>> *);
template void BSTGlobalEvent::UnregisterSink<CanDisplayNextHUDMessage>(BSTEventSink<CanDisplayNextHUDMessage> *);
template void BSTGlobalEvent::UnregisterSink<HasHUDMessagesEvent>(BSTEventSink<HasHUDMessagesEvent> *);
template ThrottleMessageData && std::move<ThrottleMessageData &>(ThrottleMessageData &);
template BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<ShowHUDMessageEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>> *>::BSTArrayConstIterator(BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>> *const *);
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>> *>::BSTArrayConstIterator(BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>> *const *);
template BSTArrayConstIterator<BSTEventSink<HUDMessageDisplayDataEvent> *>::BSTArrayConstIterator(BSTEventSink<HUDMessageDisplayDataEvent> *const *);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>> *>::BSTArrayIterator(BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>> **);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>> *>::BSTArrayIterator(BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>> **);
template BSTArrayIterator<BSTEventSink<HUDMessageDisplayDataEvent> *>::BSTArrayIterator(BSTEventSink<HUDMessageDisplayDataEvent> **);
template BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>::BSTEventSink();
template BSTEventSink<CanDisplayNextHUDMessage>::BSTEventSink();
template BSTEventSink<HasHUDMessagesEvent>::BSTEventSink();
template BSTEventSource<HUDInventoryChangeMessageEvent>::BSTEventSource();
template BSTEventSource<ShowHUDMessageEvent>::BSTEventSource();
template BSTObjectArena<ShowHUDMessageEvent, BSTObjectArenaHeapAlloc, 8>::BSTObjectArena();
template BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8>::BSTObjectArena();
template BSTOptional<ShowHUDMessageEvent>::BSTOptional(ShowHUDMessageEvent const &);
template BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>>::BSTSingletonSDMOpStaticBuffer();
template BSTValueEvent<ShowHUDMessageEvent>::BSTValueEvent(ShowHUDMessageEvent const &);
template BSTValueEvent<ShowHUDMessageEvent>::BSTValueEvent();
template BSTValueEventSink<CanDisplayNextHUDMessage>::BSTValueEventSink();
template BSTValueEventSink<HasHUDMessagesEvent>::BSTValueEventSink();
template BSTValueEventSource<HUDMessageDisplayDataEvent>::BSTValueEventSource();
template BSTValueRequestEvent<CanDisplayNextHUDMessage>::BSTValueRequestEvent(BSTValueEventSink<CanDisplayNextHUDMessage> &);
template BSTValueRequestEvent<HasHUDMessagesEvent>::BSTValueRequestEvent(BSTValueEventSink<HasHUDMessagesEvent> &);
template BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<ShowHUDMessageEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTValueEventSink<CanDisplayNextHUDMessage>::BSTEventValueData::BSTEventValueData();
template BSTValueEventSink<HasHUDMessagesEvent>::BSTEventValueData::BSTEventValueData();
template BSTObjectArena<ShowHUDMessageEvent, BSTObjectArenaHeapAlloc, 8>::Page::Page(BSTObjectArena<ShowHUDMessageEvent, BSTObjectArenaHeapAlloc, 8>::Page **&);
template BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8>::Page::Page(BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8>::Page **&);
template BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<ShowHUDMessageEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<HUDMessageDisplayDataEvent> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<HUDMessageDisplayDataEvent> *>::~BSTArrayIterator();
template BSTEventSink<HUDInventoryChangeMessageEvent>::~BSTEventSink();
template BSTEventSink<ShowHUDMessageEvent>::~BSTEventSink();
template BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>::~BSTEventSink();
template BSTEventSink<CanDisplayNextHUDMessage>::~BSTEventSink();
template BSTEventSink<HasHUDMessagesEvent>::~BSTEventSink();
template BSTEventSource<HUDInventoryChangeMessageEvent>::~BSTEventSource();
template BSTEventSource<ShowHUDMessageEvent>::~BSTEventSource();
template BSTObjectArena<ShowHUDMessageEvent, BSTObjectArenaHeapAlloc, 8>::~BSTObjectArena();
template BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8>::~BSTObjectArena();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>>::~BSTSingletonSDMOpStaticBuffer();
template BSTValueEvent<ShowHUDMessageEvent>::~BSTValueEvent();
template BSTValueEventSink<CanDisplayNextHUDMessage>::~BSTValueEventSink();
template BSTValueEventSink<HasHUDMessagesEvent>::~BSTValueEventSink();
template BSTValueEventSource<HUDMessageDisplayDataEvent>::~BSTValueEventSource();
template BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>::~EventSource();
template BSTGlobalEvent::EventSource<ShowHUDMessageEvent>::~EventSource();
template BSTValueEventSink<CanDisplayNextHUDMessage>::BSTEventValueData::~BSTEventValueData();
template BSTValueEventSink<HasHUDMessagesEvent>::BSTEventValueData::~BSTEventValueData();
template bool BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<HUDMessageDisplayDataEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<HUDMessageDisplayDataEvent> *> const &) const;
template BSTEventSink<HUDInventoryChangeMessageEvent> *const & BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<ShowHUDMessageEvent> *const & BSTArray<BSTEventSink<ShowHUDMessageEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>> *& BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>> *>::operator*() const;
template BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>> *& BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>> *>::operator*() const;
template BSTEventSink<HUDMessageDisplayDataEvent> *& BSTArrayIterator<BSTEventSink<HUDMessageDisplayDataEvent> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>> *> & BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>> *>::operator++();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>> *> & BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>> *>::operator++();
template BSTArrayIterator<BSTEventSink<HUDMessageDisplayDataEvent> *> & BSTArrayIterator<BSTEventSink<HUDMessageDisplayDataEvent> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTEventSink<HUDInventoryChangeMessageEvent> *>::operator()(BSTEventSink<HUDInventoryChangeMessageEvent> *const &, BSTEventSink<HUDInventoryChangeMessageEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<ShowHUDMessageEvent> *, BSTEventSink<ShowHUDMessageEvent> *>::operator()(BSTEventSink<ShowHUDMessageEvent> *const &, BSTEventSink<ShowHUDMessageEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<HUDInventoryChangeMessageEvent> *const &);
template unsigned int BSTArray<BSTEventSink<ShowHUDMessageEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<ShowHUDMessageEvent> *const &);
template unsigned int BSTObjectArena<ShowHUDMessageEvent, BSTObjectArenaHeapAlloc, 8>::Add(ShowHUDMessageEvent const &);
template unsigned int BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8>::Add(ThrottleMessageData &&);
template unsigned int BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<ShowHUDMessageEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTValueEventSource<HUDMessageDisplayDataEvent>::BroadcastEvent();
template void BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<ShowHUDMessageEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTObjectArena<ShowHUDMessageEvent, BSTObjectArenaHeapAlloc, 8>::Clear(bool);
template void BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8>::Clear(bool);
template void BSTObjectArena<ShowHUDMessageEvent, BSTObjectArenaHeapAlloc, 8>::ClearFront(bool);
template void BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8>::ClearFront(bool);
template void BSTValueEventSource<HUDMessageDisplayDataEvent>::ClearValue();
template void BSTValueEventSource<HUDMessageDisplayDataEvent>::ClearValueIfHasValue();
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>>::Destroy(BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>>::Destroy(BSTGlobalEvent::EventSource<ShowHUDMessageEvent> *);
template void BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ShowHUDMessageEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTValueEventSink<CanDisplayNextHUDMessage>::HasValueAndValueIs(bool const &) const;
template bool BSTValueEventSink<HasHUDMessagesEvent>::HasValueAndValueIs(bool const &) const;
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>>>>::KillSDM();
template void BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ShowHUDMessageEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage>>::Notify(BSTValueRequestEvent<CanDisplayNextHUDMessage> const &);
template void BSTEventSource<BSTValueRequestEvent<HasHUDMessagesEvent>>::Notify(BSTValueRequestEvent<HasHUDMessagesEvent> const &);
template void BSTEventSource<HUDMessageDisplayDataEvent>::Notify(HUDMessageDisplayDataEvent const &);
template void BSTValueEventSink<CanDisplayNextHUDMessage>::OnEventReceived(BSTOptional<bool> const &);
template void BSTValueEventSink<HasHUDMessagesEvent>::OnEventReceived(BSTOptional<bool> const &);
template char const * BSTObjectArena<ShowHUDMessageEvent, BSTObjectArenaHeapAlloc, 8>::PageEnd(BSTObjectArena<ShowHUDMessageEvent, BSTObjectArenaHeapAlloc, 8>::Page const *);
template char const * BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8>::PageEnd(BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8>::Page const *);
template ThrottleMessageData const * BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8>::PageEndT(BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8>::Page const *);
template BSEventNotifyControl BSTValueEventSink<CanDisplayNextHUDMessage>::ProcessEvent(CanDisplayNextHUDMessage const &, BSTEventSource<CanDisplayNextHUDMessage> *);
template BSEventNotifyControl BSTValueEventSink<HasHUDMessagesEvent>::ProcessEvent(HasHUDMessagesEvent const &, BSTEventSource<HasHUDMessagesEvent> *);
template BSEventNotifyControl BSTValueEventSource<HUDMessageDisplayDataEvent>::ProcessEvent(BSTValueRequestEvent<HUDMessageDisplayDataEvent> const &, BSTEventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent>> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<ShowHUDMessageEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>>::QBuffer();
template BSSpinLock & BSTValueEventSource<HUDMessageDisplayDataEvent>::QDataLock() const;
template bool BSTObjectArena<ShowHUDMessageEvent, BSTObjectArenaHeapAlloc, 8>::QEmpty() const;
template bool BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8>::QEmpty() const;
template ShowHUDMessageEvent & BSTObjectArena<ShowHUDMessageEvent, BSTObjectArenaHeapAlloc, 8>::QFront();
template ThrottleMessageData & BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8>::QFront();
template bool BSTValueEventSource<HUDMessageDisplayDataEvent>::QHasValue() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>>>>::QInitialized();
template BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<ShowHUDMessageEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<ShowHUDMessageEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<ShowHUDMessageEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>>>>::QInstancePtr();
template unsigned int BSTObjectArena<ShowHUDMessageEvent, BSTObjectArenaHeapAlloc, 8>::QSize() const;
template unsigned int BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8>::QSize() const;
template ShowHUDMessageEvent const & BSTValueEventSource<HUDMessageDisplayDataEvent>::QValue() const;
template void BSTEventSource<HUDInventoryChangeMessageEvent>::RegisterSink(BSTEventSink<HUDInventoryChangeMessageEvent> *);
template void BSTEventSource<ShowHUDMessageEvent>::RegisterSink(BSTEventSink<ShowHUDMessageEvent> *);
template void BSTEventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>::RegisterSink(BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent>> *);
template void BSTEventSource<CanDisplayNextHUDMessage>::RegisterSink(BSTEventSink<CanDisplayNextHUDMessage> *);
template void BSTEventSource<HasHUDMessagesEvent>::RegisterSink(BSTEventSink<HasHUDMessagesEvent> *);
template void BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ShowHUDMessageEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTObjectArena<ShowHUDMessageEvent, BSTObjectArenaHeapAlloc, 8>::RemoveHeadPage(bool);
template void BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8>::RemoveHeadPage(bool);
template void * BSTObjectArena<ShowHUDMessageEvent, BSTObjectArenaHeapAlloc, 8>::Reserve();
template void * BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8>::Reserve();
template void BSTValueEventSource<HUDMessageDisplayDataEvent>::SetValue(ShowHUDMessageEvent const &);
template void BSTEventSource<HUDInventoryChangeMessageEvent>::UnregisterSink(BSTEventSink<HUDInventoryChangeMessageEvent> *);
template void BSTEventSource<ShowHUDMessageEvent>::UnregisterSink(BSTEventSink<ShowHUDMessageEvent> *);
template void BSTEventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>::UnregisterSink(BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent>> *);
template void BSTEventSource<CanDisplayNextHUDMessage>::UnregisterSink(BSTEventSink<CanDisplayNextHUDMessage> *);
template void BSTEventSource<HasHUDMessagesEvent>::UnregisterSink(BSTEventSink<HasHUDMessagesEvent> *);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<HUDMessageDisplayDataEvent> *> BSTArray<BSTEventSink<HUDMessageDisplayDataEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<HUDMessageDisplayDataEvent> *> BSTArray<BSTEventSink<HUDMessageDisplayDataEvent> *, BSTArrayHeapAllocator>::end();
