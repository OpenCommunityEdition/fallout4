// The inline functions and templates of headers that the original's compiler wrote out for hclBoneSpaceSkinPNOperatorCpu.cpp, because its code used them.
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
template hkArray<hclBoneSpaceDeformer::LocalBlockPN, hkContainerHeapAllocator>::hkArray();
template hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPN, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclBoneSpaceDeformer::LocalBlockPN>::hkArrayBase();
template hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPN>::hkArrayBase();
template hclBoneSpaceDeformer::LocalBlockPN const * hkArrayBase<hclBoneSpaceDeformer::LocalBlockPN>::begin() const;
template hclBoneSpaceDeformer::LocalBlockUnpackedPN const * hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPN>::begin() const;
template int hkArrayBase<hclBoneSpaceDeformer::LocalBlockPN>::getSize() const;
