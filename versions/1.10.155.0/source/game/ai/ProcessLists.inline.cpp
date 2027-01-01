// The inline functions and templates of headers that the original's compiler wrote out for ProcessLists.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bssimplelist.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsingleton.h"
#include "bspathfinding/imovementformidmanager.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/combat/muzzleflash.h"
#include "game/ai/processlists.h"
#include "game/ai/processlists.local.h"
#include "game/ai/refrinteraction.h"
#include "shared/tempeffects/bstempeffect.h"
#include "shared/tempeffects/bstempeffectparticle.h"

template bool BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>::operator==<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount> const &) const;
template unsigned int AddUnique<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>(BSTArray<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> &, BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount> const &);
template BSTempEffectParticle * BSBetaDyncast<BSTempEffectParticle *, BSTempEffect *>(BSTempEffect *);
template void BSSwap<BSSpinLock *>(BSSpinLock *&, BSSpinLock *&);
template void BSTArray<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructItems<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int Find<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator, BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount> const &, unsigned int, ArrayEqualFunctor<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>> const &);
template unsigned int Find<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator, BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount> const &);
template BSSpinLock *&& std::move<BSSpinLock *&>(BSSpinLock *&);
template BSSimpleList<MuzzleFlash *>::BSSimpleList(MuzzleFlash *const &);
template BSSimpleList<MuzzleFlash *>::BSSimpleList<MuzzleFlash *>();
template BSTArray<ProcessListJobs::ActorProcessData, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<ProcessListJobs::MFJobData, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::BSTArray<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount> const *);
template BSTArrayConstIterator<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTArrayConstIterator<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>> const &);
template BSTArrayIterator<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount> *);
template BSTArrayIterator<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTArrayIterator<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>> const &);
template BSTSingletonExplicit<IMovementFormIDManager>::BSTSingletonExplicit<IMovementFormIDManager>();
template BSTSingletonSDM<ProcessLists, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<ProcessLists, BSTSingletonSDMOpStaticBuffer>();
