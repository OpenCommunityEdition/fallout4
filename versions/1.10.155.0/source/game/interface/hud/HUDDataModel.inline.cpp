// The inline functions and templates of headers that the original's compiler wrote out for HUDDataModel.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) Main;

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstvalueevent.h"
#include "bsshader/uishaderfxinfo.h"
#include "game/gameenums.h"
#include "game/interface/menus/statsmenuutils.h"
#include "game/misc/main.h"
#include "gamebryo/corelibs/nimain/nicolor.h"

template void BSTArray<BSTEventSink<ColorUpdateEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<ColorUpdateEvent> *const &>(unsigned int, unsigned int, BSTEventSink<ColorUpdateEvent> *const &);
template BSTGlobalEvent::EventSource<ColorUpdateEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ColorUpdateEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template unsigned int Find<BSTEventSink<ColorUpdateEvent> *, ArrayEqualFunctor<BSTEventSink<ColorUpdateEvent> *, BSTEventSink<ColorUpdateEvent> *>, BSTArrayHeapAllocator, BSTEventSink<ColorUpdateEvent> *>(BSTArray<BSTEventSink<ColorUpdateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ColorUpdateEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<ColorUpdateEvent> *, BSTEventSink<ColorUpdateEvent> *> const &);
template unsigned int Find<BSTEventSink<ColorUpdateEvent> *, BSTArrayHeapAllocator, BSTEventSink<ColorUpdateEvent> *>(BSTArray<BSTEventSink<ColorUpdateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ColorUpdateEvent> *const &);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<ColorUpdateEvent>, BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ColorUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ColorUpdateEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template bool IsInArray<BSTEventSink<ColorUpdateEvent> *, ArrayEqualFunctor<BSTEventSink<ColorUpdateEvent> *, BSTEventSink<ColorUpdateEvent> *>, BSTArrayHeapAllocator, BSTEventSink<ColorUpdateEvent> *>(BSTArray<BSTEventSink<ColorUpdateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ColorUpdateEvent> *const &, ArrayEqualFunctor<BSTEventSink<ColorUpdateEvent> *, BSTEventSink<ColorUpdateEvent> *> const &);
template bool IsInArray<BSTEventSink<ColorUpdateEvent> *, BSTArrayHeapAllocator, BSTEventSink<ColorUpdateEvent> *>(BSTArray<BSTEventSink<ColorUpdateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ColorUpdateEvent> *const &);
template void BSTGlobalEvent::RegisterSink<ColorUpdateEvent>(BSTEventSink<ColorUpdateEvent> *);
template void BSTGlobalEvent::UnregisterSink<ColorUpdateEvent>(BSTEventSink<ColorUpdateEvent> *);
template BSTArray<BSTEventSink<ColorUpdateEvent> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<ColorUpdateEvent> *, BSTArrayHeapAllocator>();
template BSTEventSource<ColorUpdateEvent>::BSTEventSource<ColorUpdateEvent>();
template BSTOptional<float>::BSTOptional<float>();
template BSTOptional<nsStatsMenuUtils::ConditionBoyFunctor>::BSTOptional(nsStatsMenuUtils::ConditionBoyFunctor const &);
template BSTOptional<nsStatsMenuUtils::ConditionBoyFunctor>::BSTOptional<nsStatsMenuUtils::ConditionBoyFunctor>();
template BSTOptional<NiColorA>::BSTOptional(BSTOptional<NiColorA> const &);
template BSTOptional<NiColorA>::BSTOptional<NiColorA>();
template BSTOptional<SaveLoadMessageType>::BSTOptional<SaveLoadMessageType>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<ColorUpdateEvent>, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSTGlobalEvent::EventSource<ColorUpdateEvent>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ColorUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ColorUpdateEvent>>>>::BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ColorUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ColorUpdateEvent>>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ColorUpdateEvent>>::BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ColorUpdateEvent>>();
template BSTValueEvent<nsStatsMenuUtils::ConditionBoyFunctor>::BSTValueEvent(nsStatsMenuUtils::ConditionBoyFunctor const &);
template BSTValueEvent<nsStatsMenuUtils::ConditionBoyFunctor>::BSTValueEvent<nsStatsMenuUtils::ConditionBoyFunctor>();
template BSTGlobalEvent::EventSource<ColorUpdateEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTArray<BSTEventSink<ColorUpdateEvent> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<ColorUpdateEvent> *, BSTArrayHeapAllocator>();
template BSTEventSink<ColorUpdateEvent>::~BSTEventSink<ColorUpdateEvent>();
template BSTEventSource<ColorUpdateEvent>::~BSTEventSource<ColorUpdateEvent>();
template BSTOptional<float>::~BSTOptional<float>();
template BSTOptional<nsStatsMenuUtils::ConditionBoyFunctor>::~BSTOptional<nsStatsMenuUtils::ConditionBoyFunctor>();
template BSTOptional<NiColorA>::~BSTOptional<NiColorA>();
template BSTOptional<SaveLoadMessageType>::~BSTOptional<SaveLoadMessageType>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<ColorUpdateEvent>, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSTGlobalEvent::EventSource<ColorUpdateEvent>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ColorUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ColorUpdateEvent>>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ColorUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ColorUpdateEvent>>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ColorUpdateEvent>>::~BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ColorUpdateEvent>>();
template BSTGlobalEvent::EventSource<ColorUpdateEvent>::~EventSource<ColorUpdateEvent>();
template BSTOptional<float> & BSTOptional<float>::operator=(BSTOptional<float> const &);
template BSTOptional<NiColorA> & BSTOptional<NiColorA>::operator=(BSTOptional<NiColorA> const &);
template BSTEventSink<ColorUpdateEvent> *const & BSTArray<BSTEventSink<ColorUpdateEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<BSTEventSink<ColorUpdateEvent> *, BSTEventSink<ColorUpdateEvent> *>::operator()(BSTEventSink<ColorUpdateEvent> *const &, BSTEventSink<ColorUpdateEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<ColorUpdateEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<ColorUpdateEvent> *const &);
template unsigned int BSTArray<BSTEventSink<ColorUpdateEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<ColorUpdateEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTOptional<float>::ClearValue();
template void BSTOptional<nsStatsMenuUtils::ConditionBoyFunctor>::ClearValue();
template void BSTOptional<NiColorA>::ClearValue();
template void BSTOptional<SaveLoadMessageType>::ClearValue();
template void BSTOptional<float>::Create(float const &);
template void BSTOptional<nsStatsMenuUtils::ConditionBoyFunctor>::Create(nsStatsMenuUtils::ConditionBoyFunctor const &);
template void BSTOptional<NiColorA>::Create(NiColorA const &);
template void BSTOptional<SaveLoadMessageType>::Create(SaveLoadMessageType const &);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ColorUpdateEvent>>::Destroy(BSTGlobalEvent::EventSource<ColorUpdateEvent> *);
template void BSTArray<BSTEventSink<ColorUpdateEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTOptional<float>::DestructValue();
template void BSTOptional<nsStatsMenuUtils::ConditionBoyFunctor>::DestructValue();
template void BSTOptional<NiColorA>::DestructValue();
template void BSTOptional<SaveLoadMessageType>::DestructValue();
template bool BSTOptional<nsStatsMenuUtils::ConditionBoyFunctor>::IsEqualValue(nsStatsMenuUtils::ConditionBoyFunctor const &) const;
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<ColorUpdateEvent>, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ColorUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ColorUpdateEvent>>>>::KillSDM();
template void BSTArray<BSTEventSink<ColorUpdateEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTOptional<float>::OnCreated();
template void BSTOptional<nsStatsMenuUtils::ConditionBoyFunctor>::OnCreated();
template void BSTOptional<NiColorA>::OnCreated();
template void BSTOptional<SaveLoadMessageType>::OnCreated();
template void BSTOptional<float>::OnDestructed();
template void BSTOptional<nsStatsMenuUtils::ConditionBoyFunctor>::OnDestructed();
template void BSTOptional<NiColorA>::OnDestructed();
template void BSTOptional<SaveLoadMessageType>::OnDestructed();
template BSEventNotifyControl BSTGlobalEvent::EventSource<ColorUpdateEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template void * BSTOptional<float>::QBuffer();
template void const * BSTOptional<float>::QBuffer() const;
template void * BSTOptional<nsStatsMenuUtils::ConditionBoyFunctor>::QBuffer();
template void const * BSTOptional<nsStatsMenuUtils::ConditionBoyFunctor>::QBuffer() const;
template void * BSTOptional<NiColorA>::QBuffer();
template void const * BSTOptional<NiColorA>::QBuffer() const;
template void * BSTOptional<SaveLoadMessageType>::QBuffer();
template void const * BSTOptional<SaveLoadMessageType>::QBuffer() const;
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ColorUpdateEvent>>::QBuffer();
template BSTOptional<float> const & BSTValueEvent<float>::QEventValue() const;
template BSTOptional<NiColorA> const & BSTValueEvent<NiColorA>::QEventValue() const;
template BSTOptional<SaveLoadMessageType> const & BSTValueEvent<SaveLoadMessageType>::QEventValue() const;
template bool BSTOptional<float>::QHasValue() const;
template bool BSTOptional<nsStatsMenuUtils::ConditionBoyFunctor>::QHasValue() const;
template bool BSTOptional<NiColorA>::QHasValue() const;
template bool BSTOptional<SaveLoadMessageType>::QHasValue() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ColorUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ColorUpdateEvent>>>>::QInitialized();
template BSTGlobalEvent::EventSource<ColorUpdateEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<ColorUpdateEvent>, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<ColorUpdateEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ColorUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ColorUpdateEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<ColorUpdateEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ColorUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ColorUpdateEvent>>>>::QInstancePtr();
template float & BSTOptional<float>::QValue();
template float const & BSTOptional<float>::QValue() const;
template nsStatsMenuUtils::ConditionBoyFunctor & BSTOptional<nsStatsMenuUtils::ConditionBoyFunctor>::QValue();
template nsStatsMenuUtils::ConditionBoyFunctor const & BSTOptional<nsStatsMenuUtils::ConditionBoyFunctor>::QValue() const;
template NiColorA & BSTOptional<NiColorA>::QValue();
template NiColorA const & BSTOptional<NiColorA>::QValue() const;
template SaveLoadMessageType & BSTOptional<SaveLoadMessageType>::QValue();
template SaveLoadMessageType const & BSTOptional<SaveLoadMessageType>::QValue() const;
template void BSTArray<BSTEventSink<ColorUpdateEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTOptional<float>::SetValue(float const &);
template void BSTOptional<nsStatsMenuUtils::ConditionBoyFunctor>::SetValue(nsStatsMenuUtils::ConditionBoyFunctor const &);
template void BSTOptional<NiColorA>::SetValue(NiColorA const &);
template void BSTOptional<SaveLoadMessageType>::SetValue(SaveLoadMessageType const &);
template bool BSTOptional<nsStatsMenuUtils::ConditionBoyFunctor>::SetValueIfDifferent(nsStatsMenuUtils::ConditionBoyFunctor const &);
