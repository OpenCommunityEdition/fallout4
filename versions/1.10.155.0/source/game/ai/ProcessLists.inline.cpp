// The inline functions and templates of headers that the original's compiler wrote out for ProcessLists.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IMovementFormIDManager;
class __declspec(dllexport) Actor;
class __declspec(dllexport) Crime;
class __declspec(dllexport) BSTempEffectParticle;
class __declspec(dllexport) BSTempEffect;
class __declspec(dllexport) MuzzleFlash;
class __declspec(dllexport) BSTempEffectDebris;
class __declspec(dllexport) bhkRagdollPenetrationUtil;
class __declspec(dllexport) MobIterOperator;
class __declspec(dllexport) AIProcess;
class __declspec(dllexport) ReferenceEffect;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsautolock.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bsscraparray.h"
#include "bscore/bssimplelist.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstlocklessqueue.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bscore/bstwrappingindex.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkragdollpenetrationutil.h"
#include "bshavok/bsclothextradata.h"
#include "bsmain/bsattachtechniques.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathmanager.h"
#include "bspathfinding/imovementformidmanager.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/muzzleflash.h"
#include "game/ai/custompackages/alarmpackage.h"
#include "game/ai/movement/movementcontrollernpc.h"
#include "game/ai/processlists.h"
#include "game/ai/processlists.local.h"
#include "game/ai/refrinteraction.h"
#include "game/magic/referenceeffect.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/pathfinding/searches/pathingrequestclosepoint.h"
#include "shared/tempeffects/bstempeffect.h"
#include "shared/tempeffects/bstempeffectdebris.h"
#include "shared/tempeffects/bstempeffectparticle.h"
#include "shared/tesforms/world/bgsloadedreferencecollection.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>::operator==<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template unsigned int BSTArray<Actor *, BSScrapArrayAllocator>::Add<NiPointer<Actor>>(NiPointer<Actor>);
template unsigned int BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>::Add<NiPointer<Actor>>(NiPointer<Actor>);
template unsigned int AddUnique<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>(BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> &, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &);
template unsigned int AddUnique<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>(BSTArray<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> &, BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTempEffectParticle * BSBetaDyncast<BSTempEffectParticle *, BSTempEffect *>(BSTempEffect *);
template void BSSwap<BSSpinLock *>(BSSpinLock *&, BSSpinLock *&);
template void BSTArray<PackageLocationsAwaitingPaths, BSTArrayHeapAllocator>::ConstructItems<PackageLocationsAwaitingPaths const &>(unsigned int, unsigned int, PackageLocationsAwaitingPaths const &);
template void BSTArray<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructItems<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::ConstructItems<NiPointer<BSTempEffect> const &>(unsigned int, unsigned int, NiPointer<BSTempEffect> const &);
template void BSTArray<Actor *, BSScrapArrayAllocator>::ConstructItems<NiPointer<Actor>>(unsigned int, unsigned int, NiPointer<Actor>);
template void BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>::ConstructItems<NiPointer<Actor>>(unsigned int, unsigned int, NiPointer<Actor>);
template unsigned int Find<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>(BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> const &, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &);
template unsigned int Find<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager>>, ArrayEqualFunctor<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager>>, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager>>>, BSScrapArrayAllocator, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager>>>(BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager>>, BSScrapArrayAllocator> const &, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager>> const &, unsigned int, ArrayEqualFunctor<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager>>, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager>>> const &);
template unsigned int Find<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator, BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount> const &, unsigned int, ArrayEqualFunctor<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>> const &);
template unsigned int Find<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator, BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int Find<NiPointer<BSTempEffect>, ArrayEqualFunctor<NiPointer<BSTempEffect>, BSTempEffect *>, BSTArrayHeapAllocator, BSTempEffect *>(BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> const &, BSTempEffect *const &, unsigned int, ArrayEqualFunctor<NiPointer<BSTempEffect>, BSTempEffect *> const &);
template unsigned int Find<NiPointer<BSTempEffect>, BSTArrayHeapAllocator, BSTempEffect *>(BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> const &, BSTempEffect *const &);
template void ProcessLists::ForEachMagicTempEffect<FindTempEffectFunctor>(FindTempEffectFunctor &) const;
template void ProcessLists::ForEachMagicTempEffect<PopMatchingEffectsFunctor>(PopMatchingEffectsFunctor &) const;
template void ProcessLists::ForEachMagicTempEffect<PushMatchingEffectsFunctor>(PushMatchingEffectsFunctor &) const;
template void ProcessLists::ForEachMagicTempEffect<SuspendReferenceTempEffectFunctor>(SuspendReferenceTempEffectFunctor &) const;
template BSContainer::ForEachResult TESObjectCELL::ForEachReference<ChangeProcessLevelFunctor>(ChangeProcessLevelFunctor &);
template BSContainer::ForEachResult TESObjectCELL::ForEachReference<ProcessActorsAnimationPoseFunctor>(ProcessActorsAnimationPoseFunctor &);
template unsigned int ProcessLists::GetNActorsCloseToPlayer<bool (BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>)>(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> *, unsigned int, float, bool (*)(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>));
template bool IsInArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager>>, ArrayEqualFunctor<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager>>, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager>>>, BSScrapArrayAllocator, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager>>>(BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager>>, BSScrapArrayAllocator> const &, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager>> const &, ArrayEqualFunctor<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager>>, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager>>> const &);
template bool IsInArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager>>, BSScrapArrayAllocator, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager>>>(BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager>>, BSScrapArrayAllocator> const &, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager>> const &);
template BSSpinLock *&& std::move<BSSpinLock *&>(BSSpinLock *&);
template BSTTuple<Actor *, float> && std::move<BSTTuple<Actor *, float> &>(BSTTuple<Actor *, float> &);
template BSTTuple<Actor *, bhkNPCollisionObject *> && std::move<BSTTuple<Actor *, bhkNPCollisionObject *> &>(BSTTuple<Actor *, bhkNPCollisionObject *> &);
template BSScrapArray<BSTTuple<Actor *, float>>::BSScrapArray(unsigned int);
template BSScrapArray<BSTTuple<Actor *, bhkNPCollisionObject *>>::BSScrapArray(unsigned int);
template BSSimpleList<Actor *>::BSSimpleList(Actor *const &);
template BSSimpleList<Actor *>::BSSimpleList();
template BSSimpleList<MuzzleFlash *>::BSSimpleList(MuzzleFlash *const &);
template BSSimpleList<MuzzleFlash *>::BSSimpleList();
template BSSimpleList<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::BSSimpleList(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &);
template BSSimpleList<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::BSSimpleList();
template BSTArray<BSTTuple<Actor *, float>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSTTuple<Actor *, bhkNPCollisionObject *>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<ProcessListJobs::ActorProcessData, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<ProcessListJobs::MFJobData, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<PackageLocationsAwaitingPaths, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSClothExtraData *>::BSTArrayConstIterator(BSClothExtraData *const *);
template BSTArrayConstIterator<BSTTuple<Actor *, float>>::BSTArrayConstIterator(BSTTuple<Actor *, float> const *);
template BSTArrayConstIterator<BSTTuple<Actor *, bhkNPCollisionObject *>>::BSTArrayConstIterator(BSTTuple<Actor *, bhkNPCollisionObject *> const *);
template BSTArrayConstIterator<PackageLocationsAwaitingPaths>::BSTArrayConstIterator(PackageLocationsAwaitingPaths const *);
template BSTArrayConstIterator<PackageLocationsAwaitingPaths>::BSTArrayConstIterator(BSTArrayConstIterator<PackageLocationsAwaitingPaths> const &);
template BSTArrayConstIterator<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount> const *);
template BSTArrayConstIterator<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTArrayConstIterator<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>> const &);
template BSTArrayIterator<BSTTuple<Actor *, float>>::BSTArrayIterator(BSTTuple<Actor *, float> *);
template BSTArrayIterator<PackageLocationsAwaitingPaths>::BSTArrayIterator(PackageLocationsAwaitingPaths *);
template BSTArrayIterator<PackageLocationsAwaitingPaths>::BSTArrayIterator(BSTArrayIterator<PackageLocationsAwaitingPaths> const &);
template BSTArrayIterator<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount> *);
template BSTArrayIterator<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTArrayIterator<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>> const &);
template BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTSingletonExplicit<IMovementFormIDManager>::BSTSingletonExplicit();
template BSTSingletonSDM<ProcessLists, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<ProcessLists, BSTSingletonSDMOpStaticBuffer<ProcessLists>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<ProcessLists>::BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<BSActorPathingMessageQueue, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSActorPathingMessageQueue, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<PathingRequestClosePoint, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<PathingRequestClosePoint, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTTuple<Actor *, float>::BSTTuple(BSTTuple<Actor *, float> &&);
template BSTTuple<Actor *, float>::BSTTuple(Actor *const &, float const &);
template BSTTuple<Actor *, float>::BSTTuple(BSTTuple<Actor *, float> const &);
template BSTTuple<Actor *, bhkNPCollisionObject *>::BSTTuple(BSTTuple<Actor *, bhkNPCollisionObject *> &&);
template BSTTuple<Actor *, bhkNPCollisionObject *>::BSTTuple(Actor *const &, bhkNPCollisionObject *const &);
template BSTWrappingIndex<unsigned int>::BSTWrappingIndex(unsigned int, unsigned int);
template GetActorsAsREFRsbyPtrFunctorFilter<BSScrapArrayAllocator>::GetActorsAsREFRsbyPtrFunctorFilter(BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator> &, ProcessLists::GetActorsFilter &);
template GetActorsbyPtrFunctor<BSScrapArrayAllocator>::GetActorsbyPtrFunctor(BSTArray<NiPointer<Actor>, BSScrapArrayAllocator> &);
template GetActorsbyPtrFunctorFilter<BSScrapArrayAllocator>::GetActorsbyPtrFunctorFilter(BSTArray<NiPointer<Actor>, BSScrapArrayAllocator> &, ProcessLists::GetActorsFilter &);
template BSTLocklessQueue::PtrMultiProdCons<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, 2048, 0>::PtrMultiProdCons();
template BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> *, BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSSimpleList<Actor *>::~BSSimpleList();
template BSSimpleList<MuzzleFlash *>::~BSSimpleList();
template BSSimpleList<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::~BSSimpleList();
template BSTArray<BSTTuple<Actor *, float>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTTuple<Actor *, bhkNPCollisionObject *>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<ProcessListJobs::ActorProcessData, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<ProcessListJobs::MFJobData, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<PackageLocationsAwaitingPaths, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSClothExtraData *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTTuple<Actor *, float>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTTuple<Actor *, bhkNPCollisionObject *>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<PackageLocationsAwaitingPaths>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTTuple<Actor *, float>>::~BSTArrayIterator();
template BSTArrayIterator<PackageLocationsAwaitingPaths>::~BSTArrayIterator();
template BSTArrayIterator<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayIterator();
template BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTSingletonExplicit<IMovementFormIDManager>::~BSTSingletonExplicit();
template BSTSingletonSDM<ProcessLists, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<ProcessLists, BSTSingletonSDMOpStaticBuffer<ProcessLists>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<ProcessLists>::~BSTSingletonSDMOpStaticBuffer();
template BSAutoLock<BSSpinLock, ::BSAutoLockDefaultPolicy> & BSAutoLock<BSSpinLock, ::BSAutoLockDefaultPolicy>::operator=(BSAutoLock<BSSpinLock, ::BSAutoLockDefaultPolicy> &&);
template BSAutoLock<BSSpinLock, ::BSAutoLockDefaultPolicy> & BSAutoLock<BSSpinLock, ::BSAutoLockDefaultPolicy>::operator=(BSSpinLock &);
template BSTArrayIterator<PackageLocationsAwaitingPaths> const & BSTArrayIterator<PackageLocationsAwaitingPaths>::operator=(BSTArrayIterator<PackageLocationsAwaitingPaths> const &);
template BSTArrayIterator<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>> const & BSTArrayIterator<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>>::operator=(BSTArrayIterator<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>> const &);
template bool BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<PathingRequestClosePoint, ::BSTSmartPointerIntrusiveRefCount>::operator==(PathingRequestClosePoint const *) const;
template bool BSTObjectArena<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTArrayConstIterator<BSClothExtraData *>::operator!=(BSTArrayConstIterator<BSClothExtraData *> const &) const;
template bool BSTArrayConstIterator<BSTTuple<Actor *, float>>::operator!=(BSTArrayConstIterator<BSTTuple<Actor *, float>> const &) const;
template bool BSTArrayConstIterator<BSTTuple<Actor *, bhkNPCollisionObject *>>::operator!=(BSTArrayConstIterator<BSTTuple<Actor *, bhkNPCollisionObject *>> const &) const;
template bool BSTArrayConstIterator<PackageLocationsAwaitingPaths>::operator!=(BSTArrayConstIterator<PackageLocationsAwaitingPaths> const &) const;
template bool BSTArrayConstIterator<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>>::operator!=(BSTArrayConstIterator<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>> const &) const;
template bool BSTSmartPointer<PathingRequestClosePoint, ::BSTSmartPointerIntrusiveRefCount>::operator!=(PathingRequestClosePoint const *) const;
template bool BSTObjectArena<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template BSTTuple<Actor *, float> & BSTArray<BSTTuple<Actor *, float>, BSScrapArrayAllocator>::operator[](unsigned int);
template ProcessListJobs::ActorProcessData & BSTArray<ProcessListJobs::ActorProcessData, BSTArrayHeapAllocator>::operator[](unsigned int);
template ProcessListJobs::MFJobData & BSTArray<ProcessListJobs::MFJobData, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager>> const & BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager>>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount> const & BSTArray<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template NiPointer<BSTempEffect> const & BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template SyncQueueObj * BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSClothExtraData *const & BSTArrayConstIterator<BSClothExtraData *>::operator*() const;
template BSTTuple<Actor *, bhkNPCollisionObject *> const & BSTArrayConstIterator<BSTTuple<Actor *, bhkNPCollisionObject *>>::operator*() const;
template BSTTuple<Actor *, float> & BSTArrayIterator<BSTTuple<Actor *, float>>::operator*() const;
template PackageLocationsAwaitingPaths & BSTArrayIterator<PackageLocationsAwaitingPaths>::operator*() const;
template BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount> & BSTArrayIterator<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template MovementControllerNPC & BSTSmartPointer<MovementControllerNPC, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> & BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTArrayConstIterator<BSClothExtraData *> & BSTArrayConstIterator<BSClothExtraData *>::operator++();
template BSTArrayConstIterator<BSTTuple<Actor *, bhkNPCollisionObject *>> & BSTArrayConstIterator<BSTTuple<Actor *, bhkNPCollisionObject *>>::operator++();
template BSTArrayIterator<BSTTuple<Actor *, float>> & BSTArrayIterator<BSTTuple<Actor *, float>>::operator++();
template BSTArrayIterator<PackageLocationsAwaitingPaths> & BSTArrayIterator<PackageLocationsAwaitingPaths>::operator++();
template BSTArrayIterator<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>> & BSTArrayIterator<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>>::operator++();
template BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template bool ArrayEqualFunctor<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager>>, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager>>>::operator()(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager>> const &, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager>> const &) const;
template bool ArrayEqualFunctor<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>>::operator()(BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount> const &, BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template bool ArrayEqualFunctor<NiPointer<BSTempEffect>, BSTempEffect *>::operator()(NiPointer<BSTempEffect> const &, BSTempEffect *const &) const;
template void GetActorsbyPtrFunctor<BSScrapArrayAllocator>::operator()(NiPointer<Actor> const &, float);
template void GetActorsbyPtrFunctorFilter<BSScrapArrayAllocator>::operator()(NiPointer<Actor> const &, float);
template SyncQueueObj * BSTSmartPointerIntrusiveRefCount<SyncQueueObj>::Acquire(SyncQueueObj *);
template unsigned int BSTArray<BSTTuple<Actor *, float>, BSScrapArrayAllocator>::Add(BSTTuple<Actor *, float> &&);
template unsigned int BSTArray<BSTTuple<Actor *, bhkNPCollisionObject *>, BSScrapArrayAllocator>::Add(BSTTuple<Actor *, bhkNPCollisionObject *> &&);
template unsigned int BSTArray<PackageLocationsAwaitingPaths, BSTArrayHeapAllocator>::Add(PackageLocationsAwaitingPaths const &);
template unsigned int BSTArray<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Add(BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::Add(NiPointer<BSTempEffect> const &);
template unsigned int BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Add(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> &&);
template void BSTLocklessQueue::PtrMultiProdCons<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, 2048, 0>::Add(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> *);
template void BSSimpleList<MuzzleFlash *>::AddHead(MuzzleFlash *const &, BSSimpleList<MuzzleFlash *> * (*)(MuzzleFlash *, void *), void *);
template void BSSimpleList<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::AddHead(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, BSSimpleList<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> * (*)(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, void *), void *);
template void BSSimpleList<Actor *>::AddTail(Actor *const &, BSSimpleList<Actor *> * (*)(Actor *, void *), void *);
template void BSSimpleList<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::AddTail(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, BSSimpleList<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> * (*)(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, void *), void *);
template unsigned int BSTArray<BSTTuple<Actor *, float>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<Actor *, bhkNPCollisionObject *>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<ProcessListJobs::ActorProcessData, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<ProcessListJobs::MFJobData, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<PackageLocationsAwaitingPaths, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::AddUninitialized();
template bool BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, 2048, 0>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, 1024, 0>::AllocAndProduce(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &);
template BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, 2048, 0>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, 1024, 0>::AllocObject();
template BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTArray<BSTTuple<Actor *, float>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<Actor *, bhkNPCollisionObject *>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<ProcessListJobs::ActorProcessData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<ProcessListJobs::MFJobData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<PackageLocationsAwaitingPaths, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTLocklessQueue::PtrMultiProdCons<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, 2048, 0>::Clear();
template void BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, 2048, 0>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, 1024, 0>::Consume();
template void BSTArray<BSTTuple<Actor *, float>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<Actor *, bhkNPCollisionObject *>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<ProcessListJobs::ActorProcessData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<ProcessListJobs::MFJobData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<PackageLocationsAwaitingPaths, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::End() const;
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, 2048, 0>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, 1024, 0>::FreeObject(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> *);
template unsigned int BSTArray<PackageLocationsAwaitingPaths, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<PackageLocationsAwaitingPaths>);
template unsigned int BSTArray<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>>);
template Actor *const & BSSimpleList<Actor *>::GetItem() const;
template MuzzleFlash *const & BSSimpleList<MuzzleFlash *>::GetItem() const;
template BSSimpleList<Actor *> * BSSimpleList<Actor *>::GetNext() const;
template BSSimpleList<MuzzleFlash *> * BSSimpleList<MuzzleFlash *>::GetNext() const;
template bool BSTArray<BSTTuple<Actor *, float>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTTuple<Actor *, bhkNPCollisionObject *>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<ProcessListJobs::ActorProcessData, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<ProcessListJobs::MFJobData, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSSimpleList<Actor *>::IsEmpty() const;
template bool BSSimpleList<MuzzleFlash *>::IsEmpty() const;
template bool BSSimpleList<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::IsEmpty() const;
template unsigned int BSSimpleList<Crime *>::ItemsInList() const;
template void BSTArray<PackageLocationsAwaitingPaths, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template bool BSTWrappingIndex<unsigned int>::Next(unsigned int &);
template BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> * BSTLocklessQueue::PtrMultiProdCons<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, 2048, 0>::Next();
template char const * BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const * BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, 2048, 0>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, 1024, 0>::Produce(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> *);
template bool BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template unsigned int BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template IMovementFormIDManager *& BSTSingletonExplicit<IMovementFormIDManager>::QinstancePtr();
template void BSTArray<PackageLocationsAwaitingPaths, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSSimpleList<Actor *>::RemoveAll(void (*)(BSSimpleList<Actor *> *, void *), void *);
template BSTArrayIterator<PackageLocationsAwaitingPaths> BSTArray<PackageLocationsAwaitingPaths, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<PackageLocationsAwaitingPaths>);
template BSTArrayIterator<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>>);
template BSTArrayIterator<PackageLocationsAwaitingPaths> BSTArray<PackageLocationsAwaitingPaths, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<PackageLocationsAwaitingPaths>);
template void BSTArray<PackageLocationsAwaitingPaths, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>>);
template void BSTArray<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void BSTWrappingIndex<unsigned int>::Reset();
template void BSTWrappingIndex<unsigned int>::SetCount(unsigned int);
template void BSTWrappingIndex<unsigned int>::SetNewStart();
template bool BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTArray<BSTTuple<Actor *, float>, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template void BSTLocklessQueue::PtrMultiProdCons<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, 2048, 0>::Sync(BSIntToType<0>);
template BSTArrayConstIterator<BSClothExtraData *> BSTArray<BSClothExtraData *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSTTuple<Actor *, float>> BSTArray<BSTTuple<Actor *, float>, BSScrapArrayAllocator>::begin();
template BSTArrayConstIterator<BSTTuple<Actor *, bhkNPCollisionObject *>> BSTArray<BSTTuple<Actor *, bhkNPCollisionObject *>, BSScrapArrayAllocator>::begin() const;
template BSTArrayIterator<PackageLocationsAwaitingPaths> BSTArray<PackageLocationsAwaitingPaths, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::begin();
template BSTObjectArena<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTArrayConstIterator<BSClothExtraData *> BSTArray<BSClothExtraData *, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BSTTuple<Actor *, float>> BSTArray<BSTTuple<Actor *, float>, BSScrapArrayAllocator>::end();
template BSTArrayConstIterator<BSTTuple<Actor *, bhkNPCollisionObject *>> BSTArray<BSTTuple<Actor *, bhkNPCollisionObject *>, BSScrapArrayAllocator>::end() const;
template BSTArrayIterator<PackageLocationsAwaitingPaths> BSTArray<PackageLocationsAwaitingPaths, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<SyncQueueObj, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::end();
template BSTObjectArena<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::end() const;
template BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::end() const;

#ifdef BETAVERSION
template bool BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::AppendTo<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>(BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> &) const;
template bool IsInArray<NiPointer<BSTempEffect>, ArrayEqualFunctor<NiPointer<BSTempEffect>, BSTempEffect *>, BSTArrayHeapAllocator, BSTempEffect *>(BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> const &, BSTempEffect *const &, ArrayEqualFunctor<NiPointer<BSTempEffect>, BSTempEffect *> const &);
template bool IsInArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator, BSTempEffect *>(BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> const &, BSTempEffect *const &);
template void BSTObjectArena<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template struct Emit<bool (TESObjectREFR::*)() const, &TESObjectREFR::QPredestroyed>;
#endif
