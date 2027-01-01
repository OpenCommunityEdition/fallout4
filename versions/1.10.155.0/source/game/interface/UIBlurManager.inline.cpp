// The inline functions and templates of headers that the original's compiler wrote out for UIBlurManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstsingleton.h"
#include "bsmenu/ui.h"
#include "game/interface/uiblurmanager.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"

template void BSTArray<BSTEventSink<BlurEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BlurEvent> *const &>(unsigned int, unsigned int, BSTEventSink<BlurEvent> *const &);
template BSTGlobalEvent::EventSource<BlurEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BlurEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template unsigned int Find<BSTEventSink<BlurEvent> *, ArrayEqualFunctor<BSTEventSink<BlurEvent> *, BSTEventSink<BlurEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BlurEvent> *>(BSTArray<BSTEventSink<BlurEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BlurEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BlurEvent> *, BSTEventSink<BlurEvent> *> const &);
template unsigned int Find<BSTEventSink<BlurEvent> *, BSTArrayHeapAllocator, BSTEventSink<BlurEvent> *>(BSTArray<BSTEventSink<BlurEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BlurEvent> *const &);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BlurEvent>, BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BlurEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BlurEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template bool IsInArray<BSTEventSink<BlurEvent> *, ArrayEqualFunctor<BSTEventSink<BlurEvent> *, BSTEventSink<BlurEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BlurEvent> *>(BSTArray<BSTEventSink<BlurEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BlurEvent> *const &, ArrayEqualFunctor<BSTEventSink<BlurEvent> *, BSTEventSink<BlurEvent> *> const &);
template bool IsInArray<BSTEventSink<BlurEvent> *, BSTArrayHeapAllocator, BSTEventSink<BlurEvent> *>(BSTArray<BSTEventSink<BlurEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BlurEvent> *const &);
template void BSTGlobalEvent::RegisterSink<BlurEvent>(BSTEventSink<BlurEvent> *);
template void BSTGlobalEvent::UnregisterSink<BlurEvent>(BSTEventSink<BlurEvent> *);
template BSTArray<BSTEventSink<BlurEvent> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BlurEvent> *, BSTArrayHeapAllocator>();
template BSTEventSource<BlurEvent>::BSTEventSource<BlurEvent>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BlurEvent>, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSTGlobalEvent::EventSource<BlurEvent>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<UIBlurManager, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<UIBlurManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BlurEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BlurEvent>>>>::BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BlurEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BlurEvent>>>>();
template BSTSingletonSDMBase<BSTSDMTraits<UIBlurManager, BSTSingletonSDMOpStaticBuffer<UIBlurManager>>>::BSTSingletonSDMBase<BSTSDMTraits<UIBlurManager, BSTSingletonSDMOpStaticBuffer<UIBlurManager>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BlurEvent>>::BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BlurEvent>>();
template BSTSingletonSDMOpStaticBuffer<UIBlurManager>::BSTSingletonSDMOpStaticBuffer<UIBlurManager>();
template BSTGlobalEvent::EventSource<BlurEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTArray<BSTEventSink<BlurEvent> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BlurEvent> *, BSTArrayHeapAllocator>();
template BSTEventSink<BlurEvent>::~BSTEventSink<BlurEvent>();
template BSTEventSink<DefaultObjectsReadyEvent::Event>::~BSTEventSink<DefaultObjectsReadyEvent::Event>();
template BSTEventSource<BlurEvent>::~BSTEventSource<BlurEvent>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BlurEvent>, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSTGlobalEvent::EventSource<BlurEvent>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<UIBlurManager, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<UIBlurManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BlurEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BlurEvent>>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BlurEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BlurEvent>>>>();
template BSTSingletonSDMBase<BSTSDMTraits<UIBlurManager, BSTSingletonSDMOpStaticBuffer<UIBlurManager>>>::~BSTSingletonSDMBase<BSTSDMTraits<UIBlurManager, BSTSingletonSDMOpStaticBuffer<UIBlurManager>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BlurEvent>>::~BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BlurEvent>>();
template BSTSingletonSDMOpStaticBuffer<UIBlurManager>::~BSTSingletonSDMOpStaticBuffer<UIBlurManager>();
template BSTGlobalEvent::EventSource<BlurEvent>::~EventSource<BlurEvent>();
template BSTEventSink<BlurEvent> *const & BSTArray<BSTEventSink<BlurEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<BSTEventSink<BlurEvent> *, BSTEventSink<BlurEvent> *>::operator()(BSTEventSink<BlurEvent> *const &, BSTEventSink<BlurEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<BlurEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BlurEvent> *const &);
template unsigned int BSTArray<BSTEventSink<BlurEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<BlurEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BlurEvent>>::Destroy(BSTGlobalEvent::EventSource<BlurEvent> *);
template void BSTArray<BSTEventSink<BlurEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BlurEvent>, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BlurEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BlurEvent>>>>::KillSDM();
template void BSTArray<BSTEventSink<BlurEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template BSEventNotifyControl BSTGlobalEvent::EventSource<BlurEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BlurEvent>>::QBuffer();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BlurEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BlurEvent>>>>::QInitialized();
template BSTGlobalEvent::EventSource<BlurEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<BlurEvent>, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<BlurEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BlurEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BlurEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<BlurEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BlurEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BlurEvent>>>>::QInstancePtr();
template void BSTEventSource<BlurEvent>::RegisterSink(BSTEventSink<BlurEvent> *);
template void BSTArray<BSTEventSink<BlurEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<BlurEvent>::UnregisterSink(BSTEventSink<BlurEvent> *);
