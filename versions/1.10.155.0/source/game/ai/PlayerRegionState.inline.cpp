// The inline functions and templates of headers that the original's compiler wrote out for PlayerRegionState.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESRegion;
class __declspec(dllexport) BSIMusicType;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmusic/bsimusictype.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/playerregionstate.h"
#include "game/ai/playerregionstate.local.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/regions/tesregion.h"
#include "shared/regions/tesregiondatasound.h"

template void BSTArray<TESRegion *, BSTArrayHeapAllocator>::ConstructItems<TESRegion *const &>(unsigned int, unsigned int, TESRegion *const &);
template bool BSTArray<TESRegionSound *, BSTArrayHeapAllocator>::CopyTo<TESRegionSound *, BSTArrayHeapAllocator>(BSTArray<TESRegionSound *, BSTArrayHeapAllocator> &) const;
template BSTArrayConstIterator<TESRegion *>::BSTArrayConstIterator(TESRegion *const *);
template BSTArrayIterator<TESRegion *>::BSTArrayIterator(TESRegion **);
template BSTSingletonSDM<PlayerRegionState, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<PlayerRegionState, BSTSingletonSDMOpStaticBuffer<PlayerRegionState>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<PlayerRegionState>::BSTSingletonSDMOpStaticBuffer();
template BSTArrayConstIterator<TESRegion *>::~BSTArrayConstIterator();
template BSTArrayIterator<TESRegion *>::~BSTArrayIterator();
template BSTSingletonSDM<PlayerRegionState, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<PlayerRegionState, BSTSingletonSDMOpStaticBuffer<PlayerRegionState>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<PlayerRegionState>::~BSTSingletonSDMOpStaticBuffer();
template bool BSTArrayConstIterator<TESRegion *>::operator!=(BSTArrayConstIterator<TESRegion *> const &) const;
template TESRegionSound *& BSTArray<TESRegionSound *, BSTArrayHeapAllocator>::operator[](unsigned int);
template TESRegion *& BSTArrayIterator<TESRegion *>::operator*() const;
template BSTArrayIterator<TESRegion *> & BSTArrayIterator<TESRegion *>::operator++();
template unsigned int BSTArray<TESRegion *, BSTArrayHeapAllocator>::Add(TESRegion *const &);
template unsigned int BSTArray<TESRegion *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<TESRegionSound *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template unsigned int BSTArray<TESRegionSound *, BSTArrayHeapAllocator>::QAllocSize() const;
template bool BSTArray<TESRegionSound *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template BSTArrayIterator<TESRegion *> BSTArray<TESRegion *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<TESRegion *> BSTArray<TESRegion *, BSTArrayHeapAllocator>::end();
