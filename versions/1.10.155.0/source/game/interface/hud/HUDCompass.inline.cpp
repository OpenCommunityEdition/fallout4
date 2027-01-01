// The inline functions and templates of headers that the original's compiler wrote out for HUDCompass.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) HUDModeType;
class __declspec(dllexport) HUDMarkerData;
class __declspec(dllexport) HUDCompassMarker;

#include <memory>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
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
#include "bsmenu/components/bsgfxdisplayobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/interface/hud/hudcompass.h"
#include "game/interface/hud/hudcompassmarker.h"
#include "game/interface/hud/huddatamodel.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/hud/hudmarkerdata.h"
#include "game/interface/hud/hudmarkerutils.h"
#include "game/interface/hud/hudmodes.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#endif

template unsigned int BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>::Add<HUDCompassDirectionMarker *>(HUDCompassDirectionMarker *);
template unsigned int BSTArray<std::unique_ptr<HUDCompassDirectionMarker, std::default_delete<HUDCompassDirectionMarker>>, BSTArrayHeapAllocator>::Add<HUDCompassDirectionMarker *>(HUDCompassDirectionMarker *);
template unsigned int BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>::Add<HUDCompassMarker *>(HUDCompassMarker *);
template unsigned int BSTArray<std::unique_ptr<HUDCompassMarker, std::default_delete<HUDCompassMarker>>, BSTArrayHeapAllocator>::Add<HUDCompassMarker *>(HUDCompassMarker *);
template unsigned int BSTArray<HUDMarkerData const *, BSScrapArrayAllocator>::Add<HUDMarkerData *>(HUDMarkerData *);
template HUDCompassMarker & BSGFxDisplayObject::AddChild<BSTArray<std::unique_ptr<HUDCompassMarker, std::default_delete<HUDCompassMarker>>, BSTArrayHeapAllocator>, BSGFxDisplayObject::DisplayObjectInit>(BSTArray<std::unique_ptr<HUDCompassMarker, std::default_delete<HUDCompassMarker>>, BSTArrayHeapAllocator> &, BSGFxDisplayObject::DisplayObjectInit const &);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *const &>(unsigned int, unsigned int, BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *const &);
template void BSTArray<BSTEventSink<ShowingLongSubtitleEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<ShowingLongSubtitleEvent> *const &>(unsigned int, unsigned int, BSTEventSink<ShowingLongSubtitleEvent> *const &);
template void BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>::ConstructItems<HUDCompassDirectionMarker *>(unsigned int, unsigned int, HUDCompassDirectionMarker *);
template void BSTArray<std::unique_ptr<HUDCompassDirectionMarker, std::default_delete<HUDCompassDirectionMarker>>, BSTArrayHeapAllocator>::ConstructItems<HUDCompassDirectionMarker *>(unsigned int, unsigned int, HUDCompassDirectionMarker *);
template void BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>::ConstructItems<HUDCompassMarker *>(unsigned int, unsigned int, HUDCompassMarker *);
template void BSTArray<std::unique_ptr<HUDCompassMarker, std::default_delete<HUDCompassMarker>>, BSTArrayHeapAllocator>::ConstructItems<HUDCompassMarker *>(unsigned int, unsigned int, HUDCompassMarker *);
template void BSTArray<HUDMarkerData const *, BSScrapArrayAllocator>::ConstructItems<HUDMarkerData *>(unsigned int, unsigned int, HUDMarkerData *);
template void CalculateCompassMarkersFunctor::CopyOutHUDMarkerData<BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>>(BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48> &) const;
template void HUDDataModel::CopyOutHUDMarkerData<BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>>(BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48> &) const;
template void BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::CopyTo<BSTObjectArenaScrapAlloc, 48>(BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48> &) const;
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *, BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *, BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *> const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *const &);
template unsigned int Find<BSTEventSink<ShowingLongSubtitleEvent> *, ArrayEqualFunctor<BSTEventSink<ShowingLongSubtitleEvent> *, BSTEventSink<ShowingLongSubtitleEvent> *>, BSTArrayHeapAllocator, BSTEventSink<ShowingLongSubtitleEvent> *>(BSTArray<BSTEventSink<ShowingLongSubtitleEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ShowingLongSubtitleEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<ShowingLongSubtitleEvent> *, BSTEventSink<ShowingLongSubtitleEvent> *> const &);
template unsigned int Find<BSTEventSink<ShowingLongSubtitleEvent> *, BSTArrayHeapAllocator, BSTEventSink<ShowingLongSubtitleEvent> *>(BSTArray<BSTEventSink<ShowingLongSubtitleEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ShowingLongSubtitleEvent> *const &);
template unsigned int Find<HUDModeType, ArrayEqualFunctor<HUDModeType, HUDModeType>, BSTArrayHeapAllocator, HUDModeType>(BSTArray<HUDModeType, BSTArrayHeapAllocator> const &, HUDModeType const &, unsigned int, ArrayEqualFunctor<HUDModeType, HUDModeType> const &);
template unsigned int Find<HUDModeType, BSTArrayHeapAllocator, HUDModeType>(BSTArray<HUDModeType, BSTArrayHeapAllocator> const &, HUDModeType const &);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *, BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *const &, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *, BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *> const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *const &);
template bool IsInArray<BSTEventSink<ShowingLongSubtitleEvent> *, ArrayEqualFunctor<BSTEventSink<ShowingLongSubtitleEvent> *, BSTEventSink<ShowingLongSubtitleEvent> *>, BSTArrayHeapAllocator, BSTEventSink<ShowingLongSubtitleEvent> *>(BSTArray<BSTEventSink<ShowingLongSubtitleEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ShowingLongSubtitleEvent> *const &, ArrayEqualFunctor<BSTEventSink<ShowingLongSubtitleEvent> *, BSTEventSink<ShowingLongSubtitleEvent> *> const &);
template bool IsInArray<BSTEventSink<ShowingLongSubtitleEvent> *, BSTArrayHeapAllocator, BSTEventSink<ShowingLongSubtitleEvent> *>(BSTArray<BSTEventSink<ShowingLongSubtitleEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ShowingLongSubtitleEvent> *const &);
template void BSTGlobalEvent::Notify<BSTValueRequestEvent<ShowingLongSubtitleEvent>>(BSTValueRequestEvent<ShowingLongSubtitleEvent> const &);
template void BSTGlobalEvent::RegisterSink<ShowingLongSubtitleEvent>(BSTEventSink<ShowingLongSubtitleEvent> *);
template void BSTGlobalEvent::UnregisterSink<ShowingLongSubtitleEvent>(BSTEventSink<ShowingLongSubtitleEvent> *);
template HUDCompassMarker *&& std::move<HUDCompassMarker *&>(HUDCompassMarker *&);
template BSScrapArray<HUDCompassMarker *>::BSScrapArray(unsigned int);
template BSScrapArray<HUDMarkerData const *>::BSScrapArray(unsigned int);
template BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<ShowingLongSubtitleEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<HUDCompassMarker *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<HUDMarkerData const *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<std::unique_ptr<HUDCompassDirectionMarker, std::default_delete<HUDCompassDirectionMarker>>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<std::unique_ptr<HUDCompassMarker, std::default_delete<HUDCompassMarker>>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *>::BSTArrayConstIterator(BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *const *);
template BSTArrayConstIterator<HUDCompassMarker *>::BSTArrayConstIterator(HUDCompassMarker *const *);
template BSTArrayConstIterator<HUDCompassMarker *>::BSTArrayConstIterator(BSTArrayConstIterator<HUDCompassMarker *> const &);
template BSTArrayConstIterator<HUDMarkerData const *>::BSTArrayConstIterator(HUDMarkerData const *const *);
template BSTArrayConstIterator<std::unique_ptr<HUDCompassDirectionMarker, std::default_delete<HUDCompassDirectionMarker>>>::BSTArrayConstIterator(std::unique_ptr<HUDCompassDirectionMarker, std::default_delete<HUDCompassDirectionMarker>> const *);
template BSTArrayConstIterator<std::unique_ptr<HUDCompassMarker, std::default_delete<HUDCompassMarker>>>::BSTArrayConstIterator(std::unique_ptr<HUDCompassMarker, std::default_delete<HUDCompassMarker>> const *);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *>::BSTArrayIterator(BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> **);
template BSTArrayIterator<HUDCompassMarker *>::BSTArrayIterator(HUDCompassMarker **);
template BSTArrayIterator<HUDCompassMarker *>::BSTArrayIterator(BSTArrayIterator<HUDCompassMarker *> const &);
template BSTArrayIterator<HUDMarkerData const *>::BSTArrayIterator(HUDMarkerData const **);
template BSTArrayIterator<std::unique_ptr<HUDCompassDirectionMarker, std::default_delete<HUDCompassDirectionMarker>>>::BSTArrayIterator(std::unique_ptr<HUDCompassDirectionMarker, std::default_delete<HUDCompassDirectionMarker>> *);
template BSTArrayIterator<std::unique_ptr<HUDCompassMarker, std::default_delete<HUDCompassMarker>>>::BSTArrayIterator(std::unique_ptr<HUDCompassMarker, std::default_delete<HUDCompassMarker>> *);
template BSTEventSink<ShowingLongSubtitleEvent>::BSTEventSink();
template BSTEventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>::BSTEventSource();
template BSTEventSource<ShowingLongSubtitleEvent>::BSTEventSource();
template BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>::BSTObjectArena();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>>::BSTSingletonSDMOpStaticBuffer();
template BSTValueEventSink<ShowingLongSubtitleEvent>::BSTValueEventSink();
template BSTValueRequestEvent<ShowingLongSubtitleEvent>::BSTValueRequestEvent(BSTValueEventSink<ShowingLongSubtitleEvent> &);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template std::_Unique_ptr_base<HUDCompassDirectionMarker, std::default_delete<HUDCompassDirectionMarker>, 1>::_Unique_ptr_base(HUDCompassDirectionMarker *);
template std::_Unique_ptr_base<HUDCompassMarker, std::default_delete<HUDCompassMarker>, 1>::_Unique_ptr_base(HUDCompassMarker *);
template std::default_delete<HUDCompassDirectionMarker>::default_delete();
template std::default_delete<HUDCompassMarker>::default_delete();
template std::unique_ptr<HUDCompassDirectionMarker, std::default_delete<HUDCompassDirectionMarker>>::unique_ptr(HUDCompassDirectionMarker *);
template std::unique_ptr<HUDCompassMarker, std::default_delete<HUDCompassMarker>>::unique_ptr(HUDCompassMarker *);
template BSTValueEventSink<ShowingLongSubtitleEvent>::BSTEventValueData::BSTEventValueData();
template BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::Iterator::Iterator(HUDMarkerData *, BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::Page *);
template BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::Iterator::Iterator(BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::Iterator const &);
template BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>::Iterator::Iterator(HUDMarkerData *, BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>::Page *);
template BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>::Iterator::Iterator(BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>::Iterator const &);
template BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>::Page::Page(BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>::Page **&);
template BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<ShowingLongSubtitleEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<HUDCompassMarker *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<HUDMarkerData const *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<std::unique_ptr<HUDCompassDirectionMarker, std::default_delete<HUDCompassDirectionMarker>>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<std::unique_ptr<HUDCompassMarker, std::default_delete<HUDCompassMarker>>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<HUDCompassMarker *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<HUDMarkerData const *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<std::unique_ptr<HUDCompassDirectionMarker, std::default_delete<HUDCompassDirectionMarker>>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<std::unique_ptr<HUDCompassMarker, std::default_delete<HUDCompassMarker>>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *>::~BSTArrayIterator();
template BSTArrayIterator<HUDCompassMarker *>::~BSTArrayIterator();
template BSTArrayIterator<HUDMarkerData const *>::~BSTArrayIterator();
template BSTArrayIterator<std::unique_ptr<HUDCompassDirectionMarker, std::default_delete<HUDCompassDirectionMarker>>>::~BSTArrayIterator();
template BSTArrayIterator<std::unique_ptr<HUDCompassMarker, std::default_delete<HUDCompassMarker>>>::~BSTArrayIterator();
template BSTEventSink<ShowingLongSubtitleEvent>::~BSTEventSink();
template BSTEventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>::~BSTEventSource();
template BSTEventSource<ShowingLongSubtitleEvent>::~BSTEventSource();
template BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>::~BSTObjectArena();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>>::~BSTSingletonSDMOpStaticBuffer();
template BSTValueEventSink<ShowingLongSubtitleEvent>::~BSTValueEventSink();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>::~EventSource();
template BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>::~EventSource();
template std::unique_ptr<HUDCompassDirectionMarker, std::default_delete<HUDCompassDirectionMarker>>::~unique_ptr();
template std::unique_ptr<HUDCompassMarker, std::default_delete<HUDCompassMarker>>::~unique_ptr();
template BSTValueEventSink<ShowingLongSubtitleEvent>::BSTEventValueData::~BSTEventValueData();
template BSTArrayIterator<HUDCompassMarker *> const & BSTArrayIterator<HUDCompassMarker *>::operator=(BSTArrayIterator<HUDCompassMarker *> const &);
template bool BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::Iterator::operator==(BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::Iterator const &) const;
template bool BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>::Iterator::operator==(BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>::Iterator const &) const;
template bool BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *> const &) const;
template bool BSTArrayConstIterator<HUDCompassMarker *>::operator!=(BSTArrayConstIterator<HUDCompassMarker *> const &) const;
template bool BSTArrayConstIterator<HUDMarkerData const *>::operator!=(BSTArrayConstIterator<HUDMarkerData const *> const &) const;
template bool BSTArrayConstIterator<std::unique_ptr<HUDCompassDirectionMarker, std::default_delete<HUDCompassDirectionMarker>>>::operator!=(BSTArrayConstIterator<std::unique_ptr<HUDCompassDirectionMarker, std::default_delete<HUDCompassDirectionMarker>>> const &) const;
template bool BSTArrayConstIterator<std::unique_ptr<HUDCompassMarker, std::default_delete<HUDCompassMarker>>>::operator!=(BSTArrayConstIterator<std::unique_ptr<HUDCompassMarker, std::default_delete<HUDCompassMarker>>> const &) const;
template bool BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::Iterator::operator!=(BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::Iterator const &) const;
template bool BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>::Iterator::operator!=(BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>::Iterator const &) const;
template BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *const & BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<ShowingLongSubtitleEvent> *const & BSTArray<BSTEventSink<ShowingLongSubtitleEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template HUDModeType const & BSTArray<HUDModeType, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *& BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *>::operator*() const;
template HUDCompassMarker *& BSTArrayIterator<HUDCompassMarker *>::operator*() const;
template HUDMarkerData const *& BSTArrayIterator<HUDMarkerData const *>::operator*() const;
template std::unique_ptr<HUDCompassDirectionMarker, std::default_delete<HUDCompassDirectionMarker>> & BSTArrayIterator<std::unique_ptr<HUDCompassDirectionMarker, std::default_delete<HUDCompassDirectionMarker>>>::operator*() const;
template std::unique_ptr<HUDCompassMarker, std::default_delete<HUDCompassMarker>> & BSTArrayIterator<std::unique_ptr<HUDCompassMarker, std::default_delete<HUDCompassMarker>>>::operator*() const;
template HUDCompassDirectionMarker & std::unique_ptr<HUDCompassDirectionMarker, std::default_delete<HUDCompassDirectionMarker>>::operator*() const;
template HUDCompassMarker & std::unique_ptr<HUDCompassMarker, std::default_delete<HUDCompassMarker>>::operator*() const;
template HUDMarkerData & BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::Iterator::operator*();
template HUDMarkerData & BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>::Iterator::operator*();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *> & BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *>::operator++();
template BSTArrayIterator<HUDCompassMarker *> & BSTArrayIterator<HUDCompassMarker *>::operator++();
template BSTArrayIterator<HUDMarkerData const *> & BSTArrayIterator<HUDMarkerData const *>::operator++();
template BSTArrayIterator<std::unique_ptr<HUDCompassDirectionMarker, std::default_delete<HUDCompassDirectionMarker>>> & BSTArrayIterator<std::unique_ptr<HUDCompassDirectionMarker, std::default_delete<HUDCompassDirectionMarker>>>::operator++();
template BSTArrayIterator<std::unique_ptr<HUDCompassMarker, std::default_delete<HUDCompassMarker>>> & BSTArrayIterator<std::unique_ptr<HUDCompassMarker, std::default_delete<HUDCompassMarker>>>::operator++();
template BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::Iterator & BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::Iterator::operator++();
template BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>::Iterator & BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>::Iterator::operator++();
template bool ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *, BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *>::operator()(BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *const &, BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<ShowingLongSubtitleEvent> *, BSTEventSink<ShowingLongSubtitleEvent> *>::operator()(BSTEventSink<ShowingLongSubtitleEvent> *const &, BSTEventSink<ShowingLongSubtitleEvent> *const &) const;
template bool ArrayEqualFunctor<HUDModeType, HUDModeType>::operator()(HUDModeType const &, HUDModeType const &) const;
template void std::default_delete<HUDCompassDirectionMarker>::operator()(HUDCompassDirectionMarker *) const;
template void std::default_delete<HUDCompassMarker>::operator()(HUDCompassMarker *) const;
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *const &);
template unsigned int BSTArray<BSTEventSink<ShowingLongSubtitleEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<ShowingLongSubtitleEvent> *const &);
template unsigned int BSTArray<HUDCompassMarker *, BSScrapArrayAllocator>::Add(HUDCompassMarker *&&);
template unsigned int BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>::Add(HUDMarkerData const &);
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<ShowingLongSubtitleEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<HUDCompassMarker *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<HUDMarkerData const *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<std::unique_ptr<HUDCompassDirectionMarker, std::default_delete<HUDCompassDirectionMarker>>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<std::unique_ptr<HUDCompassMarker, std::default_delete<HUDCompassMarker>>, BSTArrayHeapAllocator>::AddUninitialized();
template BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::Iterator BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::Begin() const;
template BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>::Iterator BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>::Begin() const;
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<ShowingLongSubtitleEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<HUDCompassMarker *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<HUDMarkerData const *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<std::unique_ptr<HUDCompassDirectionMarker, std::default_delete<HUDCompassDirectionMarker>>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<std::unique_ptr<HUDCompassMarker, std::default_delete<HUDCompassMarker>>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>::Clear(bool);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>>::Destroy(BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>>::Destroy(BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent> *);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ShowingLongSubtitleEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<HUDCompassMarker *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<HUDMarkerData const *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<std::unique_ptr<HUDCompassDirectionMarker, std::default_delete<HUDCompassDirectionMarker>>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<std::unique_ptr<HUDCompassMarker, std::default_delete<HUDCompassMarker>>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::Iterator BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::End() const;
template BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>::Iterator BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>::End() const;
template unsigned int BSTArray<HUDCompassMarker *, BSScrapArrayAllocator>::GetIndex(BSTArrayIterator<HUDCompassMarker *>);
template HUDCompassMarker *& BSTArray<HUDCompassMarker *, BSScrapArrayAllocator>::GetLast();
template std::unique_ptr<HUDCompassMarker, std::default_delete<HUDCompassMarker>> & BSTArray<std::unique_ptr<HUDCompassMarker, std::default_delete<HUDCompassMarker>>, BSTArrayHeapAllocator>::GetLast();
template bool BSTValueEventSink<ShowingLongSubtitleEvent>::HasValueAndValueIs(bool const &) const;
template bool BSTArray<HUDCompassMarker *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<HUDMarkerData const *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<std::unique_ptr<HUDCompassDirectionMarker, std::default_delete<HUDCompassDirectionMarker>>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<std::unique_ptr<HUDCompassMarker, std::default_delete<HUDCompassMarker>>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>>>>::KillSDM();
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ShowingLongSubtitleEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<HUDCompassMarker *, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>::Notify(BSTValueRequestEvent<ShowingLongSubtitleEvent> const &);
template void BSTValueEventSink<ShowingLongSubtitleEvent>::OnEventReceived(BSTOptional<bool> const &);
template char const * BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::PageEnd(BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::Page const *);
template char const * BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>::PageEnd(BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>::Page const *);
template HUDMarkerData const * BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::PageEndT(BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::Page const *);
template HUDMarkerData const * BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>::PageEndT(BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>::Page const *);
template BSEventNotifyControl BSTValueEventSink<ShowingLongSubtitleEvent>::ProcessEvent(ShowingLongSubtitleEvent const &, BSTEventSource<ShowingLongSubtitleEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>>::QBuffer();
template bool BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>::QEmpty() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>>>>::QInitialized();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>> & BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template HUDDataModel & BSTSingletonSDM<HUDDataModel, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>>>>::QInstance();
template BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>>>>::QInstance();
template HUDDataModel & BSTSingletonSDMBase<BSTSDMTraits<HUDDataModel, BSTSingletonSDMOpStaticBuffer<HUDDataModel>>>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>>>>::QInstancePtr();
template HUDDataModel *& BSTSingletonSDMBase<BSTSDMTraits<HUDDataModel, BSTSingletonSDMOpStaticBuffer<HUDDataModel>>>::QInstancePtr();
template unsigned int BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>::QSize() const;
template void BSTEventSource<ShowingLongSubtitleEvent>::RegisterSink(BSTEventSink<ShowingLongSubtitleEvent> *);
template void BSTArray<HUDCompassMarker *, BSScrapArrayAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<HUDCompassMarker *> BSTArray<HUDCompassMarker *, BSScrapArrayAllocator>::RemoveAt(BSTArrayIterator<HUDCompassMarker *>);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ShowingLongSubtitleEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<HUDCompassMarker *> BSTArray<HUDCompassMarker *, BSScrapArrayAllocator>::RemoveFast(BSTArrayIterator<HUDCompassMarker *>);
template void BSTArray<HUDCompassMarker *, BSScrapArrayAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>::RemoveHeadPage(bool);
template void BSTArray<HUDCompassMarker *, BSScrapArrayAllocator>::RemoveLast();
template void * BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>::Reserve();
template void BSTEventSource<ShowingLongSubtitleEvent>::UnregisterSink(BSTEventSink<ShowingLongSubtitleEvent> *);
template void std::unique_ptr<HUDCompassDirectionMarker, std::default_delete<HUDCompassDirectionMarker>>::_Delete();
template void std::unique_ptr<HUDCompassMarker, std::default_delete<HUDCompassMarker>>::_Delete();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<HUDCompassMarker *> BSTArray<HUDCompassMarker *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<HUDMarkerData const *> BSTArray<HUDMarkerData const *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<std::unique_ptr<HUDCompassDirectionMarker, std::default_delete<HUDCompassDirectionMarker>>> BSTArray<std::unique_ptr<HUDCompassDirectionMarker, std::default_delete<HUDCompassDirectionMarker>>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<std::unique_ptr<HUDCompassMarker, std::default_delete<HUDCompassMarker>>> BSTArray<std::unique_ptr<HUDCompassMarker, std::default_delete<HUDCompassMarker>>, BSTArrayHeapAllocator>::begin();
template BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::Iterator BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::begin() const;
template BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>::Iterator BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>::begin() const;
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<HUDCompassMarker *> BSTArray<HUDCompassMarker *, BSScrapArrayAllocator>::end();
template BSTArrayIterator<HUDMarkerData const *> BSTArray<HUDMarkerData const *, BSScrapArrayAllocator>::end();
template BSTArrayIterator<std::unique_ptr<HUDCompassDirectionMarker, std::default_delete<HUDCompassDirectionMarker>>> BSTArray<std::unique_ptr<HUDCompassDirectionMarker, std::default_delete<HUDCompassDirectionMarker>>, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<std::unique_ptr<HUDCompassMarker, std::default_delete<HUDCompassMarker>>> BSTArray<std::unique_ptr<HUDCompassMarker, std::default_delete<HUDCompassMarker>>, BSTArrayHeapAllocator>::end();
template BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::Iterator BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::end() const;
template BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>::Iterator BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>::end() const;
template HUDCompassDirectionMarker * std::unique_ptr<HUDCompassDirectionMarker, std::default_delete<HUDCompassDirectionMarker>>::get() const;
template HUDCompassMarker * std::unique_ptr<HUDCompassMarker, std::default_delete<HUDCompassMarker>>::get() const;
template std::default_delete<HUDCompassDirectionMarker> & std::_Unique_ptr_base<HUDCompassDirectionMarker, std::default_delete<HUDCompassDirectionMarker>, 1>::get_deleter();
template std::default_delete<HUDCompassMarker> & std::_Unique_ptr_base<HUDCompassMarker, std::default_delete<HUDCompassMarker>, 1>::get_deleter();

#ifdef BETAVERSION
template HUDCompassDirectionMarker & mustDerefHelper::mustDerefT<std::unique_ptr<HUDCompassDirectionMarker, std::default_delete<HUDCompassDirectionMarker>>>(std::unique_ptr<HUDCompassDirectionMarker, std::default_delete<HUDCompassDirectionMarker>> const &, char const *);
template HUDCompassMarker & mustDerefHelper::mustDerefT<std::unique_ptr<HUDCompassMarker, std::default_delete<HUDCompassMarker>>>(std::unique_ptr<HUDCompassMarker, std::default_delete<HUDCompassMarker>> const &, char const *);
template HUDCompassDirectionMarker & mustDerefHelper::mustDerefT<HUDCompassDirectionMarker>(HUDCompassDirectionMarker *, char const *);
template HUDCompassMarker & mustDerefHelper::mustDerefT<HUDCompassMarker>(HUDCompassMarker *, char const *);
template HUDMarkerData const & mustDerefHelper::mustDerefT<HUDMarkerData>(HUDMarkerData const *, char const *);
template void BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>::ClearFront(bool);
#endif
