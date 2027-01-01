// The inline functions and templates of headers that the original's compiler wrote out for hclBoneSpaceSkinPOperatorCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclBufferUtils;
class __declspec(dllexport) hkMatrix4f;

#include "havok/cloth/cloth/buffer/utils/hclbufferutils.h"
#include "havok/cloth/cloth/operator/deformer/bonespacedeformer/hclbonespacedeformer.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/source/common/base/container/array/hkarray.h"

void (*phkMath_prefetch128)(const void *) = &hkMath::prefetch128;
void (*phkMath_forcePrefetch_512)(const void *) = &hkMath::forcePrefetch<512>;
void (*phkMath_forcePrefetch_48)(const void *) = &hkMath::forcePrefetch<48>;
void (*phkMath_forcePrefetch_64)(const void *) = &hkMath::forcePrefetch<64>;
template hkArray<hclBoneSpaceDeformer::LocalBlockP, hkContainerHeapAllocator>::hkArray();
template hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedP, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclBoneSpaceDeformer::LocalBlockP>::hkArrayBase();
template hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedP>::hkArrayBase();
template hclBoneSpaceDeformer::FourBlendEntryBlock const * hkArrayBase<hclBoneSpaceDeformer::FourBlendEntryBlock>::begin() const;
template hclBoneSpaceDeformer::LocalBlockP const * hkArrayBase<hclBoneSpaceDeformer::LocalBlockP>::begin() const;
template hclBoneSpaceDeformer::LocalBlockUnpackedP const * hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedP>::begin() const;
template hclBoneSpaceDeformer::OneBlendEntryBlock const * hkArrayBase<hclBoneSpaceDeformer::OneBlendEntryBlock>::begin() const;
template hclBoneSpaceDeformer::ThreeBlendEntryBlock const * hkArrayBase<hclBoneSpaceDeformer::ThreeBlendEntryBlock>::begin() const;
template hclBoneSpaceDeformer::TwoBlendEntryBlock const * hkArrayBase<hclBoneSpaceDeformer::TwoBlendEntryBlock>::begin() const;
template int hkArrayBase<hclBoneSpaceDeformer::LocalBlockP>::getSize() const;
