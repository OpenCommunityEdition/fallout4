// The inline functions and templates of headers that the original's compiler wrote out for HUDActiveEffectsModel.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) PlayerActiveEffectIconsEvent;
class __declspec(dllexport) EffectItem;
struct __declspec(dllexport) PlayerActiveEffectData;
class __declspec(dllexport) ActiveEffect;
namespace nsUIDebug { class __declspec(dllexport) UIDebugLogger_NoOp; }

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bstvalueevent.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmenu/uidebug.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/playercharacter.h"
#include "game/interface/hud/hudactiveeffectsmodel.h"
#include "game/interface/hud/hudevents.h"
#include "game/magic/activeeffect.h"
#include "game/magic/magictarget.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/alchemyitem.h"
#include "shared/magic/effectitem.h"
#ifdef BETAVERSION
#include "bscore/bsstring.h"
#include "bscore/bstobjectarena.h"
#endif

template bool BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>::operator==<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template int BSLimit<int>(int, int, int);
template void BSTArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<EndLoadGameEvent> *const &>(unsigned int, unsigned int, BSTEventSink<EndLoadGameEvent> *const &);
template void BSTArray<ActiveEffectIcon, BSScrapArrayAllocator>::ConstructItems<ActiveEffectIcon const &>(unsigned int, unsigned int, ActiveEffectIcon const &);
template void BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024>>::ConstructItems<PlayerActiveEffectData const &>(unsigned int, unsigned int, PlayerActiveEffectData const &);
template BSTGlobalEvent::EventSource<EndLoadGameEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<EndLoadGameEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template unsigned int Find<BSTEventSink<EndLoadGameEvent> *, ArrayEqualFunctor<BSTEventSink<EndLoadGameEvent> *, BSTEventSink<EndLoadGameEvent> *>, BSTArrayHeapAllocator, BSTEventSink<EndLoadGameEvent> *>(BSTArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<EndLoadGameEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<EndLoadGameEvent> *, BSTEventSink<EndLoadGameEvent> *> const &);
template unsigned int Find<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator, BSTEventSink<EndLoadGameEvent> *>(BSTArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<EndLoadGameEvent> *const &);
template AlchemyItem * GetFormAsTypeChecked<AlchemyItem>(TESForm *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<EndLoadGameEvent>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<EndLoadGameEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<EndLoadGameEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template bool IsInArray<BSTEventSink<EndLoadGameEvent> *, ArrayEqualFunctor<BSTEventSink<EndLoadGameEvent> *, BSTEventSink<EndLoadGameEvent> *>, BSTArrayHeapAllocator, BSTEventSink<EndLoadGameEvent> *>(BSTArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<EndLoadGameEvent> *const &, ArrayEqualFunctor<BSTEventSink<EndLoadGameEvent> *, BSTEventSink<EndLoadGameEvent> *> const &);
template bool IsInArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator, BSTEventSink<EndLoadGameEvent> *>(BSTArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<EndLoadGameEvent> *const &);
template void BSTGlobalEvent::Notify<PlayerActiveEffectIconsEvent>(PlayerActiveEffectIconsEvent const &);
template void BSTGlobalEvent::RegisterSink<EndLoadGameEvent>(BSTEventSink<EndLoadGameEvent> *);
template void BSTGlobalEvent::RegisterSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>(BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *);
template void BSTGlobalEvent::UnregisterSink<EndLoadGameEvent>(BSTEventSink<EndLoadGameEvent> *);
template void BSTGlobalEvent::UnregisterSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>(BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *);
template BSTArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024>>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<PlayerActiveEffectIconsEvent> *>::BSTArrayConstIterator(BSTEventSink<PlayerActiveEffectIconsEvent> *const *);
template BSTArrayConstIterator<PlayerActiveEffectData>::BSTArrayConstIterator(PlayerActiveEffectData const *);
template BSTArrayConstIterator<PlayerActiveEffectData>::BSTArrayConstIterator(BSTArrayConstIterator<PlayerActiveEffectData> const &);
template BSTArrayIterator<BSTEventSink<PlayerActiveEffectIconsEvent> *>::BSTArrayIterator(BSTEventSink<PlayerActiveEffectIconsEvent> **);
template BSTArrayIterator<PlayerActiveEffectData>::BSTArrayIterator(PlayerActiveEffectData *);
template BSTArrayIterator<PlayerActiveEffectData>::BSTArrayIterator(BSTArrayIterator<PlayerActiveEffectData> const &);
template BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>::BSTEventSink();
template BSTEventSource<EndLoadGameEvent>::BSTEventSource();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<EndLoadGameEvent>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<EndLoadGameEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<EndLoadGameEvent>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<EndLoadGameEvent>>::BSTSingletonSDMOpStaticBuffer();
template BSTSmallArray<PlayerActiveEffectData, 64>::BSTSmallArray();
template BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTValueEvent<PlayerActiveEffectIcons>::BSTValueEvent();
template BSTValueEventSource<PlayerActiveEffectIconsEvent>::BSTValueEventSource();
template BSTGlobalEvent::EventSource<EndLoadGameEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024>>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<PlayerActiveEffectIconsEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<PlayerActiveEffectData>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<PlayerActiveEffectIconsEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<PlayerActiveEffectData>::~BSTArrayIterator();
template BSTEventSink<EndLoadGameEvent>::~BSTEventSink();
template BSTEventSink<PlayerActiveEffectChanged::Event>::~BSTEventSink();
template BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>::~BSTEventSink();
template BSTEventSource<EndLoadGameEvent>::~BSTEventSource();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<EndLoadGameEvent>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<EndLoadGameEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<EndLoadGameEvent>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<EndLoadGameEvent>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTValueEvent<PlayerActiveEffectIcons>::~BSTValueEvent();
template BSTValueEventSource<PlayerActiveEffectIconsEvent>::~BSTValueEventSource();
template BSTGlobalEvent::EventSource<EndLoadGameEvent>::~EventSource();
template BSTArrayIterator<PlayerActiveEffectData> const & BSTArrayIterator<PlayerActiveEffectData>::operator=(BSTArrayIterator<PlayerActiveEffectData> const &);
template bool BSTArrayConstIterator<BSTEventSink<PlayerActiveEffectIconsEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<PlayerActiveEffectIconsEvent> *> const &) const;
template bool BSTArrayConstIterator<PlayerActiveEffectData>::operator!=(BSTArrayConstIterator<PlayerActiveEffectData> const &) const;
template BSTEventSink<EndLoadGameEvent> *const & BSTArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template PlayerActiveEffectData const & BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024>>::operator[](unsigned int) const;
template BSTEventSink<PlayerActiveEffectIconsEvent> *& BSTArrayIterator<BSTEventSink<PlayerActiveEffectIconsEvent> *>::operator*() const;
template PlayerActiveEffectData & BSTArrayIterator<PlayerActiveEffectData>::operator*() const;
template BSTArrayIterator<BSTEventSink<PlayerActiveEffectIconsEvent> *> & BSTArrayIterator<BSTEventSink<PlayerActiveEffectIconsEvent> *>::operator++();
template BSTArrayIterator<PlayerActiveEffectData> & BSTArrayIterator<PlayerActiveEffectData>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<EndLoadGameEvent> *, BSTEventSink<EndLoadGameEvent> *>::operator()(BSTEventSink<EndLoadGameEvent> *const &, BSTEventSink<EndLoadGameEvent> *const &) const;
template ActiveEffect * BSTSmartPointerIntrusiveRefCount<ActiveEffect>::Acquire(ActiveEffect *);
template unsigned int BSTArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<EndLoadGameEvent> *const &);
template unsigned int BSTArray<ActiveEffectIcon, BSScrapArrayAllocator>::Add(ActiveEffectIcon const &);
template unsigned int BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024>>::Add(PlayerActiveEffectData const &);
template unsigned int BSTArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<ActiveEffectIcon, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024>>::AddUninitialized();
template void BSTArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024>>::Clear(bool);
template void BSTValueEventSource<PlayerActiveEffectIconsEvent>::ClearValue();
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<EndLoadGameEvent>>::Destroy(BSTGlobalEvent::EventSource<EndLoadGameEvent> *);
template void BSTArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024>>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024>>::GetIndex(BSTArrayIterator<PlayerActiveEffectData>);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<EndLoadGameEvent>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<EndLoadGameEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<EndLoadGameEvent>>>>::KillSDM();
template void BSTArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024>>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<PlayerActiveEffectIconsEvent>::Notify(PlayerActiveEffectIconsEvent const &);
template BSEventNotifyControl BSTGlobalEvent::EventSource<EndLoadGameEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<EndLoadGameEvent>>::QBuffer();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<EndLoadGameEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<EndLoadGameEvent>>>>::QInitialized();
template BSTGlobalEvent::EventSource<EndLoadGameEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<EndLoadGameEvent>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<EndLoadGameEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<EndLoadGameEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<EndLoadGameEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<EndLoadGameEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<EndLoadGameEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<EndLoadGameEvent>>>>::QInstancePtr();
template void BSTEventSource<EndLoadGameEvent>::RegisterSink(BSTEventSink<EndLoadGameEvent> *);
template void BSTEventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>::RegisterSink(BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *);
template void BSTSmartPointerIntrusiveRefCount<ActiveEffect>::Release(ActiveEffect *);
template void BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024>>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<PlayerActiveEffectData> BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024>>::RemoveAt(BSTArrayIterator<PlayerActiveEffectData>);
template void BSTArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<PlayerActiveEffectData> BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024>>::RemoveFast(BSTArrayIterator<PlayerActiveEffectData>);
template void BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024>>::RemoveFast(unsigned int, unsigned int);
template bool BSTValueEventSource<PlayerActiveEffectIconsEvent>::SetValueIfDifferent(PlayerActiveEffectIcons const &);
template void BSTEventSource<EndLoadGameEvent>::UnregisterSink(BSTEventSink<EndLoadGameEvent> *);
template void BSTEventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>::UnregisterSink(BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *);
template BSTArrayIterator<BSTEventSink<PlayerActiveEffectIconsEvent> *> BSTArray<BSTEventSink<PlayerActiveEffectIconsEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<PlayerActiveEffectData> BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024>>::begin();
template BSTArrayIterator<BSTEventSink<PlayerActiveEffectIconsEvent> *> BSTArray<BSTEventSink<PlayerActiveEffectIconsEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<PlayerActiveEffectData> BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024>>::end();

#ifdef BETAVERSION
template nsUIDebug::DebugStringMaker<PlayerActiveEffectData> nsUIDebug::ConstructDebugStringMaker<PlayerActiveEffectData>(PlayerActiveEffectData const &);
template unsigned int Find<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024>, PlayerActiveEffectData>(BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024>> const &, PlayerActiveEffectData const &);
template void BSTGlobalEvent::Notify<nsUIDebug::OverlayEventT<HUDActiveEffectsOverlay>>(nsUIDebug::OverlayEventT<HUDActiveEffectsOverlay> const &);
template BSStaticStringT<384>::BSStaticStringT(BSStaticStringT<384> const &);
template BSStringT<char, 384, ::FixedLengthMemoryManagementPol>::BSStringT(BSStringT<char, 384, ::FixedLengthMemoryManagementPol> const &);
template BSTArrayConstIterator<BSTEventSink<nsUIDebug::OverlayEventT<HUDActiveEffectsOverlay>> *>::BSTArrayConstIterator(BSTEventSink<nsUIDebug::OverlayEventT<HUDActiveEffectsOverlay>> *const *);
template BSTArrayIterator<BSTEventSink<nsUIDebug::OverlayEventT<HUDActiveEffectsOverlay>> *>::BSTArrayIterator(BSTEventSink<nsUIDebug::OverlayEventT<HUDActiveEffectsOverlay>> **);
template nsUIDebug::DebugStringMaker<PlayerActiveEffectData>::DebugStringMaker(PlayerActiveEffectData const &);
template nsUIDebug::OverlayEventT<HUDActiveEffectsOverlay>::OverlayEventT(BSTObjectArena<BSStaticStringT<384>, BSTObjectArenaHeapAlloc, 64> const &);
template nsUIDebug::UIDebugLoggerT<nsUIDebug::OverlayEventT<HUDActiveEffectsOverlay>>::UIDebugLoggerT();
template BSTArrayConstIterator<BSTEventSink<nsUIDebug::OverlayEventT<HUDActiveEffectsOverlay>> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<nsUIDebug::OverlayEventT<HUDActiveEffectsOverlay>> *>::~BSTArrayIterator();
template nsUIDebug::DebugStringMaker<PlayerActiveEffectData>::~DebugStringMaker();
template nsUIDebug::UIDebugLoggerT<nsUIDebug::OverlayEventT<HUDActiveEffectsOverlay>>::~UIDebugLoggerT();
template bool BSTArrayConstIterator<BSTEventSink<nsUIDebug::OverlayEventT<HUDActiveEffectsOverlay>> *>::operator!=(BSTArrayConstIterator<BSTEventSink<nsUIDebug::OverlayEventT<HUDActiveEffectsOverlay>> *> const &) const;
template BSTEventSink<nsUIDebug::OverlayEventT<HUDActiveEffectsOverlay>> *& BSTArrayIterator<BSTEventSink<nsUIDebug::OverlayEventT<HUDActiveEffectsOverlay>> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<nsUIDebug::OverlayEventT<HUDActiveEffectsOverlay>> *> & BSTArrayIterator<BSTEventSink<nsUIDebug::OverlayEventT<HUDActiveEffectsOverlay>> *>::operator++();
template unsigned int BSTObjectArena<BSStaticStringT<384>, BSTObjectArenaHeapAlloc, 64>::Add(BSStaticStringT<384> const &);
template void nsUIDebug::UIDebugLoggerT<nsUIDebug::OverlayEventT<HUDActiveEffectsOverlay>>::ClearLogStrings();
template void BSTEventSource<nsUIDebug::OverlayEventT<HUDActiveEffectsOverlay>>::Notify(nsUIDebug::OverlayEventT<HUDActiveEffectsOverlay> const &);
template void nsUIDebug::UIDebugLoggerT<nsUIDebug::OverlayEventT<HUDActiveEffectsOverlay>>::SendDebugLogEvent();
template BSTArrayIterator<BSTEventSink<nsUIDebug::OverlayEventT<HUDActiveEffectsOverlay>> *> BSTArray<BSTEventSink<nsUIDebug::OverlayEventT<HUDActiveEffectsOverlay>> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<nsUIDebug::OverlayEventT<HUDActiveEffectsOverlay>> *> BSTArray<BSTEventSink<nsUIDebug::OverlayEventT<HUDActiveEffectsOverlay>> *, BSTArrayHeapAllocator>::end();
#endif
