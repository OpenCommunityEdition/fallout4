// The inline functions and templates of headers that the original's compiler wrote out for HUDQuickContainer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bstvalueevent.h"
#include "bsmenu/components/bsgfxobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "game/interface/components/buttonhintbar.h"
#include "game/interface/menus/gamemenubase.h"

template unsigned int BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>::Add<ButtonHintBar *>(ButtonHintBar *);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *const &>(unsigned int, unsigned int, BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *const &);
template void BSTArray<BSTEventSink<ControlsRemappedEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<ControlsRemappedEvent> *const &>(unsigned int, unsigned int, BSTEventSink<ControlsRemappedEvent> *const &);
template void BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>::ConstructItems<ButtonHintBar *>(unsigned int, unsigned int, ButtonHintBar *);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<ControlsRemappedEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ControlsRemappedEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *> const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *const &);
template unsigned int Find<BSTEventSink<ControlsRemappedEvent> *, ArrayEqualFunctor<BSTEventSink<ControlsRemappedEvent> *, BSTEventSink<ControlsRemappedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<ControlsRemappedEvent> *>(BSTArray<BSTEventSink<ControlsRemappedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ControlsRemappedEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<ControlsRemappedEvent> *, BSTEventSink<ControlsRemappedEvent> *> const &);
template unsigned int Find<BSTEventSink<ControlsRemappedEvent> *, BSTArrayHeapAllocator, BSTEventSink<ControlsRemappedEvent> *>(BSTArray<BSTEventSink<ControlsRemappedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ControlsRemappedEvent> *const &);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>, BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<ControlsRemappedEvent>, BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ControlsRemappedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ControlsRemappedEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *const &, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *> const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *const &);
template bool IsInArray<BSTEventSink<ControlsRemappedEvent> *, ArrayEqualFunctor<BSTEventSink<ControlsRemappedEvent> *, BSTEventSink<ControlsRemappedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<ControlsRemappedEvent> *>(BSTArray<BSTEventSink<ControlsRemappedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ControlsRemappedEvent> *const &, ArrayEqualFunctor<BSTEventSink<ControlsRemappedEvent> *, BSTEventSink<ControlsRemappedEvent> *> const &);
template bool IsInArray<BSTEventSink<ControlsRemappedEvent> *, BSTArrayHeapAllocator, BSTEventSink<ControlsRemappedEvent> *>(BSTArray<BSTEventSink<ControlsRemappedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ControlsRemappedEvent> *const &);
template void BSTGlobalEvent::Notify<BSTValueRequestEvent<ControlsRemappedEvent>>(BSTValueRequestEvent<ControlsRemappedEvent> const &);
template void BSTGlobalEvent::RegisterSink<ControlsRemappedEvent>(BSTEventSink<ControlsRemappedEvent> *);
template void BSTGlobalEvent::UnregisterSink<ControlsRemappedEvent>(BSTEventSink<ControlsRemappedEvent> *);
template BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<ControlsRemappedEvent> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<ControlsRemappedEvent> *, BSTArrayHeapAllocator>();
template BSTArray<BSGFxObject, BSTSmallArrayHeapAllocator<280>>::BSTArray<BSGFxObject, BSTSmallArrayHeapAllocator<280>>();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<280>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<280> *);
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *>::BSTArrayConstIterator(BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *const *);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *>::BSTArrayIterator(BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> **);
template BSTEventSink<ControlsRemappedEvent>::BSTEventSink<ControlsRemappedEvent>();
template BSTEventSource<BSTValueRequestEvent<ControlsRemappedEvent>>::BSTEventSource<BSTValueRequestEvent<ControlsRemappedEvent>>();
template BSTEventSource<ControlsRemappedEvent>::BSTEventSource<ControlsRemappedEvent>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<ControlsRemappedEvent>, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSTGlobalEvent::EventSource<ControlsRemappedEvent>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>>>>::BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>>>>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ControlsRemappedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ControlsRemappedEvent>>>>::BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ControlsRemappedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ControlsRemappedEvent>>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>>::BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ControlsRemappedEvent>>::BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ControlsRemappedEvent>>();
template BSTSmallArray<BSGFxObject, 5>::BSTSmallArray<BSGFxObject, 5>();
template BSTSmallArrayHeapAllocator<280>::BSTSmallArrayHeapAllocator<280>();
template BSTValueEventSink<ControlsRemappedEvent>::BSTValueEventSink<ControlsRemappedEvent>();
template BSTValueRequestEvent<ControlsRemappedEvent>::BSTValueRequestEvent(BSTValueEventSink<ControlsRemappedEvent> &);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<ControlsRemappedEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTValueEventSink<ControlsRemappedEvent>::BSTEventValueData::BSTEventValueData(BSTValueEventSink<ControlsRemappedEvent>::BSTEventValueData const &);
template BSTValueEventSink<ControlsRemappedEvent>::BSTEventValueData::BSTEventValueData();
template BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<ControlsRemappedEvent> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<ControlsRemappedEvent> *, BSTArrayHeapAllocator>();
template BSTArray<BSGFxObject, BSTSmallArrayHeapAllocator<280>>::~BSTArray<BSGFxObject, BSTSmallArrayHeapAllocator<280>>();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<280>>::~BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<280>>();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *>::~BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *>();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *>::~BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *>();
template BSTEventSink<ControlsRemappedEvent>::~BSTEventSink<ControlsRemappedEvent>();
template BSTEventSource<BSTValueRequestEvent<ControlsRemappedEvent>>::~BSTEventSource<BSTValueRequestEvent<ControlsRemappedEvent>>();
template BSTEventSource<ControlsRemappedEvent>::~BSTEventSource<ControlsRemappedEvent>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<ControlsRemappedEvent>, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSTGlobalEvent::EventSource<ControlsRemappedEvent>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>>>>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ControlsRemappedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ControlsRemappedEvent>>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ControlsRemappedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ControlsRemappedEvent>>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>>::~BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ControlsRemappedEvent>>::~BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ControlsRemappedEvent>>();
template BSTValueEventSink<ControlsRemappedEvent>::~BSTValueEventSink<ControlsRemappedEvent>();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>::~EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>();
template BSTGlobalEvent::EventSource<ControlsRemappedEvent>::~EventSource<ControlsRemappedEvent>();
template BSTValueEventSink<ControlsRemappedEvent>::BSTEventValueData::~BSTEventValueData();
template bool BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *> const &) const;
template BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *const & BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<ControlsRemappedEvent> *const & BSTArray<BSTEventSink<ControlsRemappedEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSGFxObject & BSTArray<BSGFxObject, BSTSmallArrayHeapAllocator<280>>::operator[](unsigned int);
template BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *& BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *> & BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *>::operator()(BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *const &, BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<ControlsRemappedEvent> *, BSTEventSink<ControlsRemappedEvent> *>::operator()(BSTEventSink<ControlsRemappedEvent> *const &, BSTEventSink<ControlsRemappedEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *const &);
template unsigned int BSTArray<BSTEventSink<ControlsRemappedEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<ControlsRemappedEvent> *const &);
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<ControlsRemappedEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSGFxObject, BSTSmallArrayHeapAllocator<280>>::AddUninitialized();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<280>>::Allocate(unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<280>::Allocate(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<ControlsRemappedEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSGFxObject, BSTSmallArrayHeapAllocator<280>>::Clear(bool);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<280>>::Deallocate() const;
template void BSTSmallArrayHeapAllocator<280>::Deallocate();
template void BSTSmallArrayHeapAllocator<120>::Deallocate();
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>>::Destroy(BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ControlsRemappedEvent>>::Destroy(BSTGlobalEvent::EventSource<ControlsRemappedEvent> *);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ControlsRemappedEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<ControlsRemappedEvent>, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ControlsRemappedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ControlsRemappedEvent>>>>::KillSDM();
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ControlsRemappedEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<BSTValueRequestEvent<ControlsRemappedEvent>>::Notify(BSTValueRequestEvent<ControlsRemappedEvent> const &);
template void BSTValueEventSink<ControlsRemappedEvent>::OnEventReceived(BSTOptional<bool> const &);
template BSEventNotifyControl BSTValueEventSink<ControlsRemappedEvent>::ProcessEvent(ControlsRemappedEvent const &, BSTEventSource<ControlsRemappedEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<ControlsRemappedEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template unsigned int BSTSmallArrayHeapAllocator<280>::QAllocSize() const;
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ControlsRemappedEvent>>::QBuffer();
template void * BSTSmallArrayHeapAllocator<280>::QBuffer();
template void * BSTSmallArrayHeapAllocator<120>::QBuffer();
template void const * BSTSmallArrayHeapAllocator<120>::QBuffer() const;
template bool BSTValueEventSink<ControlsRemappedEvent>::BSTEventValueData::QEventReceived() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ControlsRemappedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ControlsRemappedEvent>>>>::QInitialized();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>> & BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<ControlsRemappedEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<ControlsRemappedEvent>, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>>>>::QInstance();
template BSTGlobalEvent::EventSource<ControlsRemappedEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ControlsRemappedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ControlsRemappedEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<ControlsRemappedEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ControlsRemappedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ControlsRemappedEvent>>>>::QInstancePtr();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<280>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<280>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template void BSTEventSource<ControlsRemappedEvent>::RegisterSink(BSTEventSink<ControlsRemappedEvent> *);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ControlsRemappedEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<ControlsRemappedEvent>::UnregisterSink(BSTEventSink<ControlsRemappedEvent> *);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>> *, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template unsigned int BSTSmallArrayHeapAllocator<120>::QAllocSize() const;
#endif
