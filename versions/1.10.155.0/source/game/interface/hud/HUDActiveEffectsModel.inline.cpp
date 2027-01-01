// The inline functions and templates of headers that the original's compiler wrote out for HUDActiveEffectsModel.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace nsUIDebug { class __declspec(dllexport) UIDebugLogger_NoOp; }

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstsingleton.h"
#include "bsmenu/uidebug.h"
#include "game/interface/hud/hudevents.h"
#ifdef BETAVERSION
#include "bscore/bsstring.h"
#endif

template int BSLimit<int>(int, int, int);
template void BSTArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<EndLoadGameEvent> *const &>(unsigned int, unsigned int, BSTEventSink<EndLoadGameEvent> *const &);
template BSTGlobalEvent::EventSource<EndLoadGameEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<EndLoadGameEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template unsigned int Find<BSTEventSink<EndLoadGameEvent> *, ArrayEqualFunctor<BSTEventSink<EndLoadGameEvent> *, BSTEventSink<EndLoadGameEvent> *>, BSTArrayHeapAllocator, BSTEventSink<EndLoadGameEvent> *>(BSTArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<EndLoadGameEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<EndLoadGameEvent> *, BSTEventSink<EndLoadGameEvent> *> const &);
template unsigned int Find<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator, BSTEventSink<EndLoadGameEvent> *>(BSTArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<EndLoadGameEvent> *const &);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<EndLoadGameEvent>, BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<EndLoadGameEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<EndLoadGameEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template bool IsInArray<BSTEventSink<EndLoadGameEvent> *, ArrayEqualFunctor<BSTEventSink<EndLoadGameEvent> *, BSTEventSink<EndLoadGameEvent> *>, BSTArrayHeapAllocator, BSTEventSink<EndLoadGameEvent> *>(BSTArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<EndLoadGameEvent> *const &, ArrayEqualFunctor<BSTEventSink<EndLoadGameEvent> *, BSTEventSink<EndLoadGameEvent> *> const &);
template bool IsInArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator, BSTEventSink<EndLoadGameEvent> *>(BSTArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<EndLoadGameEvent> *const &);
template void BSTGlobalEvent::RegisterSink<EndLoadGameEvent>(BSTEventSink<EndLoadGameEvent> *);
template void BSTGlobalEvent::UnregisterSink<EndLoadGameEvent>(BSTEventSink<EndLoadGameEvent> *);
template BSTArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator>();
template BSTEventSource<EndLoadGameEvent>::BSTEventSource<EndLoadGameEvent>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<EndLoadGameEvent>, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSTGlobalEvent::EventSource<EndLoadGameEvent>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<EndLoadGameEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<EndLoadGameEvent>>>>::BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<EndLoadGameEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<EndLoadGameEvent>>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<EndLoadGameEvent>>::BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<EndLoadGameEvent>>();
template BSTGlobalEvent::EventSource<EndLoadGameEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator>();
template BSTEventSink<EndLoadGameEvent>::~BSTEventSink<EndLoadGameEvent>();
template BSTEventSource<EndLoadGameEvent>::~BSTEventSource<EndLoadGameEvent>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<EndLoadGameEvent>, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSTGlobalEvent::EventSource<EndLoadGameEvent>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<EndLoadGameEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<EndLoadGameEvent>>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<EndLoadGameEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<EndLoadGameEvent>>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<EndLoadGameEvent>>::~BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<EndLoadGameEvent>>();
template BSTGlobalEvent::EventSource<EndLoadGameEvent>::~EventSource<EndLoadGameEvent>();
template BSTEventSink<EndLoadGameEvent> *const & BSTArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<BSTEventSink<EndLoadGameEvent> *, BSTEventSink<EndLoadGameEvent> *>::operator()(BSTEventSink<EndLoadGameEvent> *const &, BSTEventSink<EndLoadGameEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<EndLoadGameEvent> *const &);
template unsigned int BSTArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<EndLoadGameEvent>>::Destroy(BSTGlobalEvent::EventSource<EndLoadGameEvent> *);
template void BSTArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<EndLoadGameEvent>, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<EndLoadGameEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<EndLoadGameEvent>>>>::KillSDM();
template void BSTArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template BSEventNotifyControl BSTGlobalEvent::EventSource<EndLoadGameEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<EndLoadGameEvent>>::QBuffer();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<EndLoadGameEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<EndLoadGameEvent>>>>::QInitialized();
template BSTGlobalEvent::EventSource<EndLoadGameEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<EndLoadGameEvent>, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<EndLoadGameEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<EndLoadGameEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<EndLoadGameEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<EndLoadGameEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<EndLoadGameEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<EndLoadGameEvent>>>>::QInstancePtr();
template void BSTEventSource<EndLoadGameEvent>::RegisterSink(BSTEventSink<EndLoadGameEvent> *);
template void BSTArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<EndLoadGameEvent>::UnregisterSink(BSTEventSink<EndLoadGameEvent> *);

#ifdef BETAVERSION
template BSStaticStringT<384>::BSStaticStringT(BSStaticStringT<384> const &);
#endif
