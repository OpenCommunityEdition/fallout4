// The inline functions and templates of headers that the original's compiler wrote out for FlatScreenModel.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) FlatScreenModel;

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstsingleton.h"
#include "bsmenu/ui.h"
#include "game/interface/flatscreenmodel.h"

template void BSTArray<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *const &>(unsigned int, unsigned int, BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *const &);
template BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template unsigned int Find<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *, ArrayEqualFunctor<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *, BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *>, BSTArrayHeapAllocator, BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *>(BSTArray<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *, BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *> const &);
template unsigned int Find<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *, BSTArrayHeapAllocator, BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *>(BSTArray<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *const &);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>, BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template bool IsInArray<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *, ArrayEqualFunctor<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *, BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *>, BSTArrayHeapAllocator, BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *>(BSTArray<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *const &, ArrayEqualFunctor<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *, BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *> const &);
template bool IsInArray<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *, BSTArrayHeapAllocator, BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *>(BSTArray<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *const &);
template void BSTGlobalEvent::RegisterSink<UIAdvanceMenusFunctionCompleteEvent>(BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *);
template void BSTGlobalEvent::UnregisterSink<UIAdvanceMenusFunctionCompleteEvent>(BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *);
template BSTArray<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *, BSTArrayHeapAllocator>();
template BSTEventSink<UIAdvanceMenusFunctionCompleteEvent>::BSTEventSink<UIAdvanceMenusFunctionCompleteEvent>();
template BSTEventSource<UIAdvanceMenusFunctionCompleteEvent>::BSTEventSource<UIAdvanceMenusFunctionCompleteEvent>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<FlatScreenModel, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<FlatScreenModel, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>>>>::BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>>>>();
template BSTSingletonSDMBase<BSTSDMTraits<FlatScreenModel, BSTSingletonSDMOpStaticBuffer<FlatScreenModel>>>::BSTSingletonSDMBase<BSTSDMTraits<FlatScreenModel, BSTSingletonSDMOpStaticBuffer<FlatScreenModel>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>>::BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>>();
template BSTSingletonSDMOpStaticBuffer<FlatScreenModel>::BSTSingletonSDMOpStaticBuffer<FlatScreenModel>();
template BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTArray<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *, BSTArrayHeapAllocator>();
template BSTEventSink<UIAdvanceMenusFunctionCompleteEvent>::~BSTEventSink<UIAdvanceMenusFunctionCompleteEvent>();
template BSTEventSource<UIAdvanceMenusFunctionCompleteEvent>::~BSTEventSource<UIAdvanceMenusFunctionCompleteEvent>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<FlatScreenModel, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<FlatScreenModel, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>>>>();
template BSTSingletonSDMBase<BSTSDMTraits<FlatScreenModel, BSTSingletonSDMOpStaticBuffer<FlatScreenModel>>>::~BSTSingletonSDMBase<BSTSDMTraits<FlatScreenModel, BSTSingletonSDMOpStaticBuffer<FlatScreenModel>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>>::~BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>>();
template BSTSingletonSDMOpStaticBuffer<FlatScreenModel>::~BSTSingletonSDMOpStaticBuffer<FlatScreenModel>();
template BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>::~EventSource<UIAdvanceMenusFunctionCompleteEvent>();
template BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *const & BSTArray<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *, BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *>::operator()(BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *const &, BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *const &);
template unsigned int BSTArray<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>>::Destroy(BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent> *);
template void BSTArray<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>>>>::KillSDM();
template void BSTArray<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template BSEventNotifyControl BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>>::QBuffer();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>>>>::QInitialized();
template BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>>>>::QInstancePtr();
template FlatScreenModel *& BSTSingletonSDMBase<BSTSDMTraits<FlatScreenModel, BSTSingletonSDMOpStaticBuffer<FlatScreenModel>>>::QInstancePtr();
template void BSTEventSource<UIAdvanceMenusFunctionCompleteEvent>::RegisterSink(BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *);
template void BSTArray<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<UIAdvanceMenusFunctionCompleteEvent>::UnregisterSink(BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> *);

#ifdef BETAVERSION
template bool BSTSingletonSDMBase<BSTSDMTraits<FlatScreenModel, BSTSingletonSDMOpStaticBuffer<FlatScreenModel>>>::QInitialized();
#endif
