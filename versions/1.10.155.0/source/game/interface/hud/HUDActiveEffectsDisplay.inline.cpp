// The inline functions and templates of headers that the original's compiler wrote out for HUDActiveEffectsDisplay.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { class __declspec(dllexport) String; }
namespace Scaleform { struct __declspec(dllexport) AtomicOpsRaw_4ByteImpl; }
namespace Scaleform { class __declspec(dllexport) Memory; }
class __declspec(dllexport) HUDComponentBase;

#include <memory>
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstvalueevent.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "game/interface/hud/hudactiveeffectsmodel.h"
#include "game/interface/hud/hudcomponentbase.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_atomic.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_string.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSTArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>, BSTArrayHeapAllocator>::Add<BSGFxShaderFXTarget *>(BSGFxShaderFXTarget *);
template void BSTArray<BSTEventSink<PlayerActiveEffectIconsEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<PlayerActiveEffectIconsEvent> *const &>(unsigned int, unsigned int, BSTEventSink<PlayerActiveEffectIconsEvent> *const &);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *const &>(unsigned int, unsigned int, BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *const &);
template void BSTArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>, BSTArrayHeapAllocator>::ConstructItems<BSGFxShaderFXTarget *>(unsigned int, unsigned int, BSGFxShaderFXTarget *);
template BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template unsigned int Find<BSTEventSink<PlayerActiveEffectIconsEvent> *, ArrayEqualFunctor<BSTEventSink<PlayerActiveEffectIconsEvent> *, BSTEventSink<PlayerActiveEffectIconsEvent> *>, BSTArrayHeapAllocator, BSTEventSink<PlayerActiveEffectIconsEvent> *>(BSTArray<BSTEventSink<PlayerActiveEffectIconsEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PlayerActiveEffectIconsEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<PlayerActiveEffectIconsEvent> *, BSTEventSink<PlayerActiveEffectIconsEvent> *> const &);
template unsigned int Find<BSTEventSink<PlayerActiveEffectIconsEvent> *, BSTArrayHeapAllocator, BSTEventSink<PlayerActiveEffectIconsEvent> *>(BSTArray<BSTEventSink<PlayerActiveEffectIconsEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PlayerActiveEffectIconsEvent> *const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *, BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *, BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *> const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *const &);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>, BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>, BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template bool IsInArray<BSTEventSink<PlayerActiveEffectIconsEvent> *, ArrayEqualFunctor<BSTEventSink<PlayerActiveEffectIconsEvent> *, BSTEventSink<PlayerActiveEffectIconsEvent> *>, BSTArrayHeapAllocator, BSTEventSink<PlayerActiveEffectIconsEvent> *>(BSTArray<BSTEventSink<PlayerActiveEffectIconsEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PlayerActiveEffectIconsEvent> *const &, ArrayEqualFunctor<BSTEventSink<PlayerActiveEffectIconsEvent> *, BSTEventSink<PlayerActiveEffectIconsEvent> *> const &);
template bool IsInArray<BSTEventSink<PlayerActiveEffectIconsEvent> *, BSTArrayHeapAllocator, BSTEventSink<PlayerActiveEffectIconsEvent> *>(BSTArray<BSTEventSink<PlayerActiveEffectIconsEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PlayerActiveEffectIconsEvent> *const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *, BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *const &, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *, BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *> const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *const &);
template void BSTGlobalEvent::Notify<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>(BSTValueRequestEvent<PlayerActiveEffectIconsEvent> const &);
template void BSTGlobalEvent::RegisterSink<PlayerActiveEffectIconsEvent>(BSTEventSink<PlayerActiveEffectIconsEvent> *);
template void BSTGlobalEvent::UnregisterSink<PlayerActiveEffectIconsEvent>(BSTEventSink<PlayerActiveEffectIconsEvent> *);
template BSScrapArray<ActiveEffectIcon>::BSScrapArray<ActiveEffectIcon>();
template BSTArray<BSTEventSink<PlayerActiveEffectIconsEvent> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<PlayerActiveEffectIconsEvent> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *, BSTArrayHeapAllocator>();
template BSTArray<ActiveEffectIcon, BSScrapArrayAllocator>::BSTArray<ActiveEffectIcon, BSScrapArrayAllocator>();
template BSTArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>, BSTArrayHeapAllocator>::BSTArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *>::BSTArrayConstIterator(BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *const *);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *>::BSTArrayIterator(BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> **);
template BSTEventSink<PlayerActiveEffectIconsEvent>::BSTEventSink<PlayerActiveEffectIconsEvent>();
template BSTEventSource<PlayerActiveEffectIconsEvent>::BSTEventSource<PlayerActiveEffectIconsEvent>();
template BSTEventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>::BSTEventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>();
template BSTOptional<PlayerActiveEffectIcons>::BSTOptional(BSTOptional<PlayerActiveEffectIcons> const &);
template BSTOptional<PlayerActiveEffectIcons>::BSTOptional<PlayerActiveEffectIcons>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>>>>::BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>>>>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>>>>::BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>>::BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>>::BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>>();
template BSTValueEventSink<PlayerActiveEffectIconsEvent>::BSTValueEventSink<PlayerActiveEffectIconsEvent>();
template BSTValueRequestEvent<PlayerActiveEffectIconsEvent>::BSTValueRequestEvent(BSTValueEventSink<PlayerActiveEffectIconsEvent> &);
template BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template std::_Unique_ptr_base<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>, 1>::_Unique_ptr_base(BSGFxShaderFXTarget *);
template std::default_delete<BSGFxShaderFXTarget>::default_delete<BSGFxShaderFXTarget>();
template std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>::unique_ptr(BSGFxShaderFXTarget *);
template BSTValueEventSink<PlayerActiveEffectIconsEvent>::BSTEventValueData::BSTEventValueData(BSTValueEventSink<PlayerActiveEffectIconsEvent>::BSTEventValueData const &);
template BSTValueEventSink<PlayerActiveEffectIconsEvent>::BSTEventValueData::BSTEventValueData();
template BSTArray<BSTEventSink<PlayerActiveEffectIconsEvent> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<PlayerActiveEffectIconsEvent> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *, BSTArrayHeapAllocator>();
template BSTArray<ActiveEffectIcon, BSScrapArrayAllocator>::~BSTArray<ActiveEffectIcon, BSScrapArrayAllocator>();
template BSTArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>, BSTArrayHeapAllocator>::~BSTArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *>::~BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *>();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *>::~BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *>();
template BSTEventSink<PlayerActiveEffectIconsEvent>::~BSTEventSink<PlayerActiveEffectIconsEvent>();
template BSTEventSource<PlayerActiveEffectIconsEvent>::~BSTEventSource<PlayerActiveEffectIconsEvent>();
template BSTEventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>::~BSTEventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>();
template BSTOptional<PlayerActiveEffectIcons>::~BSTOptional<PlayerActiveEffectIcons>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>>>>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>>::~BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>>::~BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>>();
template BSTValueEventSink<PlayerActiveEffectIconsEvent>::~BSTValueEventSink<PlayerActiveEffectIconsEvent>();
template BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>::~EventSource<PlayerActiveEffectIconsEvent>();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>::~EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>();
template BSTValueEventSink<PlayerActiveEffectIconsEvent>::BSTEventValueData::~BSTEventValueData();
template BSTOptional<PlayerActiveEffectIcons> & BSTOptional<PlayerActiveEffectIcons>::operator=(BSTOptional<PlayerActiveEffectIcons> const &);
template bool BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *> const &) const;
template BSTEventSink<PlayerActiveEffectIconsEvent> *const & BSTArray<BSTEventSink<PlayerActiveEffectIconsEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *const & BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template ActiveEffectIcon & BSTArray<ActiveEffectIcon, BSScrapArrayAllocator>::operator[](unsigned int);
template std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> & BSTArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *& BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *> & BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<PlayerActiveEffectIconsEvent> *, BSTEventSink<PlayerActiveEffectIconsEvent> *>::operator()(BSTEventSink<PlayerActiveEffectIconsEvent> *const &, BSTEventSink<PlayerActiveEffectIconsEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *, BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *>::operator()(BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *const &, BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *const &) const;
template unsigned int BSTArray<BSTEventSink<PlayerActiveEffectIconsEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<PlayerActiveEffectIconsEvent> *const &);
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *const &);
template unsigned int BSTArray<BSTEventSink<PlayerActiveEffectIconsEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<PlayerActiveEffectIconsEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<ActiveEffectIcon, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTOptional<PlayerActiveEffectIcons>::ClearValue();
template void BSTOptional<PlayerActiveEffectIcons>::Create(PlayerActiveEffectIcons const &);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>>::Destroy(BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>>::Destroy(BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *);
template void BSTArray<BSTEventSink<PlayerActiveEffectIconsEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<ActiveEffectIcon, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTOptional<PlayerActiveEffectIcons>::DestructValue();
template long Scaleform::AtomicOps<long>::ExchangeAdd_NoSync(long volatile *, long);
template void Scaleform::AllocatorBaseGH<2>::Free(void *);
template std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> & BSTArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>, BSTArrayHeapAllocator>::GetLast();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>>>>::KillSDM();
template void BSTArray<BSTEventSink<PlayerActiveEffectIconsEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>::Notify(BSTValueRequestEvent<PlayerActiveEffectIconsEvent> const &);
template void BSTOptional<PlayerActiveEffectIcons>::OnCreated();
template void BSTOptional<PlayerActiveEffectIcons>::OnDestructed();
template void BSTValueEventSink<PlayerActiveEffectIconsEvent>::OnEventReceived(BSTOptional<PlayerActiveEffectIcons> const &);
template BSEventNotifyControl BSTValueEventSink<PlayerActiveEffectIconsEvent>::ProcessEvent(PlayerActiveEffectIconsEvent const &, BSTEventSource<PlayerActiveEffectIconsEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template void * BSTOptional<PlayerActiveEffectIcons>::QBuffer();
template void const * BSTOptional<PlayerActiveEffectIcons>::QBuffer() const;
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>>::QBuffer();
template bool BSTValueEventSink<PlayerActiveEffectIconsEvent>::BSTEventValueData::QEventReceived() const;
template BSTOptional<PlayerActiveEffectIcons> const & BSTValueEvent<PlayerActiveEffectIcons>::QEventValue() const;
template bool BSTOptional<PlayerActiveEffectIcons>::QHasValue() const;
template bool BSTValueEventSink<PlayerActiveEffectIconsEvent>::BSTEventValueData::QHasValue() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>>>>::QInitialized();
template BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> & BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>>>>::QInstance();
template BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>>>>::QInstancePtr();
template PlayerActiveEffectIcons & BSTOptional<PlayerActiveEffectIcons>::QValue();
template PlayerActiveEffectIcons const & BSTOptional<PlayerActiveEffectIcons>::QValue() const;
template PlayerActiveEffectIcons const & BSTValueEventSink<PlayerActiveEffectIconsEvent>::BSTEventValueData::QValue() const;
template void BSTEventSource<PlayerActiveEffectIconsEvent>::RegisterSink(BSTEventSink<PlayerActiveEffectIconsEvent> *);
template struct Emit<void (Scaleform::String::DataDesc::*)(), &Scaleform::String::DataDesc::Release>;
template void BSTArray<BSTEventSink<PlayerActiveEffectIconsEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTOptional<PlayerActiveEffectIcons>::SetValue(PlayerActiveEffectIcons const &);
template void BSTEventSource<PlayerActiveEffectIconsEvent>::UnregisterSink(BSTEventSink<PlayerActiveEffectIconsEvent> *);
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *> BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>> *, BSTArrayHeapAllocator>::end();
