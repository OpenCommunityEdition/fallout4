// The inline functions and templates of headers that the original's compiler wrote out for VATS.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IValidateGoalFunctor;
class __declspec(dllexport) Setting;
class __declspec(dllexport) NiPoint2;
class __declspec(dllexport) BGSCameraShot;
class __declspec(dllexport) Projectile;
class __declspec(dllexport) VATS;
class __declspec(dllexport) BGSCameraPath;
class __declspec(dllexport) ProjectileBeginUpdateEvent;
class __declspec(dllexport) bhkWorld;

#include <xmmintrin.h>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhkworld.h"
#include "bsmain/bsattachtechniques.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/projectile.h"
#include "game/ai/combat/vats.h"
#include "game/ai/combat/vats.local.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/pathfinding/searches/pathingrequestclosepoint.h"
#include "shared/tesforms/gameplay/bgscamerapath.h"
#include "shared/tesforms/gameplay/bgscamerashot.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgssoundcategorysnapshot.h"
#include "shared/tesforms/gameplay/tesglobal.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

// A constructor that is a template, used for an object of the same type, cannot be named in an explicit instantiation.
template <class Object>
Object EmitCopy(const Object &aOther) {
    return aOther;
}

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequestClosePoint *);
template BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> EmitCopy<BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>>(const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> &);
template BSTSmartPointer<IValidateGoalFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(VATSUtils::ValidateStrangerLineOfSightGoalToOriginFunctor *);
template unsigned int BSTArray<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Add<VATSCommand *>(VATSCommand *);
template unsigned int AddUnique<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>(BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32> &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template void BSTArray<BSTEventSink<VATSEvents::ModeChange> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<VATSEvents::ModeChange> *const &>(unsigned int, unsigned int, BSTEventSink<VATSEvents::ModeChange> *const &);
template void BSTArray<BSTEventSink<VATSCommand> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<VATSCommand> *const &>(unsigned int, unsigned int, BSTEventSink<VATSCommand> *const &);
template void BSTArray<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructItems<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTArray<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructItems<VATSCommand *>(unsigned int, unsigned int, VATSCommand *);
template unsigned int Find<BSTEventSink<VATSEvents::ModeChange> *, ArrayEqualFunctor<BSTEventSink<VATSEvents::ModeChange> *, BSTEventSink<VATSEvents::ModeChange> *>, BSTArrayHeapAllocator, BSTEventSink<VATSEvents::ModeChange> *>(BSTArray<BSTEventSink<VATSEvents::ModeChange> *, BSTArrayHeapAllocator> const &, BSTEventSink<VATSEvents::ModeChange> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<VATSEvents::ModeChange> *, BSTEventSink<VATSEvents::ModeChange> *> const &);
template unsigned int Find<BSTEventSink<VATSEvents::ModeChange> *, BSTArrayHeapAllocator, BSTEventSink<VATSEvents::ModeChange> *>(BSTArray<BSTEventSink<VATSEvents::ModeChange> *, BSTArrayHeapAllocator> const &, BSTEventSink<VATSEvents::ModeChange> *const &);
template unsigned int Find<BSTEventSink<VATSCommand> *, ArrayEqualFunctor<BSTEventSink<VATSCommand> *, BSTEventSink<VATSCommand> *>, BSTArrayHeapAllocator, BSTEventSink<VATSCommand> *>(BSTArray<BSTEventSink<VATSCommand> *, BSTArrayHeapAllocator> const &, BSTEventSink<VATSCommand> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<VATSCommand> *, BSTEventSink<VATSCommand> *> const &);
template unsigned int Find<BSTEventSink<VATSCommand> *, BSTArrayHeapAllocator, BSTEventSink<VATSCommand> *>(BSTArray<BSTEventSink<VATSCommand> *, BSTArrayHeapAllocator> const &, BSTEventSink<VATSCommand> *const &);
template unsigned int Find<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ArrayEqualFunctor<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTObjectArenaScrapAlloc, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, 32>(BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32> const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, ArrayEqualFunctor<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> const &);
template unsigned int Find<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, 32>(BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32> const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template unsigned int Find<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator, BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount> const &, unsigned int, ArrayEqualFunctor<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>> const &);
template unsigned int Find<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator, BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool IsInArray<BSTEventSink<VATSEvents::ModeChange> *, ArrayEqualFunctor<BSTEventSink<VATSEvents::ModeChange> *, BSTEventSink<VATSEvents::ModeChange> *>, BSTArrayHeapAllocator, BSTEventSink<VATSEvents::ModeChange> *>(BSTArray<BSTEventSink<VATSEvents::ModeChange> *, BSTArrayHeapAllocator> const &, BSTEventSink<VATSEvents::ModeChange> *const &, ArrayEqualFunctor<BSTEventSink<VATSEvents::ModeChange> *, BSTEventSink<VATSEvents::ModeChange> *> const &);
template bool IsInArray<BSTEventSink<VATSEvents::ModeChange> *, BSTArrayHeapAllocator, BSTEventSink<VATSEvents::ModeChange> *>(BSTArray<BSTEventSink<VATSEvents::ModeChange> *, BSTArrayHeapAllocator> const &, BSTEventSink<VATSEvents::ModeChange> *const &);
template bool IsInArray<BSTEventSink<VATSCommand> *, ArrayEqualFunctor<BSTEventSink<VATSCommand> *, BSTEventSink<VATSCommand> *>, BSTArrayHeapAllocator, BSTEventSink<VATSCommand> *>(BSTArray<BSTEventSink<VATSCommand> *, BSTArrayHeapAllocator> const &, BSTEventSink<VATSCommand> *const &, ArrayEqualFunctor<BSTEventSink<VATSCommand> *, BSTEventSink<VATSCommand> *> const &);
template bool IsInArray<BSTEventSink<VATSCommand> *, BSTArrayHeapAllocator, BSTEventSink<VATSCommand> *>(BSTArray<BSTEventSink<VATSCommand> *, BSTArrayHeapAllocator> const &, BSTEventSink<VATSCommand> *const &);
template BGSSoundCategorySnapshot * BGSDefaultObject::QFormT<BGSSoundCategorySnapshot>() const;
template TESGlobal * BGSDefaultObject::QFormT<TESGlobal>() const;
template BSTArray<BSTEventSink<VATSEvents::ModeChange> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<VATSCommand> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<VATSEvents::ModeChange> *>::BSTArrayConstIterator(BSTEventSink<VATSEvents::ModeChange> *const *);
template BSTArrayConstIterator<BSTEventSink<VATSCommand> *>::BSTArrayConstIterator(BSTEventSink<VATSCommand> *const *);
template BSTArrayConstIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTArrayConstIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>> const &);
template BSTArrayIterator<BSTEventSink<VATSEvents::ModeChange> *>::BSTArrayIterator(BSTEventSink<VATSEvents::ModeChange> **);
template BSTArrayIterator<BSTEventSink<VATSCommand> *>::BSTArrayIterator(BSTEventSink<VATSCommand> **);
template BSTArrayIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount> *);
template BSTArrayIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTArrayIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>> const &);
template BSTEventSink<TESDeathEvent>::BSTEventSink();
template BSTEventSink<ProjectileBeginUpdateEvent>::BSTEventSink();
template BSTEventSource<VATSEvents::ModeChange>::BSTEventSource();
template BSTEventSource<VATSCommand>::BSTEventSource();
template BSTSingletonSDM<VATS, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<VATS, BSTSingletonSDMOpStaticBuffer<VATS>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<VATS>::BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount> &&);
template BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTArray<BSTEventSink<VATSEvents::ModeChange> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<VATSCommand> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<VATSEvents::ModeChange> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<VATSCommand> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<VATSEvents::ModeChange> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<VATSCommand> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayIterator();
template BSTEventSink<TESDeathEvent>::~BSTEventSink();
template BSTEventSink<ProjectileBeginUpdateEvent>::~BSTEventSink();
template BSTSingletonSDM<VATS, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<VATS, BSTSingletonSDMOpStaticBuffer<VATS>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<VATS>::~BSTSingletonSDMOpStaticBuffer();
template BSTArrayIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>> const & BSTArrayIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>>::operator=(BSTArrayIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>> const &);
template bool BSTArrayConstIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>>::operator==(BSTArrayConstIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<VATSEvents::ModeChange> *>::operator!=(BSTArrayConstIterator<BSTEventSink<VATSEvents::ModeChange> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<VATSCommand> *>::operator!=(BSTArrayConstIterator<BSTEventSink<VATSCommand> *> const &) const;
template bool BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>::operator!=(VATSCommand const *) const;
template BSTEventSink<VATSEvents::ModeChange> *const & BSTArray<BSTEventSink<VATSEvents::ModeChange> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<VATSCommand> *const & BSTArray<BSTEventSink<VATSCommand> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount> & BSTArray<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount> const & BSTArray<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template NiPointer<Projectile> const & BSTArray<NiPointer<Projectile>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSTEventSink<VATSEvents::ModeChange> *& BSTArrayIterator<BSTEventSink<VATSEvents::ModeChange> *>::operator*() const;
template BSTEventSink<VATSCommand> *& BSTArrayIterator<BSTEventSink<VATSCommand> *>::operator*() const;
template BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount> & BSTArrayIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template BSTArrayIterator<BSTEventSink<VATSEvents::ModeChange> *> & BSTArrayIterator<BSTEventSink<VATSEvents::ModeChange> *>::operator++();
template BSTArrayIterator<BSTEventSink<VATSCommand> *> & BSTArrayIterator<BSTEventSink<VATSCommand> *>::operator++();
template BSTArrayIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>> & BSTArrayIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>>::operator++();
template BSTArrayIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>> & BSTArrayIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>>::operator--();
template bool ArrayEqualFunctor<BSTEventSink<VATSEvents::ModeChange> *, BSTEventSink<VATSEvents::ModeChange> *>::operator()(BSTEventSink<VATSEvents::ModeChange> *const &, BSTEventSink<VATSEvents::ModeChange> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<VATSCommand> *, BSTEventSink<VATSCommand> *>::operator()(BSTEventSink<VATSCommand> *const &, BSTEventSink<VATSCommand> *const &) const;
template bool ArrayEqualFunctor<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>>::operator()(BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount> const &, BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template VATSUtils::ValidateStrangerLineOfSightGoalToOriginFunctor * BSTSmartPointerIntrusiveRefCount<VATSUtils::ValidateStrangerLineOfSightGoalToOriginFunctor>::Acquire(VATSUtils::ValidateStrangerLineOfSightGoalToOriginFunctor *);
template unsigned int BSTArray<BSTEventSink<VATSEvents::ModeChange> *, BSTArrayHeapAllocator>::Add(BSTEventSink<VATSEvents::ModeChange> *const &);
template unsigned int BSTArray<BSTEventSink<VATSCommand> *, BSTArrayHeapAllocator>::Add(BSTEventSink<VATSCommand> *const &);
template unsigned int BSTArray<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Add(BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Add(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template unsigned int BSTArray<BSTEventSink<VATSEvents::ModeChange> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<VATSCommand> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<VATSEvents::ModeChange> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<VATSCommand> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<VATSEvents::ModeChange> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<VATSCommand> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount> & BSTArray<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::GetFirst();
template Projectile::ImpactData const & BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator>::GetFirst() const;
template unsigned int BSTArray<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>>);
template PathingRequestClosePoint * BSTSmartPointer<PathingRequestClosePoint, ::BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template bool BSTArray<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Insert(unsigned int, BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTArray<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template void BSTArray<BSTEventSink<VATSEvents::ModeChange> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<VATSCommand> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<VATSEvents::ModeChange>::Notify(VATSEvents::ModeChange const &);
template void BSTEventSource<VATSCommand>::Notify(VATSCommand const &);
template BSTArrayIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RBegin();
template BSTArrayIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::REnd();
template void BSTEventSource<VATSEvents::ModeChange>::RegisterSink(BSTEventSink<VATSEvents::ModeChange> *);
template void BSTEventSource<VATSCommand>::RegisterSink(BSTEventSink<VATSCommand> *);
template void BSTArray<BSTEventSink<VATSEvents::ModeChange> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<VATSCommand> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>>);
template void BSTArray<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<VATSEvents::ModeChange>::UnregisterSink(BSTEventSink<VATSEvents::ModeChange> *);
template void BSTEventSource<VATSCommand>::UnregisterSink(BSTEventSink<VATSCommand> *);
template BSTArrayIterator<BSTEventSink<VATSEvents::ModeChange> *> BSTArray<BSTEventSink<VATSEvents::ModeChange> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<VATSCommand> *> BSTArray<BSTEventSink<VATSCommand> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<VATSEvents::ModeChange> *> BSTArray<BSTEventSink<VATSEvents::ModeChange> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<VATSCommand> *> BSTArray<BSTEventSink<VATSCommand> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template BSTArray<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::~BSTArray();
template void BSTArray<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Clear(bool);
template BSTArrayIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RRemoveAt(BSTArrayIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>>);
template void BSTArray<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>>);
#endif
