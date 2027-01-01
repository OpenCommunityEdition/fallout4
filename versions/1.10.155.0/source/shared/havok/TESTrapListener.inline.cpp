// The inline functions and templates of headers that the original's compiler wrote out for TESTrapListener.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TrapEntry;
class __declspec(dllexport) bhkTrapListener;
class __declspec(dllexport) BSPrecisionTimeStamp;
class __declspec(dllexport) bhkCollisionFilter;
class __declspec(dllexport) BSPrecisionTimer;
class __declspec(dllexport) BGSDestructibleObjectForm;
class __declspec(dllexport) TargetEntry;
class __declspec(dllexport) TESRace;
class __declspec(dllexport) bhkWorld;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsprecisiontimer.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscrapset.h"
#include "bscore/bstsmallarray.h"
#include "bshavok/bhkcollisionfilter.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhkttnode.h"
#include "bshavok/bhkworld.h"
#include "bsmain/bsattachtechniques.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/havok/bgszonetargetlistener.h"
#include "shared/havok/testraplistener.h"
#include "shared/havok/testraplistener.local.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template unsigned int AddUnique<hknpBodyId, BSTSmallArrayHeapAllocator<4>>(BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>> &, hknpBodyId const &);
template void BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator>::ConstructItems<ActiveTriggers::TrapTriggerInfo const &>(unsigned int, unsigned int, ActiveTriggers::TrapTriggerInfo const &);
template void BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>::ConstructItems<hknpBodyId const &>(unsigned int, unsigned int, hknpBodyId const &);
template unsigned int Find<ActiveTriggers::TrapTriggerInfo, bool (ActiveTriggers::TrapTriggerInfo const &, ActiveTriggers::TrapTriggerInfo const &), BSTArrayHeapAllocator, ActiveTriggers::TrapTriggerInfo>(BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator> const &, ActiveTriggers::TrapTriggerInfo const &, unsigned int, bool (&)(ActiveTriggers::TrapTriggerInfo const &, ActiveTriggers::TrapTriggerInfo const &));
template unsigned int Find<hknpBodyId, ArrayEqualFunctor<hknpBodyId, hknpBodyId>, BSTSmallArrayHeapAllocator<4>, hknpBodyId>(BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>> const &, hknpBodyId const &, unsigned int, ArrayEqualFunctor<hknpBodyId, hknpBodyId> const &);
template unsigned int Find<hknpBodyId, BSTSmallArrayHeapAllocator<4>, hknpBodyId>(BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>> const &, hknpBodyId const &);
template BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>::BSTArray(BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>> const &);
template BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>::BSTArray();
template BSTArrayConstIterator<ActiveTriggers::TrapTriggerInfo>::BSTArrayConstIterator(ActiveTriggers::TrapTriggerInfo const *);
template BSTArrayConstIterator<ActiveTriggers::TrapTriggerInfo>::BSTArrayConstIterator(BSTArrayConstIterator<ActiveTriggers::TrapTriggerInfo> const &);
template BSTArrayIterator<ActiveTriggers::TrapTriggerInfo>::BSTArrayIterator(ActiveTriggers::TrapTriggerInfo *);
template BSTArrayIterator<ActiveTriggers::TrapTriggerInfo>::BSTArrayIterator(BSTArrayIterator<ActiveTriggers::TrapTriggerInfo> const &);
template BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTSmallArray<hknpBodyId, 1>::BSTSmallArray(BSTSmallArray<hknpBodyId, 1> const &);
template BSTSmallArray<hknpBodyId, 1>::BSTSmallArray();
template BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(hknpBody const **, BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>::~BSTArray();
template BSTArrayConstIterator<ActiveTriggers::TrapTriggerInfo>::~BSTArrayConstIterator();
template BSTArrayIterator<ActiveTriggers::TrapTriggerInfo>::~BSTArrayIterator();
template BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTSmallArray<hknpBodyId, 1>::~BSTSmallArray();
template BSTArrayIterator<ActiveTriggers::TrapTriggerInfo> const & BSTArrayIterator<ActiveTriggers::TrapTriggerInfo>::operator=(BSTArrayIterator<ActiveTriggers::TrapTriggerInfo> const &);
template bool BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTArrayConstIterator<ActiveTriggers::TrapTriggerInfo>::operator!=(BSTArrayConstIterator<ActiveTriggers::TrapTriggerInfo> const &) const;
template bool BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template ActiveTriggers::TrapTriggerInfo & BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator>::operator[](unsigned int);
template ActiveTriggers::TrapTriggerInfo const & BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template hknpBodyId const & BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>::operator[](unsigned int) const;
template ActiveTriggers::TrapTriggerInfo * BSTArrayIterator<ActiveTriggers::TrapTriggerInfo>::operator->() const;
template ActiveTriggers::TrapTriggerInfo & BSTArrayIterator<ActiveTriggers::TrapTriggerInfo>::operator*() const;
template hknpBody const *& BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTArrayIterator<ActiveTriggers::TrapTriggerInfo> & BSTArrayIterator<ActiveTriggers::TrapTriggerInfo>::operator++();
template BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template unsigned int BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator>::Add(ActiveTriggers::TrapTriggerInfo const &);
template unsigned int BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>::Add(hknpBodyId const &);
template unsigned int BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>::AddUninitialized();
template BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>::Clear(bool);
template void BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::End() const;
template unsigned int bhkTTNode<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::GetFlags(unsigned int) const;
template unsigned int BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<ActiveTriggers::TrapTriggerInfo>);
template bool BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>::InitialReserve(unsigned int);
template void BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>::MoveItems(unsigned int, unsigned int, unsigned int);
template char const * BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template hknpBody const *const * BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bool BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template void BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<ActiveTriggers::TrapTriggerInfo> BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<ActiveTriggers::TrapTriggerInfo>);
template BSTArrayIterator<ActiveTriggers::TrapTriggerInfo> BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<ActiveTriggers::TrapTriggerInfo>);
template void BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>::RemoveFast(unsigned int, unsigned int);
template void BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template BSTArrayIterator<ActiveTriggers::TrapTriggerInfo> BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<hknpBodyId> BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>::begin() const;
template BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTArrayIterator<ActiveTriggers::TrapTriggerInfo> BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<hknpBodyId> BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>::end() const;
template BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::end() const;

#ifdef BETAVERSION
template void BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
#endif
