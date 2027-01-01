// The inline functions and templates of headers that the original's compiler wrote out for HUDDirectionalHitIndicatorDataModel.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) DirectionalHitIndicatorResultEvent;
struct __declspec(dllexport) HUDDirectionalHitIndicatorData;
class __declspec(dllexport) HUDDirectionalHitIndicatorDataArray;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bscore/bstvalueevent.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/actor.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/hud/hudmodes.h"

template bool CompareArrays<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator> const &, BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator> const &);
template void BSTArray<BSTEventSink<HUDModeEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<HUDModeEvent> *const &>(unsigned int, unsigned int, BSTEventSink<HUDModeEvent> *const &);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *const &>(unsigned int, unsigned int, BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *const &);
template void BSTArray<BSTEventSink<DirectionalHitIndicatorResultEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<DirectionalHitIndicatorResultEvent> *const &>(unsigned int, unsigned int, BSTEventSink<DirectionalHitIndicatorResultEvent> *const &);
template void BSTArray<BSTTuple<unsigned __int64, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator>::ConstructItems<BSTTuple<unsigned __int64, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> const &>(unsigned int, unsigned int, BSTTuple<unsigned __int64, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> const &);
template void BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>::ConstructItems<HUDDirectionalHitIndicatorData const &>(unsigned int, unsigned int, HUDDirectionalHitIndicatorData const &);
template BSTGlobalEvent::EventSource<HUDModeEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDModeEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template unsigned int Find<BSTEventSink<HUDModeEvent> *, ArrayEqualFunctor<BSTEventSink<HUDModeEvent> *, BSTEventSink<HUDModeEvent> *>, BSTArrayHeapAllocator, BSTEventSink<HUDModeEvent> *>(BSTArray<BSTEventSink<HUDModeEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDModeEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<HUDModeEvent> *, BSTEventSink<HUDModeEvent> *> const &);
template unsigned int Find<BSTEventSink<HUDModeEvent> *, BSTArrayHeapAllocator, BSTEventSink<HUDModeEvent> *>(BSTArray<BSTEventSink<HUDModeEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDModeEvent> *const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *, BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *, BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *> const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *const &);
template unsigned int Find<BSTEventSink<DirectionalHitIndicatorResultEvent> *, ArrayEqualFunctor<BSTEventSink<DirectionalHitIndicatorResultEvent> *, BSTEventSink<DirectionalHitIndicatorResultEvent> *>, BSTArrayHeapAllocator, BSTEventSink<DirectionalHitIndicatorResultEvent> *>(BSTArray<BSTEventSink<DirectionalHitIndicatorResultEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<DirectionalHitIndicatorResultEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<DirectionalHitIndicatorResultEvent> *, BSTEventSink<DirectionalHitIndicatorResultEvent> *> const &);
template unsigned int Find<BSTEventSink<DirectionalHitIndicatorResultEvent> *, BSTArrayHeapAllocator, BSTEventSink<DirectionalHitIndicatorResultEvent> *>(BSTArray<BSTEventSink<DirectionalHitIndicatorResultEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<DirectionalHitIndicatorResultEvent> *const &);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDModeEvent>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDModeEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDModeEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template bool IsInArray<BSTEventSink<HUDModeEvent> *, ArrayEqualFunctor<BSTEventSink<HUDModeEvent> *, BSTEventSink<HUDModeEvent> *>, BSTArrayHeapAllocator, BSTEventSink<HUDModeEvent> *>(BSTArray<BSTEventSink<HUDModeEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDModeEvent> *const &, ArrayEqualFunctor<BSTEventSink<HUDModeEvent> *, BSTEventSink<HUDModeEvent> *> const &);
template bool IsInArray<BSTEventSink<HUDModeEvent> *, BSTArrayHeapAllocator, BSTEventSink<HUDModeEvent> *>(BSTArray<BSTEventSink<HUDModeEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDModeEvent> *const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *, BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *const &, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *, BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *> const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *const &);
template bool IsInArray<BSTEventSink<DirectionalHitIndicatorResultEvent> *, ArrayEqualFunctor<BSTEventSink<DirectionalHitIndicatorResultEvent> *, BSTEventSink<DirectionalHitIndicatorResultEvent> *>, BSTArrayHeapAllocator, BSTEventSink<DirectionalHitIndicatorResultEvent> *>(BSTArray<BSTEventSink<DirectionalHitIndicatorResultEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<DirectionalHitIndicatorResultEvent> *const &, ArrayEqualFunctor<BSTEventSink<DirectionalHitIndicatorResultEvent> *, BSTEventSink<DirectionalHitIndicatorResultEvent> *> const &);
template bool IsInArray<BSTEventSink<DirectionalHitIndicatorResultEvent> *, BSTArrayHeapAllocator, BSTEventSink<DirectionalHitIndicatorResultEvent> *>(BSTArray<BSTEventSink<DirectionalHitIndicatorResultEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<DirectionalHitIndicatorResultEvent> *const &);
template void BSTGlobalEvent::Notify<DirectionalHitIndicatorResultEvent>(DirectionalHitIndicatorResultEvent const &);
template void BSTGlobalEvent::RegisterSink<HUDModeEvent>(BSTEventSink<HUDModeEvent> *);
template void BSTGlobalEvent::RegisterSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>(BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *);
template void BSTGlobalEvent::UnregisterSink<HUDModeEvent>(BSTEventSink<HUDModeEvent> *);
template void BSTGlobalEvent::UnregisterSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>(BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *);
template BSTArray<BSTEventSink<HUDModeEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<DirectionalHitIndicatorResultEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTTuple<unsigned __int64, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>::BSTArray(BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator> const &);
template BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<DirectionalHitIndicatorResultEvent> *>::BSTArrayConstIterator(BSTEventSink<DirectionalHitIndicatorResultEvent> *const *);
template BSTArrayConstIterator<BSTTuple<unsigned __int64, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>>::BSTArrayConstIterator(BSTTuple<unsigned __int64, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> const *);
template BSTArrayConstIterator<HUDDirectionalHitIndicatorData>::BSTArrayConstIterator(HUDDirectionalHitIndicatorData const *);
template BSTArrayIterator<BSTEventSink<DirectionalHitIndicatorResultEvent> *>::BSTArrayIterator(BSTEventSink<DirectionalHitIndicatorResultEvent> **);
template BSTArrayIterator<BSTTuple<unsigned __int64, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>>::BSTArrayIterator(BSTTuple<unsigned __int64, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> *);
template BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>::BSTEventSink();
template BSTEventSource<HUDModeEvent>::BSTEventSource();
template BSTEventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>::BSTEventSource();
template BSTEventSource<DirectionalHitIndicatorResultEvent>::BSTEventSource();
template BSTOptional<HUDDirectionalHitIndicatorDataArray>::BSTOptional(HUDDirectionalHitIndicatorDataArray const &);
template BSTOptional<HUDDirectionalHitIndicatorDataArray>::BSTOptional();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDModeEvent>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDModeEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDModeEvent>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDModeEvent>>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>>::BSTSingletonSDMOpStaticBuffer();
template BSTTuple<unsigned __int64, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::BSTTuple(BSTTuple<unsigned __int64, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> const &);
template BSTTuple<unsigned __int64, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::BSTTuple(unsigned __int64 const &, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &);
template BSTValueEvent<HUDDirectionalHitIndicatorDataArray>::BSTValueEvent(HUDDirectionalHitIndicatorDataArray const &);
template BSTValueEvent<HUDDirectionalHitIndicatorDataArray>::BSTValueEvent();
template BSTValueEventSource<DirectionalHitIndicatorResultEvent>::BSTValueEventSource();
template BSTGlobalEvent::EventSource<HUDModeEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTArray<BSTEventSink<HUDModeEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<DirectionalHitIndicatorResultEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTTuple<unsigned __int64, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<DirectionalHitIndicatorResultEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTTuple<unsigned __int64, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<HUDDirectionalHitIndicatorData>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<DirectionalHitIndicatorResultEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTTuple<unsigned __int64, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>>::~BSTArrayIterator();
template BSTEventSink<HUDModeEvent>::~BSTEventSink();
template BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>::~BSTEventSink();
template BSTEventSource<HUDModeEvent>::~BSTEventSource();
template BSTEventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>::~BSTEventSource();
template BSTEventSource<DirectionalHitIndicatorResultEvent>::~BSTEventSource();
template BSTOptional<HUDDirectionalHitIndicatorDataArray>::~BSTOptional();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDModeEvent>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDModeEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDModeEvent>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDModeEvent>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>>::~BSTSingletonSDMOpStaticBuffer();
template BSTValueEvent<HUDDirectionalHitIndicatorDataArray>::~BSTValueEvent();
template BSTValueEventSource<DirectionalHitIndicatorResultEvent>::~BSTValueEventSource();
template BSTGlobalEvent::EventSource<HUDModeEvent>::~EventSource();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>::~EventSource();
template BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>::~EventSource();
template bool BSTArrayConstIterator<BSTEventSink<DirectionalHitIndicatorResultEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<DirectionalHitIndicatorResultEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTTuple<unsigned __int64, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>>::operator!=(BSTArrayConstIterator<BSTTuple<unsigned __int64, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>> const &) const;
template bool BSTArrayConstIterator<HUDDirectionalHitIndicatorData>::operator!=(BSTArrayConstIterator<HUDDirectionalHitIndicatorData> const &) const;
template BSTEventSink<HUDModeEvent> *const & BSTArray<BSTEventSink<HUDModeEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *const & BSTArray<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<DirectionalHitIndicatorResultEvent> *const & BSTArray<BSTEventSink<DirectionalHitIndicatorResultEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template HUDDirectionalHitIndicatorData & BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>::operator[](unsigned int);
template HUDDirectionalHitIndicatorData const & BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template HUDDirectionalHitIndicatorData const & BSTArrayConstIterator<HUDDirectionalHitIndicatorData>::operator*() const;
template BSTEventSink<DirectionalHitIndicatorResultEvent> *& BSTArrayIterator<BSTEventSink<DirectionalHitIndicatorResultEvent> *>::operator*() const;
template BSTTuple<unsigned __int64, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> & BSTArrayIterator<BSTTuple<unsigned __int64, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>>::operator*() const;
template BSTArrayConstIterator<HUDDirectionalHitIndicatorData> & BSTArrayConstIterator<HUDDirectionalHitIndicatorData>::operator++();
template BSTArrayIterator<BSTEventSink<DirectionalHitIndicatorResultEvent> *> & BSTArrayIterator<BSTEventSink<DirectionalHitIndicatorResultEvent> *>::operator++();
template BSTArrayIterator<BSTTuple<unsigned __int64, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>> & BSTArrayIterator<BSTTuple<unsigned __int64, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<HUDModeEvent> *, BSTEventSink<HUDModeEvent> *>::operator()(BSTEventSink<HUDModeEvent> *const &, BSTEventSink<HUDModeEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *, BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *>::operator()(BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *const &, BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<DirectionalHitIndicatorResultEvent> *, BSTEventSink<DirectionalHitIndicatorResultEvent> *>::operator()(BSTEventSink<DirectionalHitIndicatorResultEvent> *const &, BSTEventSink<DirectionalHitIndicatorResultEvent> *const &) const;
template bool ArrayEqualFunctor<HUDDirectionalHitIndicatorData, HUDDirectionalHitIndicatorData>::operator()(HUDDirectionalHitIndicatorData const &, HUDDirectionalHitIndicatorData const &) const;
template unsigned int BSTArray<BSTEventSink<HUDModeEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<HUDModeEvent> *const &);
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *const &);
template unsigned int BSTArray<BSTEventSink<DirectionalHitIndicatorResultEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<DirectionalHitIndicatorResultEvent> *const &);
template unsigned int BSTArray<BSTTuple<unsigned __int64, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator>::Add(BSTTuple<unsigned __int64, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> const &);
template unsigned int BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>::Add(HUDDirectionalHitIndicatorData const &);
template unsigned int BSTArray<BSTEventSink<HUDModeEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<DirectionalHitIndicatorResultEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<unsigned __int64, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTValueEventSource<DirectionalHitIndicatorResultEvent>::BroadcastEvent();
template void BSTArray<BSTEventSink<HUDModeEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<DirectionalHitIndicatorResultEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<unsigned __int64, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTOptional<HUDDirectionalHitIndicatorDataArray>::ClearValue();
template void BSTValueEventSource<DirectionalHitIndicatorResultEvent>::ClearValue();
template void BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTOptional<HUDDirectionalHitIndicatorDataArray>::Create(HUDDirectionalHitIndicatorDataArray const &);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDModeEvent>>::Destroy(BSTGlobalEvent::EventSource<HUDModeEvent> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>>::Destroy(BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>>::Destroy(BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent> *);
template void BSTArray<BSTEventSink<HUDModeEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<DirectionalHitIndicatorResultEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<unsigned __int64, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTOptional<HUDDirectionalHitIndicatorDataArray>::DestructValue();
template bool BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTOptional<HUDDirectionalHitIndicatorDataArray>::IsEqualValue(HUDDirectionalHitIndicatorDataArray const &) const;
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDModeEvent>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDModeEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDModeEvent>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>>>>::KillSDM();
template void BSTArray<BSTEventSink<HUDModeEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<DirectionalHitIndicatorResultEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<DirectionalHitIndicatorResultEvent>::Notify(DirectionalHitIndicatorResultEvent const &);
template void BSTOptional<HUDDirectionalHitIndicatorDataArray>::OnCreated();
template void BSTOptional<HUDDirectionalHitIndicatorDataArray>::OnDestructed();
template BSEventNotifyControl BSTValueEventSource<DirectionalHitIndicatorResultEvent>::ProcessEvent(BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> const &, BSTEventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<HUDModeEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template unsigned int BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>::QAllocSize() const;
template void * BSTOptional<HUDDirectionalHitIndicatorDataArray>::QBuffer();
template void const * BSTOptional<HUDDirectionalHitIndicatorDataArray>::QBuffer() const;
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDModeEvent>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>>::QBuffer();
template bool BSTOptional<HUDDirectionalHitIndicatorDataArray>::QHasValue() const;
template bool BSTValueEventSource<DirectionalHitIndicatorResultEvent>::QHasValue() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDModeEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDModeEvent>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>>>>::QInitialized();
template BSTGlobalEvent::EventSource<HUDModeEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDModeEvent>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> & BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<HUDModeEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDModeEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDModeEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>>>>::QInstance();
template BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<HUDModeEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDModeEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDModeEvent>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>>>>::QInstancePtr();
template HUDDirectionalHitIndicatorDataArray & BSTOptional<HUDDirectionalHitIndicatorDataArray>::QValue();
template HUDDirectionalHitIndicatorDataArray const & BSTOptional<HUDDirectionalHitIndicatorDataArray>::QValue() const;
template HUDDirectionalHitIndicatorDataArray const & BSTValueEventSource<DirectionalHitIndicatorResultEvent>::QValue() const;
template void BSTEventSource<HUDModeEvent>::RegisterSink(BSTEventSink<HUDModeEvent> *);
template void BSTEventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>::RegisterSink(BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *);
template void BSTArray<BSTEventSink<HUDModeEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<DirectionalHitIndicatorResultEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTOptional<HUDDirectionalHitIndicatorDataArray>::SetValue(HUDDirectionalHitIndicatorDataArray const &);
template bool BSTOptional<HUDDirectionalHitIndicatorDataArray>::SetValueIfDifferent(HUDDirectionalHitIndicatorDataArray const &);
template bool BSTValueEventSource<DirectionalHitIndicatorResultEvent>::SetValueIfDifferent(HUDDirectionalHitIndicatorDataArray const &);
template void BSTEventSource<HUDModeEvent>::UnregisterSink(BSTEventSink<HUDModeEvent> *);
template void BSTEventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>::UnregisterSink(BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>> *);
template BSTArrayIterator<BSTEventSink<DirectionalHitIndicatorResultEvent> *> BSTArray<BSTEventSink<DirectionalHitIndicatorResultEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTTuple<unsigned __int64, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>> BSTArray<BSTTuple<unsigned __int64, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<HUDDirectionalHitIndicatorData> BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSTEventSink<DirectionalHitIndicatorResultEvent> *> BSTArray<BSTEventSink<DirectionalHitIndicatorResultEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTTuple<unsigned __int64, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>> BSTArray<BSTTuple<unsigned __int64, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<HUDDirectionalHitIndicatorData> BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>::end() const;

#ifdef BETAVERSION
template bool CompareArrays<HUDDirectionalHitIndicatorData, ArrayEqualFunctor<HUDDirectionalHitIndicatorData, HUDDirectionalHitIndicatorData>, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator> const &, BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator> const &, ArrayEqualFunctor<HUDDirectionalHitIndicatorData, HUDDirectionalHitIndicatorData> const &);
template bool BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>::CopyTo<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>(BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator> &) const;
#endif
