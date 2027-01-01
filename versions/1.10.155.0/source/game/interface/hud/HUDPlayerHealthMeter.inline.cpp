// The inline functions and templates of headers that the original's compiler wrote out for HUDPlayerHealthMeter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstvalueevent.h"
#include "game/interface/hud/hudradiationmodel.h"

template void BSTArray<BSTEventSink<CurrentRadsPercentOfLethal> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<CurrentRadsPercentOfLethal> *const &>(unsigned int, unsigned int, BSTEventSink<CurrentRadsPercentOfLethal> *const &);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *const &>(unsigned int, unsigned int, BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *const &);
template BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template unsigned int Find<BSTEventSink<CurrentRadsPercentOfLethal> *, ArrayEqualFunctor<BSTEventSink<CurrentRadsPercentOfLethal> *, BSTEventSink<CurrentRadsPercentOfLethal> *>, BSTArrayHeapAllocator, BSTEventSink<CurrentRadsPercentOfLethal> *>(BSTArray<BSTEventSink<CurrentRadsPercentOfLethal> *, BSTArrayHeapAllocator> const &, BSTEventSink<CurrentRadsPercentOfLethal> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<CurrentRadsPercentOfLethal> *, BSTEventSink<CurrentRadsPercentOfLethal> *> const &);
template unsigned int Find<BSTEventSink<CurrentRadsPercentOfLethal> *, BSTArrayHeapAllocator, BSTEventSink<CurrentRadsPercentOfLethal> *>(BSTArray<BSTEventSink<CurrentRadsPercentOfLethal> *, BSTArrayHeapAllocator> const &, BSTEventSink<CurrentRadsPercentOfLethal> *const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *, BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *, BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *> const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *const &);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>, BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>, BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template bool IsInArray<BSTEventSink<CurrentRadsPercentOfLethal> *, ArrayEqualFunctor<BSTEventSink<CurrentRadsPercentOfLethal> *, BSTEventSink<CurrentRadsPercentOfLethal> *>, BSTArrayHeapAllocator, BSTEventSink<CurrentRadsPercentOfLethal> *>(BSTArray<BSTEventSink<CurrentRadsPercentOfLethal> *, BSTArrayHeapAllocator> const &, BSTEventSink<CurrentRadsPercentOfLethal> *const &, ArrayEqualFunctor<BSTEventSink<CurrentRadsPercentOfLethal> *, BSTEventSink<CurrentRadsPercentOfLethal> *> const &);
template bool IsInArray<BSTEventSink<CurrentRadsPercentOfLethal> *, BSTArrayHeapAllocator, BSTEventSink<CurrentRadsPercentOfLethal> *>(BSTArray<BSTEventSink<CurrentRadsPercentOfLethal> *, BSTArrayHeapAllocator> const &, BSTEventSink<CurrentRadsPercentOfLethal> *const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *, BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *const &, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *, BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *> const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *const &);
template void BSTGlobalEvent::Notify<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>(BSTValueRequestEvent<CurrentRadsPercentOfLethal> const &);
template void BSTGlobalEvent::RegisterSink<CurrentRadsPercentOfLethal>(BSTEventSink<CurrentRadsPercentOfLethal> *);
template void BSTGlobalEvent::UnregisterSink<CurrentRadsPercentOfLethal>(BSTEventSink<CurrentRadsPercentOfLethal> *);
template BSTArray<BSTEventSink<CurrentRadsPercentOfLethal> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<CurrentRadsPercentOfLethal> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *>::BSTArrayConstIterator(BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *const *);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *>::BSTArrayIterator(BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> **);
template BSTEventSink<CurrentRadsPercentOfLethal>::BSTEventSink<CurrentRadsPercentOfLethal>();
template BSTEventSource<CurrentRadsPercentOfLethal>::BSTEventSource<CurrentRadsPercentOfLethal>();
template BSTEventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>::BSTEventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>();
template BSTOptional<float>::BSTOptional(BSTOptional<float> const &);
template BSTSingletonSDM<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>>>>::BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>>>>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>>>>::BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>>::BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>>::BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>>();
template BSTValueEventSink<CurrentRadsPercentOfLethal>::BSTValueEventSink<CurrentRadsPercentOfLethal>();
template BSTValueRequestEvent<CurrentRadsPercentOfLethal>::BSTValueRequestEvent(BSTValueEventSink<CurrentRadsPercentOfLethal> &);
template BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTValueEventSink<CurrentRadsPercentOfLethal>::BSTEventValueData::BSTEventValueData(BSTValueEventSink<CurrentRadsPercentOfLethal>::BSTEventValueData const &);
template BSTValueEventSink<CurrentRadsPercentOfLethal>::BSTEventValueData::BSTEventValueData();
template BSTArray<BSTEventSink<CurrentRadsPercentOfLethal> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<CurrentRadsPercentOfLethal> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *>::~BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *>();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *>::~BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *>();
template BSTEventSink<CurrentRadsPercentOfLethal>::~BSTEventSink<CurrentRadsPercentOfLethal>();
template BSTEventSource<CurrentRadsPercentOfLethal>::~BSTEventSource<CurrentRadsPercentOfLethal>();
template BSTEventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>::~BSTEventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>>>>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>>::~BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>>::~BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>>();
template BSTValueEventSink<CurrentRadsPercentOfLethal>::~BSTValueEventSink<CurrentRadsPercentOfLethal>();
template BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>::~EventSource<CurrentRadsPercentOfLethal>();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>::~EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>();
template BSTValueEventSink<CurrentRadsPercentOfLethal>::BSTEventValueData::~BSTEventValueData();
template bool BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *> const &) const;
template BSTEventSink<CurrentRadsPercentOfLethal> *const & BSTArray<BSTEventSink<CurrentRadsPercentOfLethal> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *const & BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *& BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *> & BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<CurrentRadsPercentOfLethal> *, BSTEventSink<CurrentRadsPercentOfLethal> *>::operator()(BSTEventSink<CurrentRadsPercentOfLethal> *const &, BSTEventSink<CurrentRadsPercentOfLethal> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *, BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *>::operator()(BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *const &, BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *const &) const;
template unsigned int BSTArray<BSTEventSink<CurrentRadsPercentOfLethal> *, BSTArrayHeapAllocator>::Add(BSTEventSink<CurrentRadsPercentOfLethal> *const &);
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *const &);
template unsigned int BSTArray<BSTEventSink<CurrentRadsPercentOfLethal> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<CurrentRadsPercentOfLethal> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>>::Destroy(BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>>::Destroy(BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *);
template void BSTArray<BSTEventSink<CurrentRadsPercentOfLethal> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>>>>::KillSDM();
template void BSTArray<BSTEventSink<CurrentRadsPercentOfLethal> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>::Notify(BSTValueRequestEvent<CurrentRadsPercentOfLethal> const &);
template void BSTValueEventSink<CurrentRadsPercentOfLethal>::OnEventReceived(BSTOptional<float> const &);
template BSEventNotifyControl BSTValueEventSink<CurrentRadsPercentOfLethal>::ProcessEvent(CurrentRadsPercentOfLethal const &, BSTEventSource<CurrentRadsPercentOfLethal> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>>::QBuffer();
template bool BSTValueEventSink<CurrentRadsPercentOfLethal>::BSTEventValueData::QEventReceived() const;
template bool BSTValueEventSink<CurrentRadsPercentOfLethal>::BSTEventValueData::QHasValue() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>>>>::QInitialized();
template BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal> & BSTSingletonSDM<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> & BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>>>>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>>>>::QInstance();
template BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>>>>::QInstancePtr();
template float const & BSTValueEventSink<CurrentRadsPercentOfLethal>::BSTEventValueData::QValue() const;
template void BSTEventSource<CurrentRadsPercentOfLethal>::RegisterSink(BSTEventSink<CurrentRadsPercentOfLethal> *);
template void BSTArray<BSTEventSink<CurrentRadsPercentOfLethal> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<CurrentRadsPercentOfLethal>::UnregisterSink(BSTEventSink<CurrentRadsPercentOfLethal> *);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>> *, BSTArrayHeapAllocator>::end();
