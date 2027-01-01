// The inline functions and templates of headers that the original's compiler wrote out for hclBoneSpaceMeshMeshDeformOperatorCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclBoneSpaceDeformer;

#include <xmmintrin.h>
#include "havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclbonespacemeshmeshdeformoperator.h"
#include "havok/cloth/cloth/operator/deformer/bonespacedeformer/hclbonespacedeformer.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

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
template struct EmitConversion<hkEnum<hclBoneSpaceMeshMeshDeformOperator::ScaleNormalBehaviour, unsigned int>, hclBoneSpaceMeshMeshDeformOperator::ScaleNormalBehaviour>;
