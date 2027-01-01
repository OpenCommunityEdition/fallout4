// The inline functions and templates of headers that the original's compiler wrote out for HUDRadiationMeter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) HUDComponentBase;

#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstvalueevent.h"
#include "game/interface/hud/hudcomponentbase.h"
#include "game/interface/hud/hudradiationmodel.h"

template void BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<CurrentRadsDisplayMagnitude> *const &>(unsigned int, unsigned int, BSTEventSink<CurrentRadsDisplayMagnitude> *const &);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *const &>(unsigned int, unsigned int, BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *const &);
template BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template unsigned int Find<BSTEventSink<CurrentRadsDisplayMagnitude> *, ArrayEqualFunctor<BSTEventSink<CurrentRadsDisplayMagnitude> *, BSTEventSink<CurrentRadsDisplayMagnitude> *>, BSTArrayHeapAllocator, BSTEventSink<CurrentRadsDisplayMagnitude> *>(BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude> *, BSTArrayHeapAllocator> const &, BSTEventSink<CurrentRadsDisplayMagnitude> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<CurrentRadsDisplayMagnitude> *, BSTEventSink<CurrentRadsDisplayMagnitude> *> const &);
template unsigned int Find<BSTEventSink<CurrentRadsDisplayMagnitude> *, BSTArrayHeapAllocator, BSTEventSink<CurrentRadsDisplayMagnitude> *>(BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude> *, BSTArrayHeapAllocator> const &, BSTEventSink<CurrentRadsDisplayMagnitude> *const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *, BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *, BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *> const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *const &);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>, BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>, BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template bool IsInArray<BSTEventSink<CurrentRadsDisplayMagnitude> *, ArrayEqualFunctor<BSTEventSink<CurrentRadsDisplayMagnitude> *, BSTEventSink<CurrentRadsDisplayMagnitude> *>, BSTArrayHeapAllocator, BSTEventSink<CurrentRadsDisplayMagnitude> *>(BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude> *, BSTArrayHeapAllocator> const &, BSTEventSink<CurrentRadsDisplayMagnitude> *const &, ArrayEqualFunctor<BSTEventSink<CurrentRadsDisplayMagnitude> *, BSTEventSink<CurrentRadsDisplayMagnitude> *> const &);
template bool IsInArray<BSTEventSink<CurrentRadsDisplayMagnitude> *, BSTArrayHeapAllocator, BSTEventSink<CurrentRadsDisplayMagnitude> *>(BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude> *, BSTArrayHeapAllocator> const &, BSTEventSink<CurrentRadsDisplayMagnitude> *const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *, BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *const &, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *, BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *> const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *const &);
template void BSTGlobalEvent::Notify<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>(BSTValueRequestEvent<CurrentRadsDisplayMagnitude> const &);
template void BSTGlobalEvent::RegisterSink<CurrentRadsDisplayMagnitude>(BSTEventSink<CurrentRadsDisplayMagnitude> *);
template void BSTGlobalEvent::UnregisterSink<CurrentRadsDisplayMagnitude>(BSTEventSink<CurrentRadsDisplayMagnitude> *);
template BSStaticStringT<16>::BSStaticStringT<16>();
template BSStringT<char, 16, FixedLengthMemoryManagementPol>::BSStringT<char, 16, FixedLengthMemoryManagementPol>();
template BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *>::BSTArrayConstIterator(BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *const *);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *>::BSTArrayIterator(BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> **);
template BSTEventSink<CurrentRadsDisplayMagnitude>::BSTEventSink<CurrentRadsDisplayMagnitude>();
template BSTEventSource<CurrentRadsDisplayMagnitude>::BSTEventSource<CurrentRadsDisplayMagnitude>();
template BSTEventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>::BSTEventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>>>>::BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>>>>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>>>>::BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>>::BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>>::BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>>();
template BSTValueEventSink<CurrentRadsDisplayMagnitude>::BSTValueEventSink<CurrentRadsDisplayMagnitude>();
template BSTValueRequestEvent<CurrentRadsDisplayMagnitude>::BSTValueRequestEvent(BSTValueEventSink<CurrentRadsDisplayMagnitude> &);
template BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template FixedLengthMemoryManagementPol<char, 16>::FixedLengthMemoryManagementPol<char, 16>();
template BSTValueEventSink<CurrentRadsDisplayMagnitude>::BSTEventValueData::BSTEventValueData(BSTValueEventSink<CurrentRadsDisplayMagnitude>::BSTEventValueData const &);
template BSTValueEventSink<CurrentRadsDisplayMagnitude>::BSTEventValueData::BSTEventValueData();
template BSStringT<char, 16, FixedLengthMemoryManagementPol>::~BSStringT<char, 16, FixedLengthMemoryManagementPol>();
template BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *>::~BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *>();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *>::~BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *>();
template BSTEventSink<CurrentRadsDisplayMagnitude>::~BSTEventSink<CurrentRadsDisplayMagnitude>();
template BSTEventSource<CurrentRadsDisplayMagnitude>::~BSTEventSource<CurrentRadsDisplayMagnitude>();
template BSTEventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>::~BSTEventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>>>>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>>::~BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>>::~BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>>();
template BSTValueEventSink<CurrentRadsDisplayMagnitude>::~BSTValueEventSink<CurrentRadsDisplayMagnitude>();
template BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>::~EventSource<CurrentRadsDisplayMagnitude>();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>::~EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>();
template FixedLengthMemoryManagementPol<char, 16>::~FixedLengthMemoryManagementPol<char, 16>();
template BSTValueEventSink<CurrentRadsDisplayMagnitude>::BSTEventValueData::~BSTEventValueData();
template BSStaticStringT<16> & BSStaticStringT<16>::operator=(BSStaticStringT<16> const &);
template bool BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *> const &) const;
template BSTEventSink<CurrentRadsDisplayMagnitude> *const & BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *const & BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *& BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *> & BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<CurrentRadsDisplayMagnitude> *, BSTEventSink<CurrentRadsDisplayMagnitude> *>::operator()(BSTEventSink<CurrentRadsDisplayMagnitude> *const &, BSTEventSink<CurrentRadsDisplayMagnitude> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *, BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *>::operator()(BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *const &, BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *const &) const;
template unsigned int BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude> *, BSTArrayHeapAllocator>::Add(BSTEventSink<CurrentRadsDisplayMagnitude> *const &);
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *const &);
template unsigned int BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned __int64 FixedLengthMemoryManagementPol<char, 16>::Allocate(unsigned __int64, char *&);
template void BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSStringT<char, 16, FixedLengthMemoryManagementPol>::CopyFrom(unsigned __int64, char const *, unsigned __int64);
template void FixedLengthMemoryManagementPol<char, 16>::Deallocate(char *&);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>>::Destroy(BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>>::Destroy(BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *);
template void BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSStringT<char, 16, FixedLengthMemoryManagementPol>::Init();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>>>>::KillSDM();
template void BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>::Notify(BSTValueRequestEvent<CurrentRadsDisplayMagnitude> const &);
template void BSTValueEventSink<CurrentRadsDisplayMagnitude>::OnEventReceived(BSTOptional<float> const &);
template BSEventNotifyControl BSTValueEventSink<CurrentRadsDisplayMagnitude>::ProcessEvent(CurrentRadsDisplayMagnitude const &, BSTEventSource<CurrentRadsDisplayMagnitude> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>>::QBuffer();
template bool BSTValueEventSink<CurrentRadsDisplayMagnitude>::BSTEventValueData::QEventReceived() const;
template bool BSTValueEventSink<CurrentRadsDisplayMagnitude>::BSTEventValueData::QHasValue() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>>>>::QInitialized();
template BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude> & BSTSingletonSDM<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> & BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>>>>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>>>>::QInstance();
template BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>>>>::QInstancePtr();
template unsigned __int64 BSStringT<char, 16, FixedLengthMemoryManagementPol>::QMaxLength() const;
template char const * BSStringT<char, 16, FixedLengthMemoryManagementPol>::QString() const;
template float const & BSTValueEventSink<CurrentRadsDisplayMagnitude>::BSTEventValueData::QValue() const;
template void BSTEventSource<CurrentRadsDisplayMagnitude>::RegisterSink(BSTEventSink<CurrentRadsDisplayMagnitude> *);
template void BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template int BSStringT<char, 16, FixedLengthMemoryManagementPol>::SPrintF(char const *, ...);
template bool BSStringT<char, 16, FixedLengthMemoryManagementPol>::Set(char const *, unsigned __int64);
template void BSStringT<char, 16, FixedLengthMemoryManagementPol>::SetLength(unsigned __int64);
template void BSStringT<char, 16, FixedLengthMemoryManagementPol>::SetMaxLength(unsigned __int64);
template int BSStringT<char, 16, FixedLengthMemoryManagementPol>::StrCmp(char const *, bool) const;
template void BSTEventSource<CurrentRadsDisplayMagnitude>::UnregisterSink(BSTEventSink<CurrentRadsDisplayMagnitude> *);
template int BSStringT<char, 16, FixedLengthMemoryManagementPol>::VSPrintF(char const *, char *);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>> *, BSTArrayHeapAllocator>::end();
