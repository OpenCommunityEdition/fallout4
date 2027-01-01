// The inline functions and templates of headers that the original's compiler wrote out for HUDRollover.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
namespace nsUIDebug { class __declspec(dllexport) DebugShowRolloverEvent; }
#endif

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
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/gameenums.h"
#include "game/interface/hud/hudevents.h"
#ifdef BETAVERSION
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bspathfinding/movementdefines.h"
#endif

template void BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *const &>(unsigned int, unsigned int, BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *const &);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *const &>(unsigned int, unsigned int, BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *const &);
template void BSTArray<BSTEventSink<HUDRolloverStateEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<HUDRolloverStateEvent> *const &>(unsigned int, unsigned int, BSTEventSink<HUDRolloverStateEvent> *const &);
template void BSTArray<BSTEventSink<MultiActivateUseRolloverEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<MultiActivateUseRolloverEvent> *const &>(unsigned int, unsigned int, BSTEventSink<MultiActivateUseRolloverEvent> *const &);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<HUDRolloverStateEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *, BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *, BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *> const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *, BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *, BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *> const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *const &);
template unsigned int Find<BSTEventSink<HUDRolloverStateEvent> *, ArrayEqualFunctor<BSTEventSink<HUDRolloverStateEvent> *, BSTEventSink<HUDRolloverStateEvent> *>, BSTArrayHeapAllocator, BSTEventSink<HUDRolloverStateEvent> *>(BSTArray<BSTEventSink<HUDRolloverStateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDRolloverStateEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<HUDRolloverStateEvent> *, BSTEventSink<HUDRolloverStateEvent> *> const &);
template unsigned int Find<BSTEventSink<HUDRolloverStateEvent> *, BSTArrayHeapAllocator, BSTEventSink<HUDRolloverStateEvent> *>(BSTArray<BSTEventSink<HUDRolloverStateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDRolloverStateEvent> *const &);
template unsigned int Find<BSTEventSink<MultiActivateUseRolloverEvent> *, ArrayEqualFunctor<BSTEventSink<MultiActivateUseRolloverEvent> *, BSTEventSink<MultiActivateUseRolloverEvent> *>, BSTArrayHeapAllocator, BSTEventSink<MultiActivateUseRolloverEvent> *>(BSTArray<BSTEventSink<MultiActivateUseRolloverEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<MultiActivateUseRolloverEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<MultiActivateUseRolloverEvent> *, BSTEventSink<MultiActivateUseRolloverEvent> *> const &);
template unsigned int Find<BSTEventSink<MultiActivateUseRolloverEvent> *, BSTArrayHeapAllocator, BSTEventSink<MultiActivateUseRolloverEvent> *>(BSTArray<BSTEventSink<MultiActivateUseRolloverEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<MultiActivateUseRolloverEvent> *const &);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *, BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *const &, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *, BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *> const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *, BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *const &, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *, BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *> const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *const &);
template bool IsInArray<BSTEventSink<HUDRolloverStateEvent> *, ArrayEqualFunctor<BSTEventSink<HUDRolloverStateEvent> *, BSTEventSink<HUDRolloverStateEvent> *>, BSTArrayHeapAllocator, BSTEventSink<HUDRolloverStateEvent> *>(BSTArray<BSTEventSink<HUDRolloverStateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDRolloverStateEvent> *const &, ArrayEqualFunctor<BSTEventSink<HUDRolloverStateEvent> *, BSTEventSink<HUDRolloverStateEvent> *> const &);
template bool IsInArray<BSTEventSink<HUDRolloverStateEvent> *, BSTArrayHeapAllocator, BSTEventSink<HUDRolloverStateEvent> *>(BSTArray<BSTEventSink<HUDRolloverStateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDRolloverStateEvent> *const &);
template bool IsInArray<BSTEventSink<MultiActivateUseRolloverEvent> *, ArrayEqualFunctor<BSTEventSink<MultiActivateUseRolloverEvent> *, BSTEventSink<MultiActivateUseRolloverEvent> *>, BSTArrayHeapAllocator, BSTEventSink<MultiActivateUseRolloverEvent> *>(BSTArray<BSTEventSink<MultiActivateUseRolloverEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<MultiActivateUseRolloverEvent> *const &, ArrayEqualFunctor<BSTEventSink<MultiActivateUseRolloverEvent> *, BSTEventSink<MultiActivateUseRolloverEvent> *> const &);
template bool IsInArray<BSTEventSink<MultiActivateUseRolloverEvent> *, BSTArrayHeapAllocator, BSTEventSink<MultiActivateUseRolloverEvent> *>(BSTArray<BSTEventSink<MultiActivateUseRolloverEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<MultiActivateUseRolloverEvent> *const &);
template void BSTGlobalEvent::Notify<BSTValueRequestEvent<HUDRolloverStateEvent>>(BSTValueRequestEvent<HUDRolloverStateEvent> const &);
template void BSTGlobalEvent::Notify<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>(BSTValueRequestEvent<MultiActivateUseRolloverEvent> const &);
template void BSTGlobalEvent::RegisterSink<HUDRolloverStateEvent>(BSTEventSink<HUDRolloverStateEvent> *);
template void BSTGlobalEvent::RegisterSink<MultiActivateUseRolloverEvent>(BSTEventSink<MultiActivateUseRolloverEvent> *);
template void BSTGlobalEvent::UnregisterSink<HUDRolloverStateEvent>(BSTEventSink<HUDRolloverStateEvent> *);
template void BSTGlobalEvent::UnregisterSink<MultiActivateUseRolloverEvent>(BSTEventSink<MultiActivateUseRolloverEvent> *);
template BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<HUDRolloverStateEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<MultiActivateUseRolloverEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *>::BSTArrayConstIterator(BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *const *);
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *>::BSTArrayConstIterator(BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *const *);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *>::BSTArrayIterator(BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> **);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *>::BSTArrayIterator(BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> **);
template BSTEventSink<HUDRolloverStateEvent>::BSTEventSink();
template BSTEventSink<MultiActivateUseRolloverEvent>::BSTEventSink();
template BSTEventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>::BSTEventSource();
template BSTEventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>::BSTEventSource();
template BSTEventSource<HUDRolloverStateEvent>::BSTEventSource();
template BSTEventSource<MultiActivateUseRolloverEvent>::BSTEventSource();
template BSTOptional<ShowRolloverParameters>::BSTOptional(BSTOptional<ShowRolloverParameters> const &);
template BSTOptional<ShowRolloverParameters>::BSTOptional();
template BSTOptional<MultiActivateRolloverMode>::BSTOptional();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>>::BSTSingletonSDMOpStaticBuffer();
template BSTValueEventSink<HUDRolloverStateEvent>::BSTValueEventSink();
template BSTValueEventSink<MultiActivateUseRolloverEvent>::BSTValueEventSink();
template BSTValueRequestEvent<HUDRolloverStateEvent>::BSTValueRequestEvent(BSTValueEventSink<HUDRolloverStateEvent> &);
template BSTValueRequestEvent<MultiActivateUseRolloverEvent>::BSTValueRequestEvent(BSTValueEventSink<MultiActivateUseRolloverEvent> &);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<HUDRolloverStateEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTValueEventSink<HUDRolloverStateEvent>::BSTEventValueData::BSTEventValueData(BSTValueEventSink<HUDRolloverStateEvent>::BSTEventValueData const &);
template BSTValueEventSink<HUDRolloverStateEvent>::BSTEventValueData::BSTEventValueData();
template BSTValueEventSink<MultiActivateUseRolloverEvent>::BSTEventValueData::BSTEventValueData();
template BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<HUDRolloverStateEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<MultiActivateUseRolloverEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *>::~BSTArrayIterator();
template BSTEventSink<HUDRolloverStateEvent>::~BSTEventSink();
template BSTEventSink<MultiActivateUseRolloverEvent>::~BSTEventSink();
template BSTEventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>::~BSTEventSource();
template BSTEventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>::~BSTEventSource();
template BSTEventSource<HUDRolloverStateEvent>::~BSTEventSource();
template BSTEventSource<MultiActivateUseRolloverEvent>::~BSTEventSource();
template BSTOptional<ShowRolloverParameters>::~BSTOptional();
template BSTOptional<MultiActivateRolloverMode>::~BSTOptional();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>>::~BSTSingletonSDMOpStaticBuffer();
template BSTValueEventSink<HUDRolloverStateEvent>::~BSTValueEventSink();
template BSTValueEventSink<MultiActivateUseRolloverEvent>::~BSTValueEventSink();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>::~EventSource();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>::~EventSource();
template BSTGlobalEvent::EventSource<HUDRolloverStateEvent>::~EventSource();
template BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>::~EventSource();
template BSTValueEventSink<HUDRolloverStateEvent>::BSTEventValueData::~BSTEventValueData();
template BSTValueEventSink<MultiActivateUseRolloverEvent>::BSTEventValueData::~BSTEventValueData();
template BSTOptional<ShowRolloverParameters> & BSTOptional<ShowRolloverParameters>::operator=(BSTOptional<ShowRolloverParameters> const &);
template BSTOptional<MultiActivateRolloverMode> & BSTOptional<MultiActivateRolloverMode>::operator=(BSTOptional<MultiActivateRolloverMode> const &);
template bool BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *> const &) const;
template BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *const & BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *const & BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<HUDRolloverStateEvent> *const & BSTArray<BSTEventSink<HUDRolloverStateEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<MultiActivateUseRolloverEvent> *const & BSTArray<BSTEventSink<MultiActivateUseRolloverEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *& BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *>::operator*() const;
template BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *& BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *> & BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *>::operator++();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *> & BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *, BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *>::operator()(BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *const &, BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *, BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *>::operator()(BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *const &, BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<HUDRolloverStateEvent> *, BSTEventSink<HUDRolloverStateEvent> *>::operator()(BSTEventSink<HUDRolloverStateEvent> *const &, BSTEventSink<HUDRolloverStateEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<MultiActivateUseRolloverEvent> *, BSTEventSink<MultiActivateUseRolloverEvent> *>::operator()(BSTEventSink<MultiActivateUseRolloverEvent> *const &, BSTEventSink<MultiActivateUseRolloverEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *const &);
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *const &);
template unsigned int BSTArray<BSTEventSink<HUDRolloverStateEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<HUDRolloverStateEvent> *const &);
template unsigned int BSTArray<BSTEventSink<MultiActivateUseRolloverEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<MultiActivateUseRolloverEvent> *const &);
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<HUDRolloverStateEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<MultiActivateUseRolloverEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<HUDRolloverStateEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<MultiActivateUseRolloverEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTOptional<ShowRolloverParameters>::ClearValue();
template void BSTOptional<MultiActivateRolloverMode>::ClearValue();
template BSTValueEventSink<HUDRolloverStateEvent>::BSTEventValueData BSTValueEventSink<HUDRolloverStateEvent>::CopyEventData(CopyEventDataAction);
template void BSTOptional<ShowRolloverParameters>::Create(ShowRolloverParameters const &);
template void BSTOptional<MultiActivateRolloverMode>::Create(MultiActivateRolloverMode const &);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>>::Destroy(BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>>::Destroy(BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>>::Destroy(BSTGlobalEvent::EventSource<HUDRolloverStateEvent> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>>::Destroy(BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent> *);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<HUDRolloverStateEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<MultiActivateUseRolloverEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTOptional<ShowRolloverParameters>::DestructValue();
template void BSTOptional<MultiActivateRolloverMode>::DestructValue();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>>>>::KillSDM();
template void BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<HUDRolloverStateEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<MultiActivateUseRolloverEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>::Notify(BSTValueRequestEvent<HUDRolloverStateEvent> const &);
template void BSTEventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>::Notify(BSTValueRequestEvent<MultiActivateUseRolloverEvent> const &);
template void BSTOptional<ShowRolloverParameters>::OnCreated();
template void BSTOptional<MultiActivateRolloverMode>::OnCreated();
template void BSTOptional<ShowRolloverParameters>::OnDestructed();
template void BSTOptional<MultiActivateRolloverMode>::OnDestructed();
template void BSTValueEventSink<HUDRolloverStateEvent>::OnEventReceived(BSTOptional<ShowRolloverParameters> const &);
template void BSTValueEventSink<MultiActivateUseRolloverEvent>::OnEventReceived(BSTOptional<MultiActivateRolloverMode> const &);
template BSEventNotifyControl BSTValueEventSink<HUDRolloverStateEvent>::ProcessEvent(HUDRolloverStateEvent const &, BSTEventSource<HUDRolloverStateEvent> *);
template BSEventNotifyControl BSTValueEventSink<MultiActivateUseRolloverEvent>::ProcessEvent(MultiActivateUseRolloverEvent const &, BSTEventSource<MultiActivateUseRolloverEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<HUDRolloverStateEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template void * BSTOptional<ShowRolloverParameters>::QBuffer();
template void const * BSTOptional<ShowRolloverParameters>::QBuffer() const;
template void * BSTOptional<MultiActivateRolloverMode>::QBuffer();
template void const * BSTOptional<MultiActivateRolloverMode>::QBuffer() const;
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>>::QBuffer();
template bool BSTValueEventSink<HUDRolloverStateEvent>::BSTEventValueData::QEventReceived() const;
template BSTOptional<ShowRolloverParameters> const & BSTValueEvent<ShowRolloverParameters>::QEventValue() const;
template BSTOptional<MultiActivateRolloverMode> const & BSTValueEvent<MultiActivateRolloverMode>::QEventValue() const;
template bool BSTOptional<ShowRolloverParameters>::QHasValue() const;
template bool BSTOptional<MultiActivateRolloverMode>::QHasValue() const;
template bool BSTValueEventSink<HUDRolloverStateEvent>::BSTEventValueData::QHasValue() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>>>>::QInitialized();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>> & BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> & BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<HUDRolloverStateEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>>>>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>>>>::QInstance();
template BSTGlobalEvent::EventSource<HUDRolloverStateEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<HUDRolloverStateEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>>>>::QInstancePtr();
template ShowRolloverParameters & BSTOptional<ShowRolloverParameters>::QValue();
template ShowRolloverParameters const & BSTOptional<ShowRolloverParameters>::QValue() const;
template MultiActivateRolloverMode & BSTOptional<MultiActivateRolloverMode>::QValue();
template MultiActivateRolloverMode const & BSTOptional<MultiActivateRolloverMode>::QValue() const;
template ShowRolloverParameters const & BSTValueEventSink<HUDRolloverStateEvent>::BSTEventValueData::QValue() const;
template void BSTEventSource<HUDRolloverStateEvent>::RegisterSink(BSTEventSink<HUDRolloverStateEvent> *);
template void BSTEventSource<MultiActivateUseRolloverEvent>::RegisterSink(BSTEventSink<MultiActivateUseRolloverEvent> *);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<HUDRolloverStateEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<MultiActivateUseRolloverEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTOptional<ShowRolloverParameters>::SetValue(ShowRolloverParameters const &);
template void BSTOptional<MultiActivateRolloverMode>::SetValue(MultiActivateRolloverMode const &);
template void BSTEventSource<HUDRolloverStateEvent>::UnregisterSink(BSTEventSink<HUDRolloverStateEvent> *);
template void BSTEventSource<MultiActivateUseRolloverEvent>::UnregisterSink(BSTEventSink<MultiActivateUseRolloverEvent> *);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> *, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template void BSTGlobalEvent::Notify<nsUIDebug::DebugShowRolloverEvent>(nsUIDebug::DebugShowRolloverEvent const &);
template BSTArrayConstIterator<BSTEventSink<nsUIDebug::DebugShowRolloverEvent> *>::BSTArrayConstIterator(BSTEventSink<nsUIDebug::DebugShowRolloverEvent> *const *);
template BSTArrayIterator<BSTEventSink<nsUIDebug::DebugShowRolloverEvent> *>::BSTArrayIterator(BSTEventSink<nsUIDebug::DebugShowRolloverEvent> **);
template BSTArrayConstIterator<BSTEventSink<nsUIDebug::DebugShowRolloverEvent> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<nsUIDebug::DebugShowRolloverEvent> *>::~BSTArrayIterator();
template bool BSTArrayConstIterator<BSTEventSink<nsUIDebug::DebugShowRolloverEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<nsUIDebug::DebugShowRolloverEvent> *> const &) const;
template BSTEventSink<nsUIDebug::DebugShowRolloverEvent> *& BSTArrayIterator<BSTEventSink<nsUIDebug::DebugShowRolloverEvent> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<nsUIDebug::DebugShowRolloverEvent> *> & BSTArrayIterator<BSTEventSink<nsUIDebug::DebugShowRolloverEvent> *>::operator++();
template void BSTEventSource<nsUIDebug::DebugShowRolloverEvent>::Notify(nsUIDebug::DebugShowRolloverEvent const &);
template BSTArrayIterator<BSTEventSink<nsUIDebug::DebugShowRolloverEvent> *> BSTArray<BSTEventSink<nsUIDebug::DebugShowRolloverEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<nsUIDebug::DebugShowRolloverEvent> *> BSTArray<BSTEventSink<nsUIDebug::DebugShowRolloverEvent> *, BSTArrayHeapAllocator>::end();
#endif
