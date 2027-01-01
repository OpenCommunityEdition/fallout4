// The inline functions and templates of headers that the original's compiler wrote out for HUDExplosivesDataModel.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ExplosiveIndicatorResultEvent;
struct __declspec(dllexport) HUDExplosiveIndicatorData;
class __declspec(dllexport) HUDExplosiveIndicatorDataArray;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstoptional.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstvalueevent.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/combat/projectile.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/menus/hudtypes.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/world/bgsloadedreferencecollection.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template unsigned int BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>::Add<ExplosiveIndicatorType, float, float>(ExplosiveIndicatorType, float, float);
template bool CompareArrays<HUDExplosiveIndicatorData, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator> const &, BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator> const &);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *const &>(unsigned int, unsigned int, BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *const &);
template void BSTArray<BSTEventSink<ExplosiveIndicatorResultEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<ExplosiveIndicatorResultEvent> *const &>(unsigned int, unsigned int, BSTEventSink<ExplosiveIndicatorResultEvent> *const &);
template void BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>::ConstructItems<HUDExplosiveIndicatorData const &>(unsigned int, unsigned int, HUDExplosiveIndicatorData const &);
template void BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>::ConstructItems<ExplosiveIndicatorType, float, float>(unsigned int, unsigned int, ExplosiveIndicatorType, float, float);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *, BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *, BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *> const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *const &);
template unsigned int Find<BSTEventSink<ExplosiveIndicatorResultEvent> *, ArrayEqualFunctor<BSTEventSink<ExplosiveIndicatorResultEvent> *, BSTEventSink<ExplosiveIndicatorResultEvent> *>, BSTArrayHeapAllocator, BSTEventSink<ExplosiveIndicatorResultEvent> *>(BSTArray<BSTEventSink<ExplosiveIndicatorResultEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ExplosiveIndicatorResultEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<ExplosiveIndicatorResultEvent> *, BSTEventSink<ExplosiveIndicatorResultEvent> *> const &);
template unsigned int Find<BSTEventSink<ExplosiveIndicatorResultEvent> *, BSTArrayHeapAllocator, BSTEventSink<ExplosiveIndicatorResultEvent> *>(BSTArray<BSTEventSink<ExplosiveIndicatorResultEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ExplosiveIndicatorResultEvent> *const &);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *, BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *const &, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *, BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *> const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *const &);
template bool IsInArray<BSTEventSink<ExplosiveIndicatorResultEvent> *, ArrayEqualFunctor<BSTEventSink<ExplosiveIndicatorResultEvent> *, BSTEventSink<ExplosiveIndicatorResultEvent> *>, BSTArrayHeapAllocator, BSTEventSink<ExplosiveIndicatorResultEvent> *>(BSTArray<BSTEventSink<ExplosiveIndicatorResultEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ExplosiveIndicatorResultEvent> *const &, ArrayEqualFunctor<BSTEventSink<ExplosiveIndicatorResultEvent> *, BSTEventSink<ExplosiveIndicatorResultEvent> *> const &);
template bool IsInArray<BSTEventSink<ExplosiveIndicatorResultEvent> *, BSTArrayHeapAllocator, BSTEventSink<ExplosiveIndicatorResultEvent> *>(BSTArray<BSTEventSink<ExplosiveIndicatorResultEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ExplosiveIndicatorResultEvent> *const &);
template void BSTGlobalEvent::Notify<ExplosiveIndicatorResultEvent>(ExplosiveIndicatorResultEvent const &);
template void BSTGlobalEvent::RegisterSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>(BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *);
template void BSTGlobalEvent::UnregisterSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>(BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *);
template BSTArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<ExplosiveIndicatorResultEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>::BSTArray(BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator> const &);
template BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<ExplosiveIndicatorResultEvent> *>::BSTArrayConstIterator(BSTEventSink<ExplosiveIndicatorResultEvent> *const *);
template BSTArrayConstIterator<HUDExplosiveIndicatorData>::BSTArrayConstIterator(HUDExplosiveIndicatorData const *);
template BSTArrayConstIterator<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>>::BSTArrayConstIterator(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>> const *);
template BSTArrayIterator<BSTEventSink<ExplosiveIndicatorResultEvent> *>::BSTArrayIterator(BSTEventSink<ExplosiveIndicatorResultEvent> **);
template BSTArrayIterator<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>>::BSTArrayIterator(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>> *);
template BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>::BSTEventSink();
template BSTEventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>::BSTEventSource();
template BSTEventSource<ExplosiveIndicatorResultEvent>::BSTEventSource();
template BSTOptional<HUDExplosiveIndicatorDataArray>::BSTOptional(HUDExplosiveIndicatorDataArray const &);
template BSTOptional<HUDExplosiveIndicatorDataArray>::BSTOptional();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>>::BSTSingletonSDMOpStaticBuffer();
template BSTValueEvent<HUDExplosiveIndicatorDataArray>::BSTValueEvent(HUDExplosiveIndicatorDataArray const &);
template BSTValueEvent<HUDExplosiveIndicatorDataArray>::BSTValueEvent();
template BSTValueEventSource<ExplosiveIndicatorResultEvent>::BSTValueEventSource();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<ExplosiveIndicatorResultEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<ExplosiveIndicatorResultEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<HUDExplosiveIndicatorData>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<ExplosiveIndicatorResultEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>>::~BSTArrayIterator();
template BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>::~BSTEventSink();
template BSTEventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>::~BSTEventSource();
template BSTEventSource<ExplosiveIndicatorResultEvent>::~BSTEventSource();
template BSTOptional<HUDExplosiveIndicatorDataArray>::~BSTOptional();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>>::~BSTSingletonSDMOpStaticBuffer();
template BSTValueEvent<HUDExplosiveIndicatorDataArray>::~BSTValueEvent();
template BSTValueEventSource<ExplosiveIndicatorResultEvent>::~BSTValueEventSource();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>::~EventSource();
template BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>::~EventSource();
template bool BSTArrayConstIterator<BSTEventSink<ExplosiveIndicatorResultEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<ExplosiveIndicatorResultEvent> *> const &) const;
template bool BSTArrayConstIterator<HUDExplosiveIndicatorData>::operator!=(BSTArrayConstIterator<HUDExplosiveIndicatorData> const &) const;
template bool BSTArrayConstIterator<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>>::operator!=(BSTArrayConstIterator<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>> const &) const;
template BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *const & BSTArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<ExplosiveIndicatorResultEvent> *const & BSTArray<BSTEventSink<ExplosiveIndicatorResultEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template HUDExplosiveIndicatorData & BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>::operator[](unsigned int);
template HUDExplosiveIndicatorData const & BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template struct EmitConversion<NiPointer<Projectile>, Projectile *>;
template HUDExplosiveIndicatorData const & BSTArrayConstIterator<HUDExplosiveIndicatorData>::operator*() const;
template BSTEventSink<ExplosiveIndicatorResultEvent> *& BSTArrayIterator<BSTEventSink<ExplosiveIndicatorResultEvent> *>::operator*() const;
template BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>> & BSTArrayIterator<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>>::operator*() const;
template BSTArrayConstIterator<HUDExplosiveIndicatorData> & BSTArrayConstIterator<HUDExplosiveIndicatorData>::operator++();
template BSTArrayIterator<BSTEventSink<ExplosiveIndicatorResultEvent> *> & BSTArrayIterator<BSTEventSink<ExplosiveIndicatorResultEvent> *>::operator++();
template BSTArrayIterator<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>> & BSTArrayIterator<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *, BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *>::operator()(BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *const &, BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<ExplosiveIndicatorResultEvent> *, BSTEventSink<ExplosiveIndicatorResultEvent> *>::operator()(BSTEventSink<ExplosiveIndicatorResultEvent> *const &, BSTEventSink<ExplosiveIndicatorResultEvent> *const &) const;
template bool ArrayEqualFunctor<HUDExplosiveIndicatorData, HUDExplosiveIndicatorData>::operator()(HUDExplosiveIndicatorData const &, HUDExplosiveIndicatorData const &) const;
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *const &);
template unsigned int BSTArray<BSTEventSink<ExplosiveIndicatorResultEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<ExplosiveIndicatorResultEvent> *const &);
template unsigned int BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>::Add(HUDExplosiveIndicatorData const &);
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<ExplosiveIndicatorResultEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTValueEventSource<ExplosiveIndicatorResultEvent>::BroadcastEvent();
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<ExplosiveIndicatorResultEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTOptional<HUDExplosiveIndicatorDataArray>::ClearValue();
template void BSTValueEventSource<ExplosiveIndicatorResultEvent>::ClearValue();
template void BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTOptional<HUDExplosiveIndicatorDataArray>::Create(HUDExplosiveIndicatorDataArray const &);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>>::Destroy(BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>>::Destroy(BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent> *);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ExplosiveIndicatorResultEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTOptional<HUDExplosiveIndicatorDataArray>::DestructValue();
template bool BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTOptional<HUDExplosiveIndicatorDataArray>::IsEqualValue(HUDExplosiveIndicatorDataArray const &) const;
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>>>>::KillSDM();
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ExplosiveIndicatorResultEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<ExplosiveIndicatorResultEvent>::Notify(ExplosiveIndicatorResultEvent const &);
template void BSTOptional<HUDExplosiveIndicatorDataArray>::OnCreated();
template void BSTOptional<HUDExplosiveIndicatorDataArray>::OnDestructed();
template BSEventNotifyControl BSTValueEventSource<ExplosiveIndicatorResultEvent>::ProcessEvent(BSTValueRequestEvent<ExplosiveIndicatorResultEvent> const &, BSTEventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template unsigned int BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>::QAllocSize() const;
template void * BSTOptional<HUDExplosiveIndicatorDataArray>::QBuffer();
template void const * BSTOptional<HUDExplosiveIndicatorDataArray>::QBuffer() const;
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>>::QBuffer();
template bool BSTOptional<HUDExplosiveIndicatorDataArray>::QHasValue() const;
template bool BSTValueEventSource<ExplosiveIndicatorResultEvent>::QHasValue() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>>>>::QInitialized();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> & BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>>>>::QInstance();
template BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>>>>::QInstancePtr();
template HUDExplosiveIndicatorDataArray & BSTOptional<HUDExplosiveIndicatorDataArray>::QValue();
template HUDExplosiveIndicatorDataArray const & BSTOptional<HUDExplosiveIndicatorDataArray>::QValue() const;
template void BSTEventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>::RegisterSink(BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ExplosiveIndicatorResultEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTOptional<HUDExplosiveIndicatorDataArray>::SetValue(HUDExplosiveIndicatorDataArray const &);
template bool BSTOptional<HUDExplosiveIndicatorDataArray>::SetValueIfDifferent(HUDExplosiveIndicatorDataArray const &);
template bool BSTValueEventSource<ExplosiveIndicatorResultEvent>::SetValueIfDifferent(HUDExplosiveIndicatorDataArray const &);
template void BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<HUDExplosiveIndicatorData, 12>::Swap(HUDExplosiveIndicatorData *, HUDExplosiveIndicatorData *);
template void BSTEventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>::UnregisterSink(BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>> *);
template BSTArrayIterator<BSTEventSink<ExplosiveIndicatorResultEvent> *> BSTArray<BSTEventSink<ExplosiveIndicatorResultEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<HUDExplosiveIndicatorData> BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>> BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<ExplosiveIndicatorResultEvent> *> BSTArray<BSTEventSink<ExplosiveIndicatorResultEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<HUDExplosiveIndicatorData> BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>> BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template bool CompareArrays<HUDExplosiveIndicatorData, ArrayEqualFunctor<HUDExplosiveIndicatorData, HUDExplosiveIndicatorData>, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator> const &, BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator> const &, ArrayEqualFunctor<HUDExplosiveIndicatorData, HUDExplosiveIndicatorData> const &);
template bool BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>::CopyTo<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>(BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator> &) const;
#endif
