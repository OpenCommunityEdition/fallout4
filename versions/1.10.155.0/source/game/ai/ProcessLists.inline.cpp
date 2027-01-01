// The inline functions and templates of headers that the original's compiler wrote out for ProcessLists.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstwrappingindex.h"
#include "bspathfinding/bspathmanager.h"
#include "bspathfinding/imovementformidmanager.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/refrinteraction.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/pathfinding/searches/pathingrequestclosepoint.h"
#include "shared/tempeffects/bstempeffect.h"

template bool BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>::operator==<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount> const &) const;
template unsigned int AddUnique<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>(BSTArray<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> &, BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount> const &);
template void BSSwap<BSSpinLock *>(BSSpinLock *&, BSSpinLock *&);
template void BSTArray<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructItems<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount> const &);
template void BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::ConstructItems<NiPointer<BSTempEffect> const &>(unsigned int, unsigned int, NiPointer<BSTempEffect> const &);
template unsigned int Find<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator, BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount> const &, unsigned int, ArrayEqualFunctor<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>> const &);
template unsigned int Find<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator, BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int Find<NiPointer<BSTempEffect>, ArrayEqualFunctor<NiPointer<BSTempEffect>, BSTempEffect *>, BSTArrayHeapAllocator, BSTempEffect *>(BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> const &, BSTempEffect *const &, unsigned int, ArrayEqualFunctor<NiPointer<BSTempEffect>, BSTempEffect *> const &);
template unsigned int Find<NiPointer<BSTempEffect>, BSTArrayHeapAllocator, BSTempEffect *>(BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> const &, BSTempEffect *const &);
template BSSpinLock *&& std::move<BSSpinLock *&>(BSSpinLock *&);
template BSTArray<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::BSTArray<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount> const *);
template BSTArrayConstIterator<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTArrayConstIterator<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>> const &);
template BSTArrayIterator<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount> *);
template BSTArrayIterator<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTArrayIterator<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>> const &);
template BSTSingletonExplicit<IMovementFormIDManager>::BSTSingletonExplicit<IMovementFormIDManager>();
template BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<PathingRequestClosePoint, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<PathingRequestClosePoint, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount> const &);
template BSTWrappingIndex<unsigned int>::BSTWrappingIndex(unsigned int, unsigned int);
template BSTArray<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::~BSTArray<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>>::~BSTArrayConstIterator<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>>();
template BSTArrayIterator<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>>::~BSTArrayIterator<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>>();
template BSTSingletonExplicit<IMovementFormIDManager>::~BSTSingletonExplicit<IMovementFormIDManager>();
template BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> & BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy>::operator=(BSSpinLock &);
template BSTArrayIterator<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>> const & BSTArrayIterator<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>>::operator=(BSTArrayIterator<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>> const &);
template bool BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<PathingRequestClosePoint, BSTSmartPointerIntrusiveRefCount>::operator==(PathingRequestClosePoint const *) const;
template bool BSTArrayConstIterator<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>>::operator!=(BSTArrayConstIterator<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>> const &) const;
template bool BSTSmartPointer<PathingRequestClosePoint, BSTSmartPointerIntrusiveRefCount>::operator!=(PathingRequestClosePoint const *) const;
