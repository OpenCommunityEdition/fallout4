// The inline functions and templates of headers that the original's compiler wrote out for ViewCaster.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ViewCasterUpdateEvent;
struct __declspec(dllexport) hknpCollisionQueryContext;
class __declspec(dllexport) bhkPickData;
class __declspec(dllexport) PlayerCamera;
struct __declspec(dllexport) ViewCasterUpdateData;
class __declspec(dllexport) TESFurniture;
class __declspec(dllexport) bhkCharacterController;
class __declspec(dllexport) PlayerCharacter;
class __declspec(dllexport) ThirdPersonState;
struct __declspec(dllexport) hknpRayCastQueryResult;
class __declspec(dllexport) hkVector4f;

#include <xmmintrin.h>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstvalueevent.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhkworld.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actordef.h"
#include "game/ai/aiprocess.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/camera/thirdpersonstate.h"
#include "game/ai/playercharacter.h"
#include "game/ai/refrinteraction.h"
#include "game/ai/viewcaster.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionresult.h"
#include "havok/source/physics/physics/collide/shape/convex/sphere/hknpsphereshape.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/objects/tesfurniture.h"
#ifdef BETAVERSION
#include "havok/source/physics/physics/collide/query/dispatcher/hknpcollisionquerydispatcher.h"
#endif

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template bool ConditionalClearValue<BSTValueEventSource<ViewCasterUpdateEvent>>(BSTValueEventSource<ViewCasterUpdateEvent> &, ClearValueCondition);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *const &>(unsigned int, unsigned int, BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *const &);
template void BSTArray<BSTEventSink<ViewCasterUpdateEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<ViewCasterUpdateEvent> *const &>(unsigned int, unsigned int, BSTEventSink<ViewCasterUpdateEvent> *const &);
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<ViewCasterUpdateEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *, BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *, BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *> const &);
template unsigned int Find<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *const &);
template unsigned int Find<BSTEventSink<ViewCasterUpdateEvent> *, ArrayEqualFunctor<BSTEventSink<ViewCasterUpdateEvent> *, BSTEventSink<ViewCasterUpdateEvent> *>, BSTArrayHeapAllocator, BSTEventSink<ViewCasterUpdateEvent> *>(BSTArray<BSTEventSink<ViewCasterUpdateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ViewCasterUpdateEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<ViewCasterUpdateEvent> *, BSTEventSink<ViewCasterUpdateEvent> *> const &);
template unsigned int Find<BSTEventSink<ViewCasterUpdateEvent> *, BSTArrayHeapAllocator, BSTEventSink<ViewCasterUpdateEvent> *>(BSTArray<BSTEventSink<ViewCasterUpdateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ViewCasterUpdateEvent> *const &);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *, BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *>, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *const &, ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *, BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *> const &);
template bool IsInArray<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *, BSTArrayHeapAllocator, BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *>(BSTArray<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *const &);
template bool IsInArray<BSTEventSink<ViewCasterUpdateEvent> *, ArrayEqualFunctor<BSTEventSink<ViewCasterUpdateEvent> *, BSTEventSink<ViewCasterUpdateEvent> *>, BSTArrayHeapAllocator, BSTEventSink<ViewCasterUpdateEvent> *>(BSTArray<BSTEventSink<ViewCasterUpdateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ViewCasterUpdateEvent> *const &, ArrayEqualFunctor<BSTEventSink<ViewCasterUpdateEvent> *, BSTEventSink<ViewCasterUpdateEvent> *> const &);
template bool IsInArray<BSTEventSink<ViewCasterUpdateEvent> *, BSTArrayHeapAllocator, BSTEventSink<ViewCasterUpdateEvent> *>(BSTArray<BSTEventSink<ViewCasterUpdateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ViewCasterUpdateEvent> *const &);
template void BSTGlobalEvent::Notify<ViewCasterUpdateEvent>(ViewCasterUpdateEvent const &);
template void BSTGlobalEvent::RegisterSink<BSTValueRequestEvent<ViewCasterUpdateEvent>>(BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *);
template void BSTGlobalEvent::UnregisterSink<BSTValueRequestEvent<ViewCasterUpdateEvent>>(BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *);
template ACTOR_LIFE_STATE && std::move<ACTOR_LIFE_STATE &>(ACTOR_LIFE_STATE &);
template BSTArray<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<ViewCasterUpdateEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<ViewCasterUpdateEvent> *>::BSTArrayConstIterator(BSTEventSink<ViewCasterUpdateEvent> *const *);
template BSTArrayIterator<BSTEventSink<ViewCasterUpdateEvent> *>::BSTArrayIterator(BSTEventSink<ViewCasterUpdateEvent> **);
template BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>>::BSTEventSink();
template BSTEventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>::BSTEventSource();
template BSTEventSource<ViewCasterUpdateEvent>::BSTEventSource();
template BSTOptional<ViewCasterUpdateData>::BSTOptional(ViewCasterUpdateData const &);
template BSTOptional<ViewCasterUpdateData>::BSTOptional();
template BSTOptional<NiPoint3>::BSTOptional();
template BSTOptional<ACTOR_LIFE_STATE>::BSTOptional(BSTOptional<ACTOR_LIFE_STATE> const &);
template BSTOptional<ACTOR_LIFE_STATE>::BSTOptional();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<ViewCaster, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<ViewCaster, BSTSingletonSDMOpStaticBuffer<ViewCaster>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<ViewCaster>::BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTValueEvent<ViewCasterUpdateData>::BSTValueEvent(ViewCasterUpdateData const &);
template BSTValueEvent<ViewCasterUpdateData>::BSTValueEvent();
template BSTValueEventSource<ViewCasterUpdateEvent>::BSTValueEventSource();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTArray<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<ViewCasterUpdateEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<ViewCasterUpdateEvent> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<ViewCasterUpdateEvent> *>::~BSTArrayIterator();
template BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>>::~BSTEventSink();
template BSTEventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>::~BSTEventSource();
template BSTEventSource<ViewCasterUpdateEvent>::~BSTEventSource();
template BSTOptional<ViewCasterUpdateData>::~BSTOptional();
template BSTOptional<NiPoint3>::~BSTOptional();
template BSTOptional<ACTOR_LIFE_STATE>::~BSTOptional();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<ViewCaster, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<ViewCaster, BSTSingletonSDMOpStaticBuffer<ViewCaster>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<ViewCaster>::~BSTSingletonSDMOpStaticBuffer();
template BSTValueEvent<ViewCasterUpdateData>::~BSTValueEvent();
template BSTValueEventSource<ViewCasterUpdateEvent>::~BSTValueEventSource();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>::~EventSource();
template BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>::~EventSource();
template BSTOptional<ACTOR_LIFE_STATE> & BSTOptional<ACTOR_LIFE_STATE>::operator=(BSTOptional<ACTOR_LIFE_STATE> const &);
template void hkRefPtr<hknpSphereShape>::operator=(hknpSphereShape *);
template bool BSTArrayConstIterator<BSTEventSink<ViewCasterUpdateEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<ViewCasterUpdateEvent> *> const &) const;
template BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *const & BSTArray<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<ViewCasterUpdateEvent> *const & BSTArray<BSTEventSink<ViewCasterUpdateEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<ViewCasterUpdateEvent> *& BSTArrayIterator<BSTEventSink<ViewCasterUpdateEvent> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<ViewCasterUpdateEvent> *> & BSTArrayIterator<BSTEventSink<ViewCasterUpdateEvent> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *, BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *>::operator()(BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *const &, BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<ViewCasterUpdateEvent> *, BSTEventSink<ViewCasterUpdateEvent> *>::operator()(BSTEventSink<ViewCasterUpdateEvent> *const &, BSTEventSink<ViewCasterUpdateEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *const &);
template unsigned int BSTArray<BSTEventSink<ViewCasterUpdateEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<ViewCasterUpdateEvent> *const &);
template unsigned int BSTArray<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<ViewCasterUpdateEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<ViewCasterUpdateEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTOptional<ViewCasterUpdateData>::ClearValue();
template void BSTOptional<NiPoint3>::ClearValue();
template void BSTOptional<ACTOR_LIFE_STATE>::ClearValue();
template void BSTValueEventSource<ViewCasterUpdateEvent>::ClearValue();
template void BSTOptional<ViewCasterUpdateData>::Create(ViewCasterUpdateData const &);
template void BSTOptional<NiPoint3>::Create(NiPoint3 const &);
template void BSTOptional<ACTOR_LIFE_STATE>::Create(ACTOR_LIFE_STATE &&);
template void BSTOptional<ACTOR_LIFE_STATE>::Create(ACTOR_LIFE_STATE const &);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>>::Destroy(BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>>::Destroy(BSTGlobalEvent::EventSource<ViewCasterUpdateEvent> *);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ViewCasterUpdateEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTOptional<ViewCasterUpdateData>::DestructValue();
template void BSTOptional<NiPoint3>::DestructValue();
template void BSTOptional<ACTOR_LIFE_STATE>::DestructValue();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>>>>::KillSDM();
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ViewCasterUpdateEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<ViewCasterUpdateEvent>::Notify(ViewCasterUpdateEvent const &);
template void BSTOptional<ViewCasterUpdateData>::OnCreated();
template void BSTOptional<NiPoint3>::OnCreated();
template void BSTOptional<ACTOR_LIFE_STATE>::OnCreated();
template void BSTOptional<ViewCasterUpdateData>::OnDestructed();
template void BSTOptional<NiPoint3>::OnDestructed();
template void BSTOptional<ACTOR_LIFE_STATE>::OnDestructed();
template BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template void * BSTOptional<ViewCasterUpdateData>::QBuffer();
template void const * BSTOptional<ViewCasterUpdateData>::QBuffer() const;
template void * BSTOptional<NiPoint3>::QBuffer();
template void const * BSTOptional<NiPoint3>::QBuffer() const;
template void * BSTOptional<ACTOR_LIFE_STATE>::QBuffer();
template void const * BSTOptional<ACTOR_LIFE_STATE>::QBuffer() const;
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>>::QBuffer();
template bool BSTOptional<ViewCasterUpdateData>::QHasValue() const;
template bool BSTOptional<NiPoint3>::QHasValue() const;
template bool BSTOptional<ACTOR_LIFE_STATE>::QHasValue() const;
template bool BSTValueEventSource<ViewCasterUpdateEvent>::QHasValue() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>>>>::QInitialized();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>> & BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<ViewCasterUpdateEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>>>>::QInstance();
template BSTGlobalEvent::EventSource<ViewCasterUpdateEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<ViewCasterUpdateEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>>>>::QInstancePtr();
template ViewCasterUpdateData & BSTOptional<ViewCasterUpdateData>::QValue();
template ViewCasterUpdateData const & BSTOptional<ViewCasterUpdateData>::QValue() const;
template NiPoint3 & BSTOptional<NiPoint3>::QValue();
template NiPoint3 const & BSTOptional<NiPoint3>::QValue() const;
template ACTOR_LIFE_STATE & BSTOptional<ACTOR_LIFE_STATE>::QValue();
template ACTOR_LIFE_STATE const & BSTOptional<ACTOR_LIFE_STATE>::QValue() const;
template ViewCasterUpdateData const & BSTValueEventSource<ViewCasterUpdateEvent>::QValue() const;
template void BSTEventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>::RegisterSink(BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *);
template void BSTArray<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ViewCasterUpdateEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTOptional<ViewCasterUpdateData>::SetValue(ViewCasterUpdateData const &);
template void BSTOptional<NiPoint3>::SetValue(NiPoint3 const &);
template void BSTOptional<ACTOR_LIFE_STATE>::SetValue(ACTOR_LIFE_STATE &&);
template void BSTOptional<ACTOR_LIFE_STATE>::SetValue(ACTOR_LIFE_STATE const &);
template bool BSTValueEventSource<ViewCasterUpdateEvent>::SetValueIfDifferent(ViewCasterUpdateData const &);
template void BSTEventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>::UnregisterSink(BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>> *);
template BSTArrayIterator<BSTEventSink<ViewCasterUpdateEvent> *> BSTArray<BSTEventSink<ViewCasterUpdateEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<ViewCasterUpdateEvent> *> BSTArray<BSTEventSink<ViewCasterUpdateEvent> *, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template bool BSTOptional<ViewCasterUpdateData>::IsEqualValue(ViewCasterUpdateData const &) const;
template bool BSTOptional<ViewCasterUpdateData>::SetValueIfDifferent(ViewCasterUpdateData const &);
#endif
