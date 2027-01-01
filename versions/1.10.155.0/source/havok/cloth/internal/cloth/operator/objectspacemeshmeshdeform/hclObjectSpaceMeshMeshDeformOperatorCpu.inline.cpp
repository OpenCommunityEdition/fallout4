// The inline functions and templates of headers that the original's compiler wrote out for hclObjectSpaceMeshMeshDeformOperatorCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclObjectSpaceDeformer;

#include "havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformer.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/common/base/container/array/hkarray.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template hkArray<hclObjectSpaceDeformer::FourBlendEntryBlock, hkContainerHeapAllocator>::hkArray();
template hkArray<hclObjectSpaceDeformer::OneBlendEntryBlock, hkContainerHeapAllocator>::hkArray();
template hkArray<hclObjectSpaceDeformer::ThreeBlendEntryBlock, hkContainerHeapAllocator>::hkArray();
template hkArray<hclObjectSpaceDeformer::TwoBlendEntryBlock, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclObjectSpaceDeformer::FourBlendEntryBlock>::hkArrayBase();
template hkArrayBase<hclObjectSpaceDeformer::OneBlendEntryBlock>::hkArrayBase();
template hkArrayBase<hclObjectSpaceDeformer::ThreeBlendEntryBlock>::hkArrayBase();
template hkArrayBase<hclObjectSpaceDeformer::TwoBlendEntryBlock>::hkArrayBase();

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
#endif
