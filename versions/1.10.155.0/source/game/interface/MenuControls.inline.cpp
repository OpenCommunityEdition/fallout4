// The inline functions and templates of headers that the original's compiler wrote out for MenuControls.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) BGSAppPausedEvent;
class __declspec(dllexport) CharacterEvent;
class __declspec(dllexport) DeviceConnectEvent;
class __declspec(dllexport) PipboyManager;
class __declspec(dllexport) ControlMap;

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstvalueevent.h"
#include "bsdevices/bsinputevent.h"
#include "bsdevices/controlmap.h"
#include "bsmenu/bsgfxeventbuffer.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/menucontrols.h"
#include "game/interface/pipboymanager.h"
#include "shared/events/bgsapppausedevent.h"

template void BSTArray<BSTEventSink<BGSAppPausedEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BGSAppPausedEvent> *const &>(unsigned int, unsigned int, BSTEventSink<BGSAppPausedEvent> *const &);
template void BSTArray<BSInputEventUser *, BSTArrayHeapAllocator>::ConstructItems<BSInputEventUser *const &>(unsigned int, unsigned int, BSInputEventUser *const &);
template BSTGlobalEvent::EventSource<BGSAppPausedEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BGSAppPausedEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template unsigned int Find<BSTEventSink<BGSAppPausedEvent> *, ArrayEqualFunctor<BSTEventSink<BGSAppPausedEvent> *, BSTEventSink<BGSAppPausedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BGSAppPausedEvent> *>(BSTArray<BSTEventSink<BGSAppPausedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSAppPausedEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BGSAppPausedEvent> *, BSTEventSink<BGSAppPausedEvent> *> const &);
template unsigned int Find<BSTEventSink<BGSAppPausedEvent> *, BSTArrayHeapAllocator, BSTEventSink<BGSAppPausedEvent> *>(BSTArray<BSTEventSink<BGSAppPausedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSAppPausedEvent> *const &);
template unsigned int Find<BSInputEventUser *, ArrayEqualFunctor<BSInputEventUser *, BSInputEventUser *>, BSTArrayHeapAllocator, BSInputEventUser *>(BSTArray<BSInputEventUser *, BSTArrayHeapAllocator> const &, BSInputEventUser *const &, unsigned int, ArrayEqualFunctor<BSInputEventUser *, BSInputEventUser *> const &);
template unsigned int Find<BSInputEventUser *, BSTArrayHeapAllocator, BSInputEventUser *>(BSTArray<BSInputEventUser *, BSTArrayHeapAllocator> const &, BSInputEventUser *const &);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BGSAppPausedEvent>, BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BGSAppPausedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BGSAppPausedEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template bool IsInArray<BSTEventSink<BGSAppPausedEvent> *, ArrayEqualFunctor<BSTEventSink<BGSAppPausedEvent> *, BSTEventSink<BGSAppPausedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BGSAppPausedEvent> *>(BSTArray<BSTEventSink<BGSAppPausedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSAppPausedEvent> *const &, ArrayEqualFunctor<BSTEventSink<BGSAppPausedEvent> *, BSTEventSink<BGSAppPausedEvent> *> const &);
template bool IsInArray<BSTEventSink<BGSAppPausedEvent> *, BSTArrayHeapAllocator, BSTEventSink<BGSAppPausedEvent> *>(BSTArray<BSTEventSink<BGSAppPausedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSAppPausedEvent> *const &);
template void BSTGlobalEvent::Notify<BGSAppPausedEvent>(BGSAppPausedEvent const &);
template void BSTGlobalEvent::Notify<BSTValueRequestEvent<BlockPipboyOpeningEvent>>(BSTValueRequestEvent<BlockPipboyOpeningEvent> const &);
template void BSTGlobalEvent::RegisterSink<BlockPipboyOpeningEvent>(BSTEventSink<BlockPipboyOpeningEvent> *);
template void BSTGlobalEvent::UnregisterSink<BlockPipboyOpeningEvent>(BSTEventSink<BlockPipboyOpeningEvent> *);
template BSTArray<BSTEventSink<BGSAppPausedEvent> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BGSAppPausedEvent> *, BSTArrayHeapAllocator>();
template BSTArray<BSInputEventUser *, BSTArrayHeapAllocator>::BSTArray<BSInputEventUser *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<BGSAppPausedEvent> *>::BSTArrayConstIterator(BSTEventSink<BGSAppPausedEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>> *>::BSTArrayConstIterator(BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>> *const *);
template BSTArrayConstIterator<BSInputEventUser *>::BSTArrayConstIterator(BSInputEventUser *const *);
template BSTArrayIterator<BSTEventSink<BGSAppPausedEvent> *>::BSTArrayIterator(BSTEventSink<BGSAppPausedEvent> **);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>> *>::BSTArrayIterator(BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>> **);
template BSTArrayIterator<BSInputEventUser *>::BSTArrayIterator(BSInputEventUser **);
template BSTEventSink<BlockPipboyOpeningEvent>::BSTEventSink<BlockPipboyOpeningEvent>();
template BSTEventSource<BGSAppPausedEvent>::BSTEventSource<BGSAppPausedEvent>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BGSAppPausedEvent>, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSTGlobalEvent::EventSource<BGSAppPausedEvent>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<MenuControls, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<MenuControls, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BGSAppPausedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BGSAppPausedEvent>>>>::BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BGSAppPausedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BGSAppPausedEvent>>>>();
template BSTSingletonSDMBase<BSTSDMTraits<MenuControls, BSTSingletonSDMOpStaticBuffer<MenuControls>>>::BSTSingletonSDMBase<BSTSDMTraits<MenuControls, BSTSingletonSDMOpStaticBuffer<MenuControls>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BGSAppPausedEvent>>::BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BGSAppPausedEvent>>();
template BSTSingletonSDMOpStaticBuffer<MenuControls>::BSTSingletonSDMOpStaticBuffer<MenuControls>();
template BSTValueEventSink<BlockPipboyOpeningEvent>::BSTValueEventSink<BlockPipboyOpeningEvent>();
template BSTValueRequestEvent<BlockPipboyOpeningEvent>::BSTValueRequestEvent(BSTValueEventSink<BlockPipboyOpeningEvent> &);
template BSTGlobalEvent::EventSource<BGSAppPausedEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTValueEventSink<BlockPipboyOpeningEvent>::BSTEventValueData::BSTEventValueData(BSTValueEventSink<BlockPipboyOpeningEvent>::BSTEventValueData const &);
template BSTValueEventSink<BlockPipboyOpeningEvent>::BSTEventValueData::BSTEventValueData();
template BSTArray<BSTEventSink<BGSAppPausedEvent> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BGSAppPausedEvent> *, BSTArrayHeapAllocator>();
template BSTArray<BSInputEventUser *, BSTArrayHeapAllocator>::~BSTArray<BSInputEventUser *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<BGSAppPausedEvent> *>::~BSTArrayConstIterator<BSTEventSink<BGSAppPausedEvent> *>();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>> *>::~BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>> *>();
template BSTArrayConstIterator<BSInputEventUser *>::~BSTArrayConstIterator<BSInputEventUser *>();
template BSTArrayIterator<BSTEventSink<BGSAppPausedEvent> *>::~BSTArrayIterator<BSTEventSink<BGSAppPausedEvent> *>();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>> *>::~BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>> *>();
template BSTArrayIterator<BSInputEventUser *>::~BSTArrayIterator<BSInputEventUser *>();
template BSTEventSink<BlockPipboyOpeningEvent>::~BSTEventSink<BlockPipboyOpeningEvent>();
template BSTEventSource<BGSAppPausedEvent>::~BSTEventSource<BGSAppPausedEvent>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BGSAppPausedEvent>, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSTGlobalEvent::EventSource<BGSAppPausedEvent>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<MenuControls, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<MenuControls, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BGSAppPausedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BGSAppPausedEvent>>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BGSAppPausedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BGSAppPausedEvent>>>>();
template BSTSingletonSDMBase<BSTSDMTraits<MenuControls, BSTSingletonSDMOpStaticBuffer<MenuControls>>>::~BSTSingletonSDMBase<BSTSDMTraits<MenuControls, BSTSingletonSDMOpStaticBuffer<MenuControls>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BGSAppPausedEvent>>::~BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BGSAppPausedEvent>>();
template BSTSingletonSDMOpStaticBuffer<MenuControls>::~BSTSingletonSDMOpStaticBuffer<MenuControls>();
template BSTValueEventSink<BlockPipboyOpeningEvent>::~BSTValueEventSink<BlockPipboyOpeningEvent>();
template BSTGlobalEvent::EventSource<BGSAppPausedEvent>::~EventSource<BGSAppPausedEvent>();
template BSTValueEventSink<BlockPipboyOpeningEvent>::BSTEventValueData::~BSTEventValueData();
template bool BSTArrayConstIterator<BSTEventSink<BGSAppPausedEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BGSAppPausedEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>> *> const &) const;
template bool BSTArrayConstIterator<BSInputEventUser *>::operator!=(BSTArrayConstIterator<BSInputEventUser *> const &) const;
template BSTEventSink<BGSAppPausedEvent> *const & BSTArray<BSTEventSink<BGSAppPausedEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSInputEventUser *const & BSTArray<BSInputEventUser *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BGSAppPausedEvent> *& BSTArrayIterator<BSTEventSink<BGSAppPausedEvent> *>::operator*() const;
template BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>> *& BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>> *>::operator*() const;
template BSInputEventUser *& BSTArrayIterator<BSInputEventUser *>::operator*() const;
template BSTArrayIterator<BSTEventSink<BGSAppPausedEvent> *> & BSTArrayIterator<BSTEventSink<BGSAppPausedEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>> *> & BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>> *>::operator++();
template BSTArrayIterator<BSInputEventUser *> & BSTArrayIterator<BSInputEventUser *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<BGSAppPausedEvent> *, BSTEventSink<BGSAppPausedEvent> *>::operator()(BSTEventSink<BGSAppPausedEvent> *const &, BSTEventSink<BGSAppPausedEvent> *const &) const;
template bool ArrayEqualFunctor<BSInputEventUser *, BSInputEventUser *>::operator()(BSInputEventUser *const &, BSInputEventUser *const &) const;
template unsigned int BSTArray<BSTEventSink<BGSAppPausedEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BGSAppPausedEvent> *const &);
template unsigned int BSTArray<BSInputEventUser *, BSTArrayHeapAllocator>::Add(BSInputEventUser *const &);
template unsigned int BSTArray<BSTEventSink<BGSAppPausedEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSInputEventUser *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<BGSAppPausedEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSInputEventUser *, BSTArrayHeapAllocator>::Clear(bool);
template BSTValueEventSink<BlockPipboyOpeningEvent>::BSTEventValueData BSTValueEventSink<BlockPipboyOpeningEvent>::CopyEventData() const;
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BGSAppPausedEvent>>::Destroy(BSTGlobalEvent::EventSource<BGSAppPausedEvent> *);
template void BSTArray<BSTEventSink<BGSAppPausedEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSInputEventUser *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BGSAppPausedEvent>, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BGSAppPausedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BGSAppPausedEvent>>>>::KillSDM();
template void BSTArray<BSTEventSink<BGSAppPausedEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSInputEventUser *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<BGSAppPausedEvent>::Notify(BGSAppPausedEvent const &);
template void BSTEventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent>>::Notify(BSTValueRequestEvent<BlockPipboyOpeningEvent> const &);
template void BSTValueEventSink<BlockPipboyOpeningEvent>::OnEventReceived(BSTOptional<bool> const &);
template BSEventNotifyControl BSTValueEventSink<BlockPipboyOpeningEvent>::ProcessEvent(BlockPipboyOpeningEvent const &, BSTEventSource<BlockPipboyOpeningEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<BGSAppPausedEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BGSAppPausedEvent>>::QBuffer();
template bool BSTValueEventSink<BlockPipboyOpeningEvent>::BSTEventValueData::QHasValue() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BGSAppPausedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BGSAppPausedEvent>>>>::QInitialized();
template BSTGlobalEvent::EventSource<BGSAppPausedEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<BGSAppPausedEvent>, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSGFxEventBuffer & BSTSingletonSDM<BSGFxEventBuffer, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<BGSAppPausedEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BGSAppPausedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BGSAppPausedEvent>>>>::QInstance();
template BSGFxEventBuffer & BSTSingletonSDMBase<BSTSDMTraits<BSGFxEventBuffer, BSTSingletonSDMOpStaticBuffer<BSGFxEventBuffer>>>::QInstance();
template BSTGlobalEvent::EventSource<BGSAppPausedEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BGSAppPausedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BGSAppPausedEvent>>>>::QInstancePtr();
template bool const & BSTValueEventSink<BlockPipboyOpeningEvent>::BSTEventValueData::QValue() const;
template void BSTEventSource<BlockPipboyOpeningEvent>::RegisterSink(BSTEventSink<BlockPipboyOpeningEvent> *);
template void BSTArray<BSTEventSink<BGSAppPausedEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSInputEventUser *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<BlockPipboyOpeningEvent>::UnregisterSink(BSTEventSink<BlockPipboyOpeningEvent> *);
template BSTArrayIterator<BSTEventSink<BGSAppPausedEvent> *> BSTArray<BSTEventSink<BGSAppPausedEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSInputEventUser *> BSTArray<BSInputEventUser *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BGSAppPausedEvent> *> BSTArray<BSTEventSink<BGSAppPausedEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSInputEventUser *> BSTArray<BSInputEventUser *, BSTArrayHeapAllocator>::end();
