// The inline functions and templates of headers that the original's compiler wrote out for HUDCrosshair.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) HUDCrosshair;

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstvalueevent.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "game/interface/hud/hudcrosshair.h"
#include "game/interface/hud/hudevents.h"
#include "scaleform/render/render_types2d.h"

template unsigned int BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>::Add<HUDCrosshair::FXCrosshairBase *>(HUDCrosshair::FXCrosshairBase *);
template unsigned int BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>::Add<HUDCrosshair::FXCrosshairBase::FXCrosshairTicks *>(HUDCrosshair::FXCrosshairBase::FXCrosshairTicks *);
template void BSTArray<BSTEventSink<HUDRolloverIsCrime> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<HUDRolloverIsCrime> *const &>(unsigned int, unsigned int, BSTEventSink<HUDRolloverIsCrime> *const &);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *const &>(unsigned int, unsigned int, BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *const &);
template void BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>::ConstructItems<HUDCrosshair::FXCrosshairBase *>(unsigned int, unsigned int, HUDCrosshair::FXCrosshairBase *);
template void BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>::ConstructItems<HUDCrosshair::FXCrosshairBase::FXCrosshairTicks *>(unsigned int, unsigned int, HUDCrosshair::FXCrosshairBase::FXCrosshairTicks *);
template BSTGlobalEvent::EventSource<HUDRolloverIsCrime> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template unsigned int Find<BSTEventSink<HUDRolloverIsCrime> *, ArrayEqualFunctor<BSTEventSink<HUDRolloverIsCrime> *, BSTEventSink<HUDRolloverIsCrime> *>, BSTArrayHeapAllocator, BSTEventSink<HUDRolloverIsCrime> *>(BSTArray<BSTEventSink<HUDRolloverIsCrime> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDRolloverIsCrime> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<HUDRolloverIsCrime> *, BSTEventSink<HUDRolloverIsCrime> *> const &);
template unsigned int Find<BSTEventSink<HUDRolloverIsCrime> *, BSTArrayHeapAllocator, BSTEventSink<HUDRolloverIsCrime> *>(BSTArray<BSTEventSink<HUDRolloverIsCrime> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDRolloverIsCrime> *const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *, BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *, BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *> const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *const &);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>, BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>, BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template bool IsInArray<BSTEventSink<HUDRolloverIsCrime> *, ArrayEqualFunctor<BSTEventSink<HUDRolloverIsCrime> *, BSTEventSink<HUDRolloverIsCrime> *>, BSTArrayHeapAllocator, BSTEventSink<HUDRolloverIsCrime> *>(BSTArray<BSTEventSink<HUDRolloverIsCrime> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDRolloverIsCrime> *const &, ArrayEqualFunctor<BSTEventSink<HUDRolloverIsCrime> *, BSTEventSink<HUDRolloverIsCrime> *> const &);
template bool IsInArray<BSTEventSink<HUDRolloverIsCrime> *, BSTArrayHeapAllocator, BSTEventSink<HUDRolloverIsCrime> *>(BSTArray<BSTEventSink<HUDRolloverIsCrime> *, BSTArrayHeapAllocator> const &, BSTEventSink<HUDRolloverIsCrime> *const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *, BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *const &, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *, BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *> const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *const &);
template void BSTGlobalEvent::Notify<BSTValueRequestEvent<HUDRolloverIsCrime>>(BSTValueRequestEvent<HUDRolloverIsCrime> const &);
template void BSTGlobalEvent::RegisterSink<HUDRolloverIsCrime>(BSTEventSink<HUDRolloverIsCrime> *);
template void BSTGlobalEvent::UnregisterSink<HUDRolloverIsCrime>(BSTEventSink<HUDRolloverIsCrime> *);
template BSTArray<BSTEventSink<HUDRolloverIsCrime> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<HUDRolloverIsCrime> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *>::BSTArrayConstIterator(BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *const *);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *>::BSTArrayIterator(BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> **);
template BSTEventSink<HUDRolloverIsCrime>::BSTEventSink<HUDRolloverIsCrime>();
template BSTEventSource<HUDRolloverIsCrime>::BSTEventSource<HUDRolloverIsCrime>();
template BSTEventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>::BSTEventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>>>>::BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>>>>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>>>>::BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>>::BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>>::BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>>();
template BSTValueEventSink<HUDRolloverIsCrime>::BSTValueEventSink<HUDRolloverIsCrime>();
template BSTValueRequestEvent<HUDRolloverIsCrime>::BSTValueRequestEvent(BSTValueEventSink<HUDRolloverIsCrime> &);
template BSTGlobalEvent::EventSource<HUDRolloverIsCrime>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTValueEventSink<HUDRolloverIsCrime>::BSTEventValueData::BSTEventValueData(BSTValueEventSink<HUDRolloverIsCrime>::BSTEventValueData const &);
template BSTValueEventSink<HUDRolloverIsCrime>::BSTEventValueData::BSTEventValueData();
template BSTArray<BSTEventSink<HUDRolloverIsCrime> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<HUDRolloverIsCrime> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *>::~BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *>();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *>::~BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *>();
template BSTEventSink<HUDRolloverIsCrime>::~BSTEventSink<HUDRolloverIsCrime>();
template BSTEventSource<HUDRolloverIsCrime>::~BSTEventSource<HUDRolloverIsCrime>();
template BSTEventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>::~BSTEventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>>>>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>>::~BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>>::~BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>>();
template BSTValueEventSink<HUDRolloverIsCrime>::~BSTValueEventSink<HUDRolloverIsCrime>();
template BSTGlobalEvent::EventSource<HUDRolloverIsCrime>::~EventSource<HUDRolloverIsCrime>();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>::~EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>();
template BSTValueEventSink<HUDRolloverIsCrime>::BSTEventValueData::~BSTEventValueData();
template bool BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *> const &) const;
template BSTEventSink<HUDRolloverIsCrime> *const & BSTArray<BSTEventSink<HUDRolloverIsCrime> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *const & BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *& BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *> & BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<HUDRolloverIsCrime> *, BSTEventSink<HUDRolloverIsCrime> *>::operator()(BSTEventSink<HUDRolloverIsCrime> *const &, BSTEventSink<HUDRolloverIsCrime> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *, BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *>::operator()(BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *const &, BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *const &) const;
template unsigned int BSTArray<BSTEventSink<HUDRolloverIsCrime> *, BSTArrayHeapAllocator>::Add(BSTEventSink<HUDRolloverIsCrime> *const &);
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *const &);
template unsigned int BSTArray<BSTEventSink<HUDRolloverIsCrime> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<HUDRolloverIsCrime> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *, BSTArrayHeapAllocator>::Clear(bool);
template BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData BSTValueEventSink<PlayerCrosshairModeEvent>::CopyEventData() const;
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>>::Destroy(BSTGlobalEvent::EventSource<HUDRolloverIsCrime> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>>::Destroy(BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>> *);
template void BSTArray<BSTEventSink<HUDRolloverIsCrime> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>>>>::KillSDM();
template void BSTArray<BSTEventSink<HUDRolloverIsCrime> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>::Notify(BSTValueRequestEvent<HUDRolloverIsCrime> const &);
template void BSTValueEventSink<HUDRolloverIsCrime>::OnEventReceived(BSTOptional<bool> const &);
template BSEventNotifyControl BSTValueEventSink<HUDRolloverIsCrime>::ProcessEvent(HUDRolloverIsCrime const &, BSTEventSource<HUDRolloverIsCrime> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<HUDRolloverIsCrime>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>>::QBuffer();
template bool BSTValueEventSink<HUDRolloverIsCrime>::BSTEventValueData::QEventReceived() const;
template bool BSTValueEventSink<HUDRolloverIsCrime>::BSTEventValueData::QHasValue() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>>>>::QInitialized();
template BSTGlobalEvent::EventSource<HUDRolloverIsCrime> & BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>> & BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<HUDRolloverIsCrime> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>>>>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>>>>::QInstance();
template BSTGlobalEvent::EventSource<HUDRolloverIsCrime> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>>>>::QInstancePtr();
template bool const & BSTValueEventSink<HUDRolloverIsCrime>::BSTEventValueData::QValue() const;
template void BSTEventSource<HUDRolloverIsCrime>::RegisterSink(BSTEventSink<HUDRolloverIsCrime> *);
template void BSTArray<BSTEventSink<HUDRolloverIsCrime> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<HUDRolloverIsCrime>::UnregisterSink(BSTEventSink<HUDRolloverIsCrime> *);
template float Scaleform::Render::Rect<float>::X1() const;
template float Scaleform::Render::Rect<float>::X2() const;
template float Scaleform::Render::Rect<float>::Y1() const;
template float Scaleform::Render::Rect<float>::Y2() const;
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>> *, BSTArrayHeapAllocator>::end();
