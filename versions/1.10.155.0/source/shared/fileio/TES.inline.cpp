// The inline functions and templates of headers that the original's compiler wrote out for TES.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bsmain/bsocclusionshape.h"
#include "bsmain/bsportal.h"
#include "bsmenu/uimessagequeue.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrycache.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceentryqueue.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsprecomputedvisibility.h"
#include "game/ai/bgsplayerevents.h"
#include "game/interface/menucontrols.h"
#include "game/interface/menus/messageboxmenu.h"
#include "game/misc/calendar.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitlistbase.h"
#include "gamebryo/corelibs/nimain/nitpointerallocator.h"
#include "gamebryo/corelibs/nimain/nitpointerlistbase.h"
#include "shared/distantterrain/bgsdistanttreeblock.h"
#include "shared/fileio/tes.h"
#include "shared/fileio/tes.local.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/havok/exteriorcellsingleton.h"
#include "shared/havok/focollisionlistener.h"
#include "shared/pathfinding/obstacle/navmeshobstaclemanager.h"
#include "shared/tesforms/character/tesactorbase.h"
#include "shared/tesforms/character/tesidlemanager.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/objects/bgsaddonnode.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/water/bgsautowater.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>::Add<TESActorBase *, unsigned short>(TESActorBase *, unsigned short);
template __int64 BSAbs<__int64>(__int64);
template void BSTArray<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<LoadingStatusChanged::Event> *const &>(unsigned int, unsigned int, BSTEventSink<LoadingStatusChanged::Event> *const &);
template void BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>::ConstructItems<TESActorBase *, unsigned short>(unsigned int, unsigned int, TESActorBase *, unsigned short);
template unsigned int Find<BSTEventSink<LoadingStatusChanged::Event> *, ArrayEqualFunctor<BSTEventSink<LoadingStatusChanged::Event> *, BSTEventSink<LoadingStatusChanged::Event> *>, BSTArrayHeapAllocator, BSTEventSink<LoadingStatusChanged::Event> *>(BSTArray<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<LoadingStatusChanged::Event> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<LoadingStatusChanged::Event> *, BSTEventSink<LoadingStatusChanged::Event> *> const &);
template unsigned int Find<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator, BSTEventSink<LoadingStatusChanged::Event> *>(BSTArray<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<LoadingStatusChanged::Event> *const &);
template unsigned int Find<TESBoundObject *, ArrayEqualFunctor<TESBoundObject *, TESBoundObject *>, BSScrapArrayAllocator, TESBoundObject *>(BSTArray<TESBoundObject *, BSScrapArrayAllocator> const &, TESBoundObject *const &, unsigned int, ArrayEqualFunctor<TESBoundObject *, TESBoundObject *> const &);
template unsigned int Find<TESBoundObject *, BSScrapArrayAllocator, TESBoundObject *>(BSTArray<TESBoundObject *, BSScrapArrayAllocator> const &, TESBoundObject *const &);
template bool IsInArray<BSTEventSink<LoadingStatusChanged::Event> *, ArrayEqualFunctor<BSTEventSink<LoadingStatusChanged::Event> *, BSTEventSink<LoadingStatusChanged::Event> *>, BSTArrayHeapAllocator, BSTEventSink<LoadingStatusChanged::Event> *>(BSTArray<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<LoadingStatusChanged::Event> *const &, ArrayEqualFunctor<BSTEventSink<LoadingStatusChanged::Event> *, BSTEventSink<LoadingStatusChanged::Event> *> const &);
template bool IsInArray<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator, BSTEventSink<LoadingStatusChanged::Event> *>(BSTArray<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<LoadingStatusChanged::Event> *const &);
template BSTArray<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator>();
template BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>::BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<LoadingStatusChanged::Event> *>::BSTArrayConstIterator(BSTEventSink<LoadingStatusChanged::Event> *const *);
template BSTArrayConstIterator<BSTTuple<TESActorBase *, unsigned short>>::BSTArrayConstIterator(BSTTuple<TESActorBase *, unsigned short> const *);
template BSTArrayConstIterator<BSTTuple<TESActorBase *, unsigned short>>::BSTArrayConstIterator(BSTArrayConstIterator<BSTTuple<TESActorBase *, unsigned short>> const &);
template BSTArrayIterator<BSTEventSink<LoadingStatusChanged::Event> *>::BSTArrayIterator(BSTEventSink<LoadingStatusChanged::Event> **);
template BSTArrayIterator<BSTTuple<TESActorBase *, unsigned short>>::BSTArrayIterator(BSTTuple<TESActorBase *, unsigned short> *);
template BSTArrayIterator<BSTTuple<TESActorBase *, unsigned short>>::BSTArrayIterator(BSTArrayIterator<BSTTuple<TESActorBase *, unsigned short>> const &);
template BSTEventSource<LoadingStatusChanged::Event>::BSTEventSource<LoadingStatusChanged::Event>();
template BSTSingletonImplicit<CellAttachDetachEventSource::CellAttachDetachEventSourceSingleton>::BSTSingletonImplicit<CellAttachDetachEventSource::CellAttachDetachEventSourceSingleton>();
template BSTTuple<TESActorBase *, unsigned short>::BSTTuple(TESActorBase *const &, unsigned short const &);
template BSTTuple<TESActorBase *, unsigned short>::BSTTuple<TESActorBase *, unsigned short>();
template BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *, BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>::CArgs>, BSResource::EntryDB<BGSBttDB::DBTraits>>, 1024>::StreamRequest::StreamRequest();
template BSTArray<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator>();
template BSTArray<BGSDefaultObject *, BSTArrayHeapAllocator>::~BSTArray<BGSDefaultObject *, BSTArrayHeapAllocator>();
template BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>::~BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<LoadingStatusChanged::Event> *>::~BSTArrayConstIterator<BSTEventSink<LoadingStatusChanged::Event> *>();
template BSTArrayConstIterator<BSTTuple<TESActorBase *, unsigned short>>::~BSTArrayConstIterator<BSTTuple<TESActorBase *, unsigned short>>();
template BSTArrayIterator<BSTEventSink<LoadingStatusChanged::Event> *>::~BSTArrayIterator<BSTEventSink<LoadingStatusChanged::Event> *>();
template BSTArrayIterator<BSTTuple<TESActorBase *, unsigned short>>::~BSTArrayIterator<BSTTuple<TESActorBase *, unsigned short>>();
template BSTEventSink<PositionPlayerEvent>::~BSTEventSink<PositionPlayerEvent>();
template BSTSingletonImplicit<CellAttachDetachEventSource::CellAttachDetachEventSourceSingleton>::~BSTSingletonImplicit<CellAttachDetachEventSource::CellAttachDetachEventSourceSingleton>();
template BSResource::Entry<BGSDistantTreeBlock *, BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>::CArgs>::~Entry<BGSDistantTreeBlock *, BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>::CArgs>();
template BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *, BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>::CArgs>, BSResource::EntryDB<BGSBttDB::DBTraits>>, 1024>::StreamRequest::~StreamRequest();
template BSTArrayIterator<BSTTuple<TESActorBase *, unsigned short>> const & BSTArrayIterator<BSTTuple<TESActorBase *, unsigned short>>::operator=(BSTArrayIterator<BSTTuple<TESActorBase *, unsigned short>> const &);
template bool BSTArrayConstIterator<BSTEventSink<LoadingStatusChanged::Event> *>::operator!=(BSTArrayConstIterator<BSTEventSink<LoadingStatusChanged::Event> *> const &) const;
template bool BSTArrayConstIterator<BSTTuple<TESActorBase *, unsigned short>>::operator!=(BSTArrayConstIterator<BSTTuple<TESActorBase *, unsigned short>> const &) const;
template BSTEventSink<LoadingStatusChanged::Event> *const & BSTArray<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template TESBoundObject *const & BSTArray<TESBoundObject *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSTTuple<TESActorBase *, unsigned short> & BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTEventSink<LoadingStatusChanged::Event> *& BSTArrayIterator<BSTEventSink<LoadingStatusChanged::Event> *>::operator*() const;
template BSTTuple<TESActorBase *, unsigned short> & BSTArrayIterator<BSTTuple<TESActorBase *, unsigned short>>::operator*() const;
template BSTArrayIterator<BSTEventSink<LoadingStatusChanged::Event> *> & BSTArrayIterator<BSTEventSink<LoadingStatusChanged::Event> *>::operator++();
template BSTArrayIterator<BSTTuple<TESActorBase *, unsigned short>> & BSTArrayIterator<BSTTuple<TESActorBase *, unsigned short>>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<LoadingStatusChanged::Event> *, BSTEventSink<LoadingStatusChanged::Event> *>::operator()(BSTEventSink<LoadingStatusChanged::Event> *const &, BSTEventSink<LoadingStatusChanged::Event> *const &) const;
template bool ArrayEqualFunctor<TESBoundObject *, TESBoundObject *>::operator()(TESBoundObject *const &, TESBoundObject *const &) const;
template unsigned int BSTArray<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator>::Add(BSTEventSink<LoadingStatusChanged::Event> *const &);
template unsigned int BSTArray<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSDefaultObject *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template BGSAutoWater * BSTSingletonSDMOpStaticBuffer<BGSAutoWater>::Create();
template TESDataHandler * BSTSingletonSDMOpStaticBuffer<TESDataHandler>::Create();
template TESIdleManager * BSTSingletonSDMOpStaticBuffer<TESIdleManager>::Create();
template void BSTSingletonSDMOpStaticBuffer<BGSAutoWater>::Destroy(BGSAutoWater *);
template void BSTSingletonSDMOpStaticBuffer<TESDataHandler>::Destroy(TESDataHandler *);
template void BSTSingletonSDMOpStaticBuffer<TESIdleManager>::Destroy(TESIdleManager *);
template void BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantTreeBlock *, BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::Destroy(BSResource::Entry<BGSDistantTreeBlock *, BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>::CArgs> *);
template void BSTArray<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSDefaultObject *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void * NiTListBase<NiTPointerAllocator<unsigned __int64>, BSOcclusionShape *>::GetHeadPos() const;
template void * NiTListBase<NiTPointerAllocator<unsigned __int64>, BSPortal *>::GetHeadPos() const;
template unsigned int BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BSTTuple<TESActorBase *, unsigned short>>);
template BSOcclusionShape *const & NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSOcclusionShape *>::GetNext(void *&) const;
template BSPortal *const & NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSPortal *>::GetNext(void *&) const;
template unsigned int NiTArray<BGSAddonNode *, NiTMallocInterface<BGSAddonNode *>>::GetSize() const;
template void BSTSingletonSDM<BGSAutoWater, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<TESIdleManager, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSAutoWater, BSTSingletonSDMOpStaticBuffer<BGSAutoWater>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<TESDataHandler, BSTSingletonSDMOpStaticBuffer<TESDataHandler>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<TESIdleManager, BSTSingletonSDMOpStaticBuffer<TESIdleManager>>>::InitSDM();
template void BSTSingletonSDM<BGSAutoWater, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<TESIdleManager, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSAutoWater, BSTSingletonSDMOpStaticBuffer<BGSAutoWater>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<TESDataHandler, BSTSingletonSDMOpStaticBuffer<TESDataHandler>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<TESIdleManager, BSTSingletonSDMOpStaticBuffer<TESIdleManager>>>::KillSDM();
template void BSTArray<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<LoadingStatusChanged::Event>::Notify(LoadingStatusChanged::Event const &);
template void BSResource::EntryQueue<BSResource::Entry<BGSDistantTreeBlock *, BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>::CArgs>>::Push(BSResource::Entry<BGSDistantTreeBlock *, BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>::CArgs> *);
template void BSResource::EntryBucketQueue<BSResource::Entry<BGSDistantTreeBlock *, BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>::CArgs>, 128>::PushAbsolute(BSResource::Entry<BGSDistantTreeBlock *, BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>::CArgs> *, unsigned int);
template void * BSTSingletonSDMOpStaticBuffer<BGSAutoWater>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<TESDataHandler>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<TESIdleManager>::QBuffer();
template bool BSTSingletonSDMBase<BSTSDMTraits<TESDataHandler, BSTSingletonSDMOpStaticBuffer<TESDataHandler>>>::QInitialized();
template ExteriorCellSingleton & BSTSingletonExplicit<ExteriorCellSingleton>::QInstance();
template CellAttachDetachEventSource::CellAttachDetachEventSourceSingleton & BSTSingletonImplicit<CellAttachDetachEventSource::CellAttachDetachEventSourceSingleton>::QInstance();
template BGSAutoWater & BSTSingletonSDM<BGSAutoWater, BSTSingletonSDMOpStaticBuffer>::QInstance();
template Calendar & BSTSingletonSDM<Calendar, BSTSingletonSDMOpStaticBuffer>::QInstance();
template FOCollisionListener & BSTSingletonSDM<FOCollisionListener, BSTSingletonSDMOpStaticBuffer>::QInstance();
template MenuControls & BSTSingletonSDM<MenuControls, BSTSingletonSDMOpStaticBuffer>::QInstance();
template MessageMenuManager & BSTSingletonSDM<MessageMenuManager, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSPrecomputedVisibility::MultiCellVisibilityData & BSTSingletonSDM<BSPrecomputedVisibility::MultiCellVisibilityData, BSTSingletonSDMOpStaticBuffer>::QInstance();
template NavMeshObstacleManager & BSTSingletonSDM<NavMeshObstacleManager, BSTSingletonSDMOpStaticBuffer>::QInstance();
template UIMessageQueue & BSTSingletonSDM<UIMessageQueue, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BGSAutoWater & BSTSingletonSDMBase<BSTSDMTraits<BGSAutoWater, BSTSingletonSDMOpStaticBuffer<BGSAutoWater>>>::QInstance();
template Calendar & BSTSingletonSDMBase<BSTSDMTraits<Calendar, BSTSingletonSDMOpStaticBuffer<Calendar>>>::QInstance();
template FOCollisionListener & BSTSingletonSDMBase<BSTSDMTraits<FOCollisionListener, BSTSingletonSDMOpStaticBuffer<FOCollisionListener>>>::QInstance();
template MenuControls & BSTSingletonSDMBase<BSTSDMTraits<MenuControls, BSTSingletonSDMOpStaticBuffer<MenuControls>>>::QInstance();
template MessageMenuManager & BSTSingletonSDMBase<BSTSDMTraits<MessageMenuManager, BSTSingletonSDMOpStaticBuffer<MessageMenuManager>>>::QInstance();
template BSPrecomputedVisibility::MultiCellVisibilityData & BSTSingletonSDMBase<BSTSDMTraits<BSPrecomputedVisibility::MultiCellVisibilityData, BSTSingletonSDMOpStaticBuffer<BSPrecomputedVisibility::MultiCellVisibilityData>>>::QInstance();
template NavMeshObstacleManager & BSTSingletonSDMBase<BSTSDMTraits<NavMeshObstacleManager, BSTSingletonSDMOpStaticBuffer<NavMeshObstacleManager>>>::QInstance();
template UIMessageQueue & BSTSingletonSDMBase<BSTSDMTraits<UIMessageQueue, BSTSingletonSDMOpStaticBuffer<UIMessageQueue>>>::QInstance();
template BGSAutoWater *& BSTSingletonSDMBase<BSTSDMTraits<BGSAutoWater, BSTSingletonSDMOpStaticBuffer<BGSAutoWater>>>::QInstancePtr();
template Calendar *& BSTSingletonSDMBase<BSTSDMTraits<Calendar, BSTSingletonSDMOpStaticBuffer<Calendar>>>::QInstancePtr();
template FOCollisionListener *& BSTSingletonSDMBase<BSTSDMTraits<FOCollisionListener, BSTSingletonSDMOpStaticBuffer<FOCollisionListener>>>::QInstancePtr();
template MenuControls *& BSTSingletonSDMBase<BSTSDMTraits<MenuControls, BSTSingletonSDMOpStaticBuffer<MenuControls>>>::QInstancePtr();
template MessageMenuManager *& BSTSingletonSDMBase<BSTSDMTraits<MessageMenuManager, BSTSingletonSDMOpStaticBuffer<MessageMenuManager>>>::QInstancePtr();
template BSPrecomputedVisibility::MultiCellVisibilityData *& BSTSingletonSDMBase<BSTSDMTraits<BSPrecomputedVisibility::MultiCellVisibilityData, BSTSingletonSDMOpStaticBuffer<BSPrecomputedVisibility::MultiCellVisibilityData>>>::QInstancePtr();
template NavMeshObstacleManager *& BSTSingletonSDMBase<BSTSDMTraits<NavMeshObstacleManager, BSTSingletonSDMOpStaticBuffer<NavMeshObstacleManager>>>::QInstancePtr();
template TESIdleManager *& BSTSingletonSDMBase<BSTSDMTraits<TESIdleManager, BSTSingletonSDMOpStaticBuffer<TESIdleManager>>>::QInstancePtr();
template UIMessageQueue *& BSTSingletonSDMBase<BSTSDMTraits<UIMessageQueue, BSTSingletonSDMOpStaticBuffer<UIMessageQueue>>>::QInstancePtr();
template struct Emit<TES::ParticleObjectCache * (TES::ParticleObjectCache::*)(), &TES::ParticleObjectCache::QNext>;
template BSResource::Entry<BGSDistantTreeBlock *, BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>::CArgs> * BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantTreeBlock *, BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::QTombstone();
template ExteriorCellSingleton *& BSTSingletonExplicit<ExteriorCellSingleton>::QinstancePtr();
template void BSTEventSource<LoadingStatusChanged::Event>::RegisterSink(BSTEventSink<LoadingStatusChanged::Event> *);
template void BSResource::REntryCache<BSResource::EntryCacheTraits<BGSDistantTreeBlock *, BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::ReleaseWriteCtrl();
template void BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<BSTTuple<TESActorBase *, unsigned short>> BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTTuple<TESActorBase *, unsigned short>>);
template void BSTArray<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<BSTTuple<TESActorBase *, unsigned short>> BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<BSTTuple<TESActorBase *, unsigned short>>);
template void BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template struct Emit<void (TES::ParticleObjectCache::*)(TES::ParticleObjectCache *), &TES::ParticleObjectCache::SetNext>;
template bool BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTEventSource<LoadingStatusChanged::Event>::UnregisterSink(BSTEventSink<LoadingStatusChanged::Event> *);
template BSTArrayIterator<BSTEventSink<LoadingStatusChanged::Event> *> BSTArray<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTTuple<TESActorBase *, unsigned short>> BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<LoadingStatusChanged::Event> *> BSTArray<BSTEventSink<LoadingStatusChanged::Event> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTTuple<TESActorBase *, unsigned short>> BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator>::end();
