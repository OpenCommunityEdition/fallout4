// The inline functions and templates of headers that the original's compiler wrote out for hclObjectSpaceMeshMeshDeformOperatorCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclObjectSpaceDeformer;

#include <xmmintrin.h>
#include "havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformer.h"
#include "havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclobjectspacemeshmeshdeformoperator.h"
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
template hkArray<hclObjectSpaceDeformer::FourBlendEntryBlock, hkContainerHeapAllocator>::hkArray();
template hkArray<hclObjectSpaceDeformer::OneBlendEntryBlock, hkContainerHeapAllocator>::hkArray();
template hkArray<hclObjectSpaceDeformer::ThreeBlendEntryBlock, hkContainerHeapAllocator>::hkArray();
template hkArray<hclObjectSpaceDeformer::TwoBlendEntryBlock, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclObjectSpaceDeformer::FourBlendEntryBlock>::hkArrayBase();
template hkArrayBase<hclObjectSpaceDeformer::OneBlendEntryBlock>::hkArrayBase();
template hkArrayBase<hclObjectSpaceDeformer::ThreeBlendEntryBlock>::hkArrayBase();
template hkArrayBase<hclObjectSpaceDeformer::TwoBlendEntryBlock>::hkArrayBase();
template struct EmitConversion<hkEnum<hclObjectSpaceMeshMeshDeformOperator::ScaleNormalBehaviour, unsigned int>, hclObjectSpaceMeshMeshDeformOperator::ScaleNormalBehaviour>;
