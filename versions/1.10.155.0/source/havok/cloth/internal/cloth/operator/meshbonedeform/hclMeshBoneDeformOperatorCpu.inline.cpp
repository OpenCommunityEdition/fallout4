// The inline functions and templates of headers that the original's compiler wrote out for hclMeshBoneDeformOperatorCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkMatrix4f;

#include <xmmintrin.h>
#include "havok/cloth/cloth/operator/meshbonedeform/hclmeshbonedeformoperator.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/source/common/base/container/array/hkarray.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
void (*phkMath_prefetch128)(const void *) = &hkMath::prefetch128;
template hkArray<hclMeshBoneDeformOperator::TriangleBonePair, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclMeshBoneDeformOperator::TriangleBonePair>::hkArrayBase();
template hclMeshBoneDeformOperator::TriangleBonePair const & hkArrayBase<hclMeshBoneDeformOperator::TriangleBonePair>::operator[](int) const;
