// The inline functions and templates of headers that the original's compiler wrote out for HUDQuestNotifications.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CanDisplayNextHUDObjective;
class __declspec(dllexport) ObjectivesInWayOfXP;

#include <memory>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bstvalueevent.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/menus/hudtypes.h"

template unsigned int BSTArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>, BSTSmallArrayHeapAllocator<64>>::Add<BSGFxShaderFXTarget *>(BSGFxShaderFXTarget *);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *const &>(unsigned int, unsigned int, BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *const &);
template void BSTArray<BSTEventSink<ObjectivesInWayOfXP> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<ObjectivesInWayOfXP> *const &>(unsigned int, unsigned int, BSTEventSink<ObjectivesInWayOfXP> *const &);
template void BSTArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>, BSTSmallArrayHeapAllocator<64>>::ConstructItems<BSGFxShaderFXTarget *>(unsigned int, unsigned int, BSGFxShaderFXTarget *);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<ObjectivesInWayOfXP> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *, BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *, BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *> const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *const &);
template unsigned int Find<BSTEventSink<ObjectivesInWayOfXP> *, ArrayEqualFunctor<BSTEventSink<ObjectivesInWayOfXP> *, BSTEventSink<ObjectivesInWayOfXP> *>, BSTArrayHeapAllocator, BSTEventSink<ObjectivesInWayOfXP> *>(BSTArray<BSTEventSink<ObjectivesInWayOfXP> *, BSTArrayHeapAllocator> const &, BSTEventSink<ObjectivesInWayOfXP> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<ObjectivesInWayOfXP> *, BSTEventSink<ObjectivesInWayOfXP> *> const &);
template unsigned int Find<BSTEventSink<ObjectivesInWayOfXP> *, BSTArrayHeapAllocator, BSTEventSink<ObjectivesInWayOfXP> *>(BSTArray<BSTEventSink<ObjectivesInWayOfXP> *, BSTArrayHeapAllocator> const &, BSTEventSink<ObjectivesInWayOfXP> *const &);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *, BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *const &, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *, BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *> const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *const &);
template bool IsInArray<BSTEventSink<ObjectivesInWayOfXP> *, ArrayEqualFunctor<BSTEventSink<ObjectivesInWayOfXP> *, BSTEventSink<ObjectivesInWayOfXP> *>, BSTArrayHeapAllocator, BSTEventSink<ObjectivesInWayOfXP> *>(BSTArray<BSTEventSink<ObjectivesInWayOfXP> *, BSTArrayHeapAllocator> const &, BSTEventSink<ObjectivesInWayOfXP> *const &, ArrayEqualFunctor<BSTEventSink<ObjectivesInWayOfXP> *, BSTEventSink<ObjectivesInWayOfXP> *> const &);
template bool IsInArray<BSTEventSink<ObjectivesInWayOfXP> *, BSTArrayHeapAllocator, BSTEventSink<ObjectivesInWayOfXP> *>(BSTArray<BSTEventSink<ObjectivesInWayOfXP> *, BSTArrayHeapAllocator> const &, BSTEventSink<ObjectivesInWayOfXP> *const &);
template void BSTGlobalEvent::Notify<BSTValueRequestEvent<HUDNotificationDisplayEvent>>(BSTValueRequestEvent<HUDNotificationDisplayEvent> const &);
template void BSTGlobalEvent::Notify<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>(BSTValueRequestEvent<HUDObjectiveDisplayEvent> const &);
template void BSTGlobalEvent::Notify<BSTValueRequestEvent<ShowingExperienceEvent>>(BSTValueRequestEvent<ShowingExperienceEvent> const &);
template void BSTGlobalEvent::Notify<CanDisplayNextHUDObjective>(CanDisplayNextHUDObjective const &);
template void BSTGlobalEvent::Notify<ObjectivesInWayOfXP>(ObjectivesInWayOfXP const &);
template void BSTGlobalEvent::RegisterSink<BSTValueRequestEvent<CanDisplayNextHUDObjective>>(BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective>> *);
template void BSTGlobalEvent::RegisterSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>(BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *);
template void BSTGlobalEvent::RegisterSink<HUDNotificationDisplayEvent>(BSTEventSink<HUDNotificationDisplayEvent> *);
template void BSTGlobalEvent::RegisterSink<HUDObjectiveDisplayEvent>(BSTEventSink<HUDObjectiveDisplayEvent> *);
template void BSTGlobalEvent::RegisterSink<ShowingExperienceEvent>(BSTEventSink<ShowingExperienceEvent> *);
template void BSTGlobalEvent::UnregisterSink<BSTValueRequestEvent<CanDisplayNextHUDObjective>>(BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective>> *);
template void BSTGlobalEvent::UnregisterSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>(BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *);
template void BSTGlobalEvent::UnregisterSink<HUDNotificationDisplayEvent>(BSTEventSink<HUDNotificationDisplayEvent> *);
template void BSTGlobalEvent::UnregisterSink<HUDObjectiveDisplayEvent>(BSTEventSink<HUDObjectiveDisplayEvent> *);
template void BSTGlobalEvent::UnregisterSink<ShowingExperienceEvent>(BSTEventSink<ShowingExperienceEvent> *);
template BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<ObjectivesInWayOfXP> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>, BSTSmallArrayHeapAllocator<64>>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>> *>::BSTArrayConstIterator(BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>> *const *);
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>> *>::BSTArrayConstIterator(BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>> *const *);
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>> *>::BSTArrayConstIterator(BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>> *const *);
template BSTArrayConstIterator<BSTEventSink<CanDisplayNextHUDObjective> *>::BSTArrayConstIterator(BSTEventSink<CanDisplayNextHUDObjective> *const *);
template BSTArrayConstIterator<BSTEventSink<ObjectivesInWayOfXP> *>::BSTArrayConstIterator(BSTEventSink<ObjectivesInWayOfXP> *const *);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>> *>::BSTArrayIterator(BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>> **);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>> *>::BSTArrayIterator(BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>> **);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>> *>::BSTArrayIterator(BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>> **);
template BSTArrayIterator<BSTEventSink<CanDisplayNextHUDObjective> *>::BSTArrayIterator(BSTEventSink<CanDisplayNextHUDObjective> **);
template BSTArrayIterator<BSTEventSink<ObjectivesInWayOfXP> *>::BSTArrayIterator(BSTEventSink<ObjectivesInWayOfXP> **);
template BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective>>::BSTEventSink();
template BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>::BSTEventSink();
template BSTEventSink<HUDNotificationDisplayEvent>::BSTEventSink();
template BSTEventSink<HUDObjectiveDisplayEvent>::BSTEventSink();
template BSTEventSink<ShowingExperienceEvent>::BSTEventSink();
template BSTEventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>::BSTEventSource();
template BSTEventSource<ObjectivesInWayOfXP>::BSTEventSource();
template BSTOptional<HUDNotificationDisplayData>::BSTOptional(BSTOptional<HUDNotificationDisplayData> const &);
template BSTOptional<nsHUDTypes::ObjectiveData>::BSTOptional(BSTOptional<nsHUDTypes::ObjectiveData> const &);
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>>::BSTSingletonSDMOpStaticBuffer();
template BSTSmallArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>, 8>::BSTSmallArray();
template BSTValueEventSink<HUDNotificationDisplayEvent>::BSTValueEventSink();
template BSTValueEventSink<HUDObjectiveDisplayEvent>::BSTValueEventSink();
template BSTValueEventSink<ShowingExperienceEvent>::BSTValueEventSink();
template BSTValueEventSource<CanDisplayNextHUDObjective>::BSTValueEventSource(bool const &);
template BSTValueEventSource<ObjectivesInWayOfXP>::BSTValueEventSource(bool const &);
template BSTValueRequestEvent<HUDNotificationDisplayEvent>::BSTValueRequestEvent(BSTValueEventSink<HUDNotificationDisplayEvent> &);
template BSTValueRequestEvent<HUDObjectiveDisplayEvent>::BSTValueRequestEvent(BSTValueEventSink<HUDObjectiveDisplayEvent> &);
template BSTValueRequestEvent<ShowingExperienceEvent>::BSTValueRequestEvent(BSTValueEventSink<ShowingExperienceEvent> &);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTValueEventSink<HUDNotificationDisplayEvent>::BSTEventValueData::BSTEventValueData(BSTValueEventSink<HUDNotificationDisplayEvent>::BSTEventValueData const &);
template BSTValueEventSink<HUDNotificationDisplayEvent>::BSTEventValueData::BSTEventValueData();
template BSTValueEventSink<HUDObjectiveDisplayEvent>::BSTEventValueData::BSTEventValueData(BSTValueEventSink<HUDObjectiveDisplayEvent>::BSTEventValueData const &);
template BSTValueEventSink<HUDObjectiveDisplayEvent>::BSTEventValueData::BSTEventValueData();
template BSTValueEventSink<ShowingExperienceEvent>::BSTEventValueData::BSTEventValueData(BSTValueEventSink<ShowingExperienceEvent>::BSTEventValueData const &);
template BSTValueEventSink<ShowingExperienceEvent>::BSTEventValueData::BSTEventValueData();
template BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<ObjectivesInWayOfXP> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>, BSTSmallArrayHeapAllocator<64>>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<CanDisplayNextHUDObjective> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<ObjectivesInWayOfXP> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<CanDisplayNextHUDObjective> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<ObjectivesInWayOfXP> *>::~BSTArrayIterator();
template BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective>>::~BSTEventSink();
template BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>::~BSTEventSink();
template BSTEventSink<HUDNotificationDisplayEvent>::~BSTEventSink();
template BSTEventSink<HUDObjectiveDisplayEvent>::~BSTEventSink();
template BSTEventSink<ShowingExperienceEvent>::~BSTEventSink();
template BSTEventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>::~BSTEventSource();
template BSTEventSource<ObjectivesInWayOfXP>::~BSTEventSource();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>>::~BSTSingletonSDMOpStaticBuffer();
template BSTValueEventSink<HUDNotificationDisplayEvent>::~BSTValueEventSink();
template BSTValueEventSink<HUDObjectiveDisplayEvent>::~BSTValueEventSink();
template BSTValueEventSink<ShowingExperienceEvent>::~BSTValueEventSink();
template BSTValueEventSource<CanDisplayNextHUDObjective>::~BSTValueEventSource();
template BSTValueEventSource<ObjectivesInWayOfXP>::~BSTValueEventSource();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>::~EventSource();
template BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>::~EventSource();
template BSTValueEventSink<HUDNotificationDisplayEvent>::BSTEventValueData::~BSTEventValueData();
template BSTValueEventSink<HUDObjectiveDisplayEvent>::BSTEventValueData::~BSTEventValueData();
template BSTValueEventSink<ShowingExperienceEvent>::BSTEventValueData::~BSTEventValueData();
template BSTOptional<HUDNotificationDisplayData> & BSTOptional<HUDNotificationDisplayData>::operator=(BSTOptional<HUDNotificationDisplayData> const &);
template BSTOptional<nsHUDTypes::ObjectiveData> & BSTOptional<nsHUDTypes::ObjectiveData>::operator=(BSTOptional<nsHUDTypes::ObjectiveData> const &);
template bool BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<CanDisplayNextHUDObjective> *>::operator!=(BSTArrayConstIterator<BSTEventSink<CanDisplayNextHUDObjective> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<ObjectivesInWayOfXP> *>::operator!=(BSTArrayConstIterator<BSTEventSink<ObjectivesInWayOfXP> *> const &) const;
template BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *const & BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<ObjectivesInWayOfXP> *const & BSTArray<BSTEventSink<ObjectivesInWayOfXP> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>> *& BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>> *>::operator*() const;
template BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>> *& BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>> *>::operator*() const;
template BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>> *& BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>> *>::operator*() const;
template BSTEventSink<CanDisplayNextHUDObjective> *& BSTArrayIterator<BSTEventSink<CanDisplayNextHUDObjective> *>::operator*() const;
template BSTEventSink<ObjectivesInWayOfXP> *& BSTArrayIterator<BSTEventSink<ObjectivesInWayOfXP> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>> *> & BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>> *>::operator++();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>> *> & BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>> *>::operator++();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>> *> & BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>> *>::operator++();
template BSTArrayIterator<BSTEventSink<CanDisplayNextHUDObjective> *> & BSTArrayIterator<BSTEventSink<CanDisplayNextHUDObjective> *>::operator++();
template BSTArrayIterator<BSTEventSink<ObjectivesInWayOfXP> *> & BSTArrayIterator<BSTEventSink<ObjectivesInWayOfXP> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *, BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *>::operator()(BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *const &, BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<ObjectivesInWayOfXP> *, BSTEventSink<ObjectivesInWayOfXP> *>::operator()(BSTEventSink<ObjectivesInWayOfXP> *const &, BSTEventSink<ObjectivesInWayOfXP> *const &) const;
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *const &);
template unsigned int BSTArray<BSTEventSink<ObjectivesInWayOfXP> *, BSTArrayHeapAllocator>::Add(BSTEventSink<ObjectivesInWayOfXP> *const &);
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<ObjectivesInWayOfXP> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>, BSTSmallArrayHeapAllocator<64>>::AddUninitialized();
template void BSTValueEventSource<CanDisplayNextHUDObjective>::BroadcastEvent();
template void BSTValueEventSource<ObjectivesInWayOfXP>::BroadcastEvent();
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<ObjectivesInWayOfXP> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>, BSTSmallArrayHeapAllocator<64>>::Clear(bool);
template void BSTValueEventSource<CanDisplayNextHUDObjective>::ClearValue();
template void BSTValueEventSource<ObjectivesInWayOfXP>::ClearValue();
template BSTValueEventSink<HUDNotificationDisplayEvent>::BSTEventValueData BSTValueEventSink<HUDNotificationDisplayEvent>::CopyEventData(CopyEventDataAction);
template BSTValueEventSink<HUDObjectiveDisplayEvent>::BSTEventValueData BSTValueEventSink<HUDObjectiveDisplayEvent>::CopyEventData(CopyEventDataAction);
template BSTValueEventSink<ShowingExperienceEvent>::BSTEventValueData BSTValueEventSink<ShowingExperienceEvent>::CopyEventData(CopyEventDataAction);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>>::Destroy(BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>>::Destroy(BSTGlobalEvent::EventSource<ObjectivesInWayOfXP> *);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ObjectivesInWayOfXP> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>, BSTSmallArrayHeapAllocator<64>>::DestructItems(unsigned int, unsigned int);
template std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> & BSTArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>, BSTSmallArrayHeapAllocator<64>>::GetLast();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>>>>::KillSDM();
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ObjectivesInWayOfXP> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<BSTValueRequestEvent<HUDNotificationDisplayEvent>>::Notify(BSTValueRequestEvent<HUDNotificationDisplayEvent> const &);
template void BSTEventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>::Notify(BSTValueRequestEvent<HUDObjectiveDisplayEvent> const &);
template void BSTEventSource<BSTValueRequestEvent<ShowingExperienceEvent>>::Notify(BSTValueRequestEvent<ShowingExperienceEvent> const &);
template void BSTEventSource<CanDisplayNextHUDObjective>::Notify(CanDisplayNextHUDObjective const &);
template void BSTEventSource<ObjectivesInWayOfXP>::Notify(ObjectivesInWayOfXP const &);
template void BSTValueEventSink<HUDNotificationDisplayEvent>::OnEventReceived(BSTOptional<HUDNotificationDisplayData> const &);
template void BSTValueEventSink<HUDObjectiveDisplayEvent>::OnEventReceived(BSTOptional<nsHUDTypes::ObjectiveData> const &);
template void BSTValueEventSink<ShowingExperienceEvent>::OnEventReceived(BSTOptional<bool> const &);
template BSEventNotifyControl BSTValueEventSink<HUDNotificationDisplayEvent>::ProcessEvent(HUDNotificationDisplayEvent const &, BSTEventSource<HUDNotificationDisplayEvent> *);
template BSEventNotifyControl BSTValueEventSink<HUDObjectiveDisplayEvent>::ProcessEvent(HUDObjectiveDisplayEvent const &, BSTEventSource<HUDObjectiveDisplayEvent> *);
template BSEventNotifyControl BSTValueEventSink<ShowingExperienceEvent>::ProcessEvent(ShowingExperienceEvent const &, BSTEventSource<ShowingExperienceEvent> *);
template BSEventNotifyControl BSTValueEventSource<CanDisplayNextHUDObjective>::ProcessEvent(BSTValueRequestEvent<CanDisplayNextHUDObjective> const &, BSTEventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective>> *);
template BSEventNotifyControl BSTValueEventSource<ObjectivesInWayOfXP>::ProcessEvent(BSTValueRequestEvent<ObjectivesInWayOfXP> const &, BSTEventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template void const * BSTOptional<HUDNotificationDisplayData>::QBuffer() const;
template void const * BSTOptional<nsHUDTypes::ObjectiveData>::QBuffer() const;
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>>::QBuffer();
template bool BSTValueEventSink<HUDNotificationDisplayEvent>::BSTEventValueData::QEventReceived() const;
template bool BSTValueEventSink<HUDObjectiveDisplayEvent>::BSTEventValueData::QEventReceived() const;
template bool BSTValueEventSink<HUDQuestVaultBoySwfName>::BSTEventValueData::QEventReceived() const;
template bool BSTValueEventSink<ShowingExperienceEvent>::BSTEventValueData::QEventReceived() const;
template BSTOptional<HUDNotificationDisplayData> const & BSTValueEvent<HUDNotificationDisplayData>::QEventValue() const;
template BSTOptional<nsHUDTypes::ObjectiveData> const & BSTValueEvent<nsHUDTypes::ObjectiveData>::QEventValue() const;
template bool BSTValueEventSink<HUDNotificationDisplayEvent>::BSTEventValueData::QHasValue() const;
template bool BSTValueEventSink<HUDObjectiveDisplayEvent>::BSTEventValueData::QHasValue() const;
template bool BSTValueEventSink<ShowingExperienceEvent>::BSTEventValueData::QHasValue() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>>>>::QInitialized();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>> & BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<ObjectivesInWayOfXP> & BSTSingletonSDM<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>>>>::QInstance();
template BSTGlobalEvent::EventSource<ObjectivesInWayOfXP> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>>>>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<ObjectivesInWayOfXP> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>>>>::QInstancePtr();
template HUDNotificationDisplayData const & BSTOptional<HUDNotificationDisplayData>::QValue() const;
template nsHUDTypes::ObjectiveData const & BSTOptional<nsHUDTypes::ObjectiveData>::QValue() const;
template HUDNotificationDisplayData const & BSTValueEventSink<HUDNotificationDisplayEvent>::BSTEventValueData::QValue() const;
template nsHUDTypes::ObjectiveData const & BSTValueEventSink<HUDObjectiveDisplayEvent>::BSTEventValueData::QValue() const;
template BSFixedString const & BSTValueEventSink<HUDQuestVaultBoySwfName>::BSTEventValueData::QValue() const;
template bool const & BSTValueEventSink<ShowingExperienceEvent>::BSTEventValueData::QValue() const;
template void BSTEventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective>>::RegisterSink(BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective>> *);
template void BSTEventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>::RegisterSink(BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *);
template void BSTEventSource<HUDNotificationDisplayEvent>::RegisterSink(BSTEventSink<HUDNotificationDisplayEvent> *);
template void BSTEventSource<HUDObjectiveDisplayEvent>::RegisterSink(BSTEventSink<HUDObjectiveDisplayEvent> *);
template void BSTEventSource<ShowingExperienceEvent>::RegisterSink(BSTEventSink<ShowingExperienceEvent> *);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ObjectivesInWayOfXP> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTValueEventSource<CanDisplayNextHUDObjective>::SetValueIfDifferent(bool const &);
template bool BSTValueEventSource<ObjectivesInWayOfXP>::SetValueIfDifferent(bool const &);
template void BSTEventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective>>::UnregisterSink(BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDObjective>> *);
template void BSTEventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>::UnregisterSink(BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>> *);
template void BSTEventSource<HUDNotificationDisplayEvent>::UnregisterSink(BSTEventSink<HUDNotificationDisplayEvent> *);
template void BSTEventSource<HUDObjectiveDisplayEvent>::UnregisterSink(BSTEventSink<HUDObjectiveDisplayEvent> *);
template void BSTEventSource<ShowingExperienceEvent>::UnregisterSink(BSTEventSink<ShowingExperienceEvent> *);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<CanDisplayNextHUDObjective> *> BSTArray<BSTEventSink<CanDisplayNextHUDObjective> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<ObjectivesInWayOfXP> *> BSTArray<BSTEventSink<ObjectivesInWayOfXP> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<HUDNotificationDisplayEvent>> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<HUDObjectiveDisplayEvent>> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingExperienceEvent>> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<CanDisplayNextHUDObjective> *> BSTArray<BSTEventSink<CanDisplayNextHUDObjective> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<ObjectivesInWayOfXP> *> BSTArray<BSTEventSink<ObjectivesInWayOfXP> *, BSTArrayHeapAllocator>::end();
