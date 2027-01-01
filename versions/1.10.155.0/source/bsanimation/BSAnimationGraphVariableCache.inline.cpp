// The inline functions and templates of headers that the original's compiler wrote out for BSAnimationGraphVariableCache.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bsanimationgraphvariablecache.h"
#include "bsanimation/bsanimationgraphvariablecache.local.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalue.h"

template unsigned int Find<AnimVariableCacheInfo, bool (AnimVariableCacheInfo const &, char const *), BSTArrayHeapAllocator, char const *>(BSTArray<AnimVariableCacheInfo, BSTArrayHeapAllocator> const &, char const *const &, unsigned int, bool (&)(AnimVariableCacheInfo const &, char const *));
template BSTArray<hkbVariableValue *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<AnimVariableCacheInfo, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<hkbVariableValue *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<AnimVariableCacheInfo, BSTArrayHeapAllocator>::~BSTArray();
template hkbVariableValue *& BSTArray<hkbVariableValue *, BSTArrayHeapAllocator>::operator[](unsigned int);
template AnimVariableCacheInfo & BSTArray<AnimVariableCacheInfo, BSTArrayHeapAllocator>::operator[](unsigned int);
template AnimVariableCacheInfo const & BSTArray<AnimVariableCacheInfo, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template unsigned int BSTArray<AnimVariableCacheInfo, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<hkbVariableValue *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<AnimVariableCacheInfo, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<hkbVariableValue *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<hkbVariableValue *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<AnimVariableCacheInfo, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<AnimVariableCacheInfo, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template unsigned int BSTArray<AnimVariableCacheInfo, BSTArrayHeapAllocator>::QAllocSize() const;
template bool BSTArray<hkbVariableValue *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTArray<AnimVariableCacheInfo, BSTArrayHeapAllocator>::Swap(BSTArray<AnimVariableCacheInfo, BSTArrayHeapAllocator> &);
