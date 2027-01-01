// The inline functions and templates of headers that the original's compiler wrote out for hclMeshMeshDeformOperatorCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) EmptyMeshMeshDeformOutput;

#include <xmmintrin.h>
#include "havok/cloth/cloth/operator/meshmeshdeform/hclmeshmeshdeformoperator.h"
#include "havok/cloth/internal/cloth/operator/meshmeshdeform/hclmeshmeshdeformoperatorgeneric.inl"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hkvector4f.h"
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
void (*phkMath_prefetch128)(const void *) = &hkMath::prefetch128;
template hkVector4f const & hkVector4f::getConstant<19>();
template hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclMeshMeshDeformOperator::TriangleVertexPair>::hkArrayBase();
template struct EmitConversion<hkEnum<hclMeshMeshDeformOperator::ScaleNormalBehaviour, unsigned int>, hclMeshMeshDeformOperator::ScaleNormalBehaviour>;
template hclMeshMeshDeformOperator::TriangleVertexPair const * hkArrayBase<hclMeshMeshDeformOperator::TriangleVertexPair>::begin() const;
