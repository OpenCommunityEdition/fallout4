// The inline functions and templates of headers that the original's compiler wrote out for hclBoneSpaceMeshMeshDeformOperatorCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclBoneSpaceDeformer;

#include <xmmintrin.h>
#include "havok/cloth/cloth/operator/deformer/bonespacedeformer/hclbonespacedeformer.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template hkArray<hclBoneSpaceDeformer::FourBlendEntryBlock, hkContainerHeapAllocator>::hkArray();
template hkArray<hclBoneSpaceDeformer::OneBlendEntryBlock, hkContainerHeapAllocator>::hkArray();
template hkArray<hclBoneSpaceDeformer::ThreeBlendEntryBlock, hkContainerHeapAllocator>::hkArray();
template hkArray<hclBoneSpaceDeformer::TwoBlendEntryBlock, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclBoneSpaceDeformer::FourBlendEntryBlock>::hkArrayBase();
template hkArrayBase<hclBoneSpaceDeformer::OneBlendEntryBlock>::hkArrayBase();
template hkArrayBase<hclBoneSpaceDeformer::ThreeBlendEntryBlock>::hkArrayBase();
template hkArrayBase<hclBoneSpaceDeformer::TwoBlendEntryBlock>::hkArrayBase();
