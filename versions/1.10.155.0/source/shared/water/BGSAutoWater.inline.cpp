// The inline functions and templates of headers that the original's compiler wrote out for BGSAutoWater.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsmultiboundaabb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/water/bgsautowater.h"
#include "shared/water/bgsautowater.local.h"

template unsigned int BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>::Add<BSMultiBoundAABB *>(BSMultiBoundAABB *);
template void BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>::ConstructItems<BSMultiBoundAABB *>(unsigned int, unsigned int, BSMultiBoundAABB *);
template BSTArrayIterator<SubBound> ReverseRemoveAt<SubBound, BSTArrayHeapAllocator>(BSTArray<SubBound, BSTArrayHeapAllocator> &, BSTArrayIterator<SubBound>);
template BSTArray<SubBound, BSTArrayHeapAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<SubBound>::BSTArrayConstIterator(SubBound const *);
template BSTArrayConstIterator<SubBound>::BSTArrayConstIterator(BSTArrayConstIterator<SubBound> const &);
template BSTArrayIterator<SubBound>::BSTArrayIterator(SubBound *);
template BSTArrayIterator<SubBound>::BSTArrayIterator(BSTArrayIterator<SubBound> const &);
template BSTSingletonSDM<BGSAutoWater, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BGSAutoWater, BSTSingletonSDMOpStaticBuffer<BGSAutoWater>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BGSAutoWater>::BSTSingletonSDMOpStaticBuffer();
template NiPointer<BSMultiBoundAABB>::NiPointer(BSMultiBoundAABB *);
template BSTArray<SubBound, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<SubBound>::~BSTArrayConstIterator();
template BSTArrayIterator<SubBound>::~BSTArrayIterator();
template BSTSingletonSDM<BGSAutoWater, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BGSAutoWater, BSTSingletonSDMOpStaticBuffer<BGSAutoWater>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BGSAutoWater>::~BSTSingletonSDMOpStaticBuffer();
template NiPointer<BSMultiBoundAABB>::~NiPointer();
template BSTArrayIterator<SubBound> const & BSTArrayIterator<SubBound>::operator=(BSTArrayIterator<SubBound> const &);
template bool BSTArrayConstIterator<SubBound>::operator!=(BSTArrayConstIterator<SubBound> const &) const;
template SubBound * BSTArrayIterator<SubBound>::operator->() const;
template SubBound const & BSTArrayConstIterator<SubBound>::operator*() const;
template SubBound & BSTArrayIterator<SubBound>::operator*() const;
template BSTArrayConstIterator<SubBound> & BSTArrayConstIterator<SubBound>::operator++();
template BSTArrayIterator<SubBound> & BSTArrayIterator<SubBound>::operator++();
template BSTArrayIterator<SubBound> & BSTArrayIterator<SubBound>::operator--();
template BSMultiBoundAABB * NiPointer<BSMultiBoundAABB>::Acquire(BSMultiBoundAABB *);
template unsigned int BSTArray<SubBound, BSTArrayHeapAllocator>::Add(SubBound &&);
template unsigned int BSTArray<SubBound, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<SubBound, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<SubBound, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<SubBound, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<SubBound>);
template bool BSTArray<SubBound, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTArray<SubBound, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template BSTArrayIterator<SubBound> BSTArray<SubBound, BSTArrayHeapAllocator>::RBegin();
template BSTArrayIterator<SubBound> BSTArray<SubBound, BSTArrayHeapAllocator>::REnd();
template void NiPointer<BSMultiBoundAABB>::Release(BSMultiBoundAABB *);
template void BSTArray<SubBound, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<SubBound> BSTArray<SubBound, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<SubBound>);
template BSTArrayIterator<SubBound> BSTArray<SubBound, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<SubBound> BSTArray<SubBound, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<SubBound> BSTArray<SubBound, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<SubBound> BSTArray<SubBound, BSTArrayHeapAllocator>::end() const;
