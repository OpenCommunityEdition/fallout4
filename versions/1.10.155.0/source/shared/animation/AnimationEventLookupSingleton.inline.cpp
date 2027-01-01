// The inline functions and templates of headers that the original's compiler wrote out for AnimationEventLookupSingleton.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSResource { struct __declspec(dllexport) FileID; }
namespace BSResource { struct __declspec(dllexport) ID; }
namespace BSResource { class __declspec(dllexport) StreamBase; }
class __declspec(dllexport) BSTSmallArrayHeapAllocatorCore;

#include "bsanimation/bsanimationloadorderevent.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcestreambase.h"
#include "bssystem/bsfixedstring.h"
#include "shared/animation/animationeventlookupsingleton.h"
#ifdef BETAVERSION
#include <windows.h>
#endif

template unsigned int BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::Add<char *>(char *);
template void BSSwap<unsigned int>(unsigned int &, unsigned int &);
template void BSSwap<void *>(void *&, void *&);
template void BSTArray<BSTEventSink<AnimationDataCleanupEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<AnimationDataCleanupEvent> *const &>(unsigned int, unsigned int, BSTEventSink<AnimationDataCleanupEvent> *const &);
template void BSTArray<BSTEventSink<AnimationDataSetupEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<AnimationDataSetupEvent> *const &>(unsigned int, unsigned int, BSTEventSink<AnimationDataSetupEvent> *const &);
template void BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *const &>(unsigned int, unsigned int, BSTEventSink<BSTGlobalEvent::KillSDMEvent> *const &);
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::ConstructItems<BSFixedString const &>(unsigned int, unsigned int, BSFixedString const &);
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::ConstructItems<char *>(unsigned int, unsigned int, char *);
template BSTGlobalEvent::EventSource<AnimationDataCleanupEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<AnimationDataSetupEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template unsigned int Find<BSTEventSink<AnimationDataCleanupEvent> *, ArrayEqualFunctor<BSTEventSink<AnimationDataCleanupEvent> *, BSTEventSink<AnimationDataCleanupEvent> *>, BSTArrayHeapAllocator, BSTEventSink<AnimationDataCleanupEvent> *>(BSTArray<BSTEventSink<AnimationDataCleanupEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<AnimationDataCleanupEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<AnimationDataCleanupEvent> *, BSTEventSink<AnimationDataCleanupEvent> *> const &);
template unsigned int Find<BSTEventSink<AnimationDataCleanupEvent> *, BSTArrayHeapAllocator, BSTEventSink<AnimationDataCleanupEvent> *>(BSTArray<BSTEventSink<AnimationDataCleanupEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<AnimationDataCleanupEvent> *const &);
template unsigned int Find<BSTEventSink<AnimationDataSetupEvent> *, ArrayEqualFunctor<BSTEventSink<AnimationDataSetupEvent> *, BSTEventSink<AnimationDataSetupEvent> *>, BSTArrayHeapAllocator, BSTEventSink<AnimationDataSetupEvent> *>(BSTArray<BSTEventSink<AnimationDataSetupEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<AnimationDataSetupEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<AnimationDataSetupEvent> *, BSTEventSink<AnimationDataSetupEvent> *> const &);
template unsigned int Find<BSTEventSink<AnimationDataSetupEvent> *, BSTArrayHeapAllocator, BSTEventSink<AnimationDataSetupEvent> *>(BSTArray<BSTEventSink<AnimationDataSetupEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<AnimationDataSetupEvent> *const &);
template unsigned int Find<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *, ArrayEqualFunctor<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *, BSTEventSink<BSTGlobalEvent::KillSDMEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSTGlobalEvent::KillSDMEvent> *>(BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTGlobalEvent::KillSDMEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *, BSTEventSink<BSTGlobalEvent::KillSDMEvent> *> const &);
template unsigned int Find<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSTGlobalEvent::KillSDMEvent> *>(BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTGlobalEvent::KillSDMEvent> *const &);
template unsigned int Find<ImportantEventData, bool (ImportantEventData const &, BSFixedString const &), BSTArrayHeapAllocator, BSFixedString>(BSTArray<ImportantEventData, BSTArrayHeapAllocator> const &, BSFixedString const &, unsigned int, bool (&)(ImportantEventData const &, BSFixedString const &));
template unsigned int Find<BSFixedString, ArrayEqualFunctor<BSFixedString, BSFixedString>, BSTSmallArrayHeapAllocator<8>, BSFixedString>(BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>> const &, BSFixedString const &, unsigned int, ArrayEqualFunctor<BSFixedString, BSFixedString> const &);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>, BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>, BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template bool IsInArray<BSTEventSink<AnimationDataCleanupEvent> *, ArrayEqualFunctor<BSTEventSink<AnimationDataCleanupEvent> *, BSTEventSink<AnimationDataCleanupEvent> *>, BSTArrayHeapAllocator, BSTEventSink<AnimationDataCleanupEvent> *>(BSTArray<BSTEventSink<AnimationDataCleanupEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<AnimationDataCleanupEvent> *const &, ArrayEqualFunctor<BSTEventSink<AnimationDataCleanupEvent> *, BSTEventSink<AnimationDataCleanupEvent> *> const &);
template bool IsInArray<BSTEventSink<AnimationDataCleanupEvent> *, BSTArrayHeapAllocator, BSTEventSink<AnimationDataCleanupEvent> *>(BSTArray<BSTEventSink<AnimationDataCleanupEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<AnimationDataCleanupEvent> *const &);
template bool IsInArray<BSTEventSink<AnimationDataSetupEvent> *, ArrayEqualFunctor<BSTEventSink<AnimationDataSetupEvent> *, BSTEventSink<AnimationDataSetupEvent> *>, BSTArrayHeapAllocator, BSTEventSink<AnimationDataSetupEvent> *>(BSTArray<BSTEventSink<AnimationDataSetupEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<AnimationDataSetupEvent> *const &, ArrayEqualFunctor<BSTEventSink<AnimationDataSetupEvent> *, BSTEventSink<AnimationDataSetupEvent> *> const &);
template bool IsInArray<BSTEventSink<AnimationDataSetupEvent> *, BSTArrayHeapAllocator, BSTEventSink<AnimationDataSetupEvent> *>(BSTArray<BSTEventSink<AnimationDataSetupEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<AnimationDataSetupEvent> *const &);
template bool IsInArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *, ArrayEqualFunctor<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *, BSTEventSink<BSTGlobalEvent::KillSDMEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSTGlobalEvent::KillSDMEvent> *>(BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTGlobalEvent::KillSDMEvent> *const &, ArrayEqualFunctor<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *, BSTEventSink<BSTGlobalEvent::KillSDMEvent> *> const &);
template bool IsInArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSTGlobalEvent::KillSDMEvent> *>(BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTGlobalEvent::KillSDMEvent> *const &);
template bool IsInArray<BSFixedString, ArrayEqualFunctor<BSFixedString, BSFixedString>, BSTSmallArrayHeapAllocator<8>, BSFixedString>(BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>> const &, BSFixedString const &, ArrayEqualFunctor<BSFixedString, BSFixedString> const &);
template bool IsInArray<BSFixedString, BSTSmallArrayHeapAllocator<8>, BSFixedString>(BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>> const &, BSFixedString const &);
template void BSTGlobalEvent::RegisterSink<AnimationDataCleanupEvent>(BSTEventSink<AnimationDataCleanupEvent> *);
template void BSTGlobalEvent::RegisterSink<AnimationDataSetupEvent>(BSTEventSink<AnimationDataSetupEvent> *);
template void BSTGlobalEvent::UnregisterSink<AnimationDataCleanupEvent>(BSTEventSink<AnimationDataCleanupEvent> *);
template void BSTGlobalEvent::UnregisterSink<AnimationDataSetupEvent>(BSTEventSink<AnimationDataSetupEvent> *);
template unsigned int && std::move<unsigned int &>(unsigned int &);
template void *&& std::move<void *&>(void *&);
template BSFixedString && std::move<BSFixedString &>(BSFixedString &);
template BSTArray<BSTEventSink<AnimationDataCleanupEvent> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<AnimationDataCleanupEvent> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<AnimationDataSetupEvent> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<AnimationDataSetupEvent> *, BSTArrayHeapAllocator>();
template BSTArray<ImportantEventData, BSTArrayHeapAllocator>::BSTArray<ImportantEventData, BSTArrayHeapAllocator>();
template BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::BSTArray(BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>> const &);
template BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<8> *);
template BSTArrayConstIterator<ImportantEventData>::BSTArrayConstIterator(ImportantEventData const *);
template BSTArrayConstIterator<BSFixedString>::BSTArrayConstIterator(BSFixedString const *);
template BSTArrayIterator<ImportantEventData>::BSTArrayIterator(ImportantEventData *);
template BSTEventSink<BSTGlobalEvent::KillSDMEvent>::BSTEventSink<BSTGlobalEvent::KillSDMEvent>();
template BSTEventSource<AnimationDataCleanupEvent>::BSTEventSource<AnimationDataCleanupEvent>();
template BSTEventSource<AnimationDataSetupEvent>::BSTEventSource<AnimationDataSetupEvent>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>>>>::BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>>>>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>>>>::BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>>::BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>>::BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>>();
template BSTSmallArray<BSFixedString, 1>::BSTSmallArray(BSTSmallArray<BSFixedString, 1> const &);
template BSTSmallArray<BSFixedString, 1>::BSTSmallArray<BSFixedString, 1>();
template BSTSmallArrayHeapAllocator<8>::BSTSmallArrayHeapAllocator<8>();
template BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<AnimationDataSetupEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTArray<BSTEventSink<AnimationDataCleanupEvent> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<AnimationDataCleanupEvent> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<AnimationDataSetupEvent> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<AnimationDataSetupEvent> *, BSTArrayHeapAllocator>();
template BSTArray<ImportantEventData, BSTArrayHeapAllocator>::~BSTArray<ImportantEventData, BSTArrayHeapAllocator>();
template BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::~BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>>::~BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>>();
template BSTArrayConstIterator<ImportantEventData>::~BSTArrayConstIterator<ImportantEventData>();
template BSTArrayConstIterator<BSFixedString>::~BSTArrayConstIterator<BSFixedString>();
template BSTArrayIterator<ImportantEventData>::~BSTArrayIterator<ImportantEventData>();
template BSTEventSink<AnimationDataCleanupEvent>::~BSTEventSink<AnimationDataCleanupEvent>();
template BSTEventSink<AnimationDataSetupEvent>::~BSTEventSink<AnimationDataSetupEvent>();
template BSTEventSink<BSTGlobalEvent::KillSDMEvent>::~BSTEventSink<BSTGlobalEvent::KillSDMEvent>();
template BSTEventSource<AnimationDataCleanupEvent>::~BSTEventSource<AnimationDataCleanupEvent>();
template BSTEventSource<AnimationDataSetupEvent>::~BSTEventSource<AnimationDataSetupEvent>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>>>>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>>::~BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>>::~BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>>();
template BSTSmallArray<BSFixedString, 1>::~BSTSmallArray<BSFixedString, 1>();
template BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>::~EventSource<AnimationDataCleanupEvent>();
template BSTGlobalEvent::EventSource<AnimationDataSetupEvent>::~EventSource<AnimationDataSetupEvent>();
template bool BSTArrayConstIterator<ImportantEventData>::operator!=(BSTArrayConstIterator<ImportantEventData> const &) const;
template bool BSTArrayConstIterator<BSFixedString>::operator!=(BSTArrayConstIterator<BSFixedString> const &) const;
template BSTEventSink<AnimationDataCleanupEvent> *const & BSTArray<BSTEventSink<AnimationDataCleanupEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<AnimationDataSetupEvent> *const & BSTArray<BSTEventSink<AnimationDataSetupEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSTGlobalEvent::KillSDMEvent> *const & BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template ImportantEventData & BSTArray<ImportantEventData, BSTArrayHeapAllocator>::operator[](unsigned int);
template ImportantEventData const & BSTArray<ImportantEventData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSFixedString const & BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::operator[](unsigned int) const;
template BSFixedString const & BSTArrayConstIterator<BSFixedString>::operator*() const;
template ImportantEventData & BSTArrayIterator<ImportantEventData>::operator*() const;
template BSTArrayConstIterator<BSFixedString> & BSTArrayConstIterator<BSFixedString>::operator++();
template BSTArrayIterator<ImportantEventData> & BSTArrayIterator<ImportantEventData>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<AnimationDataCleanupEvent> *, BSTEventSink<AnimationDataCleanupEvent> *>::operator()(BSTEventSink<AnimationDataCleanupEvent> *const &, BSTEventSink<AnimationDataCleanupEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<AnimationDataSetupEvent> *, BSTEventSink<AnimationDataSetupEvent> *>::operator()(BSTEventSink<AnimationDataSetupEvent> *const &, BSTEventSink<AnimationDataSetupEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *, BSTEventSink<BSTGlobalEvent::KillSDMEvent> *>::operator()(BSTEventSink<BSTGlobalEvent::KillSDMEvent> *const &, BSTEventSink<BSTGlobalEvent::KillSDMEvent> *const &) const;
template bool ArrayEqualFunctor<BSFixedString, BSFixedString>::operator()(BSFixedString const &, BSFixedString const &) const;
template unsigned int BSTArray<BSTEventSink<AnimationDataCleanupEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent> *const &);
template unsigned int BSTArray<BSTEventSink<AnimationDataSetupEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataSetupEvent> *const &);
template unsigned int BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSTGlobalEvent::KillSDMEvent> *const &);
template unsigned int BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::Add(BSFixedString const &);
template unsigned int BSTArray<BSTEventSink<AnimationDataCleanupEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<AnimationDataSetupEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<ImportantEventData, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::AddUninitialized();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>>::Allocate(unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<8>::Allocate(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<AnimationDataCleanupEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<AnimationDataSetupEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<ImportantEventData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::Clear(bool);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>>::Deallocate() const;
template void BSTSmallArrayHeapAllocator<8>::Deallocate();
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>>::Destroy(BSTGlobalEvent::EventSource<AnimationDataCleanupEvent> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>>::Destroy(BSTGlobalEvent::EventSource<AnimationDataSetupEvent> *);
template void BSTArray<BSTEventSink<AnimationDataCleanupEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<AnimationDataSetupEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<ImportantEventData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::DestructItems(unsigned int, unsigned int);
template BSFixedString & BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::GetFirst();
template bool BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::InitialReserve(unsigned int);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>>>>::KillSDM();
template void BSTArray<BSTEventSink<AnimationDataCleanupEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<AnimationDataSetupEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template BSEventNotifyControl BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<AnimationDataSetupEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template unsigned int BSTSmallArrayHeapAllocator<8>::QAllocSize() const;
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>>::QBuffer();
template void * BSTSmallArrayHeapAllocator<8>::QBuffer();
template void const * BSTSmallArrayHeapAllocator<8>::QBuffer() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>>>>::QInitialized();
template BSTGlobalEvent::EventSource<AnimationDataCleanupEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<AnimationDataSetupEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent & BSTSingletonSDM<BSTGlobalEvent, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<AnimationDataCleanupEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<AnimationDataSetupEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>>>>::QInstance();
template BSTGlobalEvent & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent>>>::QInstance();
template BSTGlobalEvent::EventSource<AnimationDataCleanupEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<AnimationDataSetupEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>>>>::QInstancePtr();
template BSTGlobalEvent *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent>>>::QInstancePtr();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<8>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template void BSTEventSource<AnimationDataCleanupEvent>::RegisterSink(BSTEventSink<AnimationDataCleanupEvent> *);
template void BSTEventSource<AnimationDataSetupEvent>::RegisterSink(BSTEventSink<AnimationDataSetupEvent> *);
template void BSTEventSource<BSTGlobalEvent::KillSDMEvent>::RegisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent> *);
template void BSTArray<BSTEventSink<AnimationDataCleanupEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<AnimationDataSetupEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<ImportantEventData, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template void BSTArray<ImportantEventData, BSTArrayHeapAllocator>::Swap(BSTArray<ImportantEventData, BSTArrayHeapAllocator> &);
template void BSTEventSource<AnimationDataCleanupEvent>::UnregisterSink(BSTEventSink<AnimationDataCleanupEvent> *);
template void BSTEventSource<AnimationDataSetupEvent>::UnregisterSink(BSTEventSink<AnimationDataSetupEvent> *);
template void BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent> *);
template BSTArrayIterator<ImportantEventData> BSTArray<ImportantEventData, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BSFixedString> BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::begin() const;
template BSTArrayIterator<ImportantEventData> BSTArray<ImportantEventData, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BSFixedString> BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::end() const;

#ifdef BETAVERSION
template _FILETIME && std::move<_FILETIME &>(_FILETIME &);
#endif
