// The inline functions and templates of headers that the original's compiler wrote out for hclMeshMeshDeformOperatorCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/cloth/cloth/operator/meshmeshdeform/hclmeshmeshdeformoperator.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
void (*phkMath_prefetch128)(const void *) = &hkMath::prefetch128;
template hkVector4f const & hkVector4f::getConstant<19>();
template hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclMeshMeshDeformOperator::TriangleVertexPair>::hkArrayBase();
template hclMeshMeshDeformOperator::TriangleVertexPair const * hkArrayBase<hclMeshMeshDeformOperator::TriangleVertexPair>::begin() const;
