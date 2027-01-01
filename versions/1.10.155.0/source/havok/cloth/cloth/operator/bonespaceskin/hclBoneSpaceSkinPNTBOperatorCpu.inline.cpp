// The inline functions and templates of headers that the original's compiler wrote out for hclBoneSpaceSkinPNTBOperatorCpu.cpp, because its code used them.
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
template hkArray<hclBoneSpaceDeformer::LocalBlockPNTB, hkContainerHeapAllocator>::hkArray();
template hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclBoneSpaceDeformer::LocalBlockPNTB>::hkArrayBase();
template hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB>::hkArrayBase();
template hclBoneSpaceDeformer::LocalBlockPNTB const * hkArrayBase<hclBoneSpaceDeformer::LocalBlockPNTB>::begin() const;
template hclBoneSpaceDeformer::LocalBlockUnpackedPNTB const * hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB>::begin() const;
template int hkArrayBase<hclBoneSpaceDeformer::LocalBlockPNTB>::getSize() const;
