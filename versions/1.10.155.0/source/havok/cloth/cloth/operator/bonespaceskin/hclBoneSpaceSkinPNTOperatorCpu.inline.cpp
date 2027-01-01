// The inline functions and templates of headers that the original's compiler wrote out for hclBoneSpaceSkinPNTOperatorCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/cloth/cloth/operator/deformer/bonespacedeformer/hclbonespacedeformer.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/source/common/base/container/array/hkarray.h"

void (*phkMath_prefetch128)(const void *) = &hkMath::prefetch128;
void (*phkMath_forcePrefetch_512)(const void *) = &hkMath::forcePrefetch<512>;
void (*phkMath_forcePrefetch_48)(const void *) = &hkMath::forcePrefetch<48>;
void (*phkMath_forcePrefetch_64)(const void *) = &hkMath::forcePrefetch<64>;
template hkArray<hclBoneSpaceDeformer::LocalBlockPNT, hkContainerHeapAllocator>::hkArray();
template hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNT, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclBoneSpaceDeformer::LocalBlockPNT>::hkArrayBase();
template hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPNT>::hkArrayBase();
template hclBoneSpaceDeformer::LocalBlockPNT const * hkArrayBase<hclBoneSpaceDeformer::LocalBlockPNT>::begin() const;
template hclBoneSpaceDeformer::LocalBlockUnpackedPNT const * hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPNT>::begin() const;
template int hkArrayBase<hclBoneSpaceDeformer::LocalBlockPNT>::getSize() const;
