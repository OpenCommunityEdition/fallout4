// The inline functions and templates of headers that the original's compiler wrote out for hclSimpleMeshBoneDeformOperatorCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/operator/meshbonedeform/hclsimplemeshbonedeformoperator.h"
#include "havok/source/common/base/container/array/hkarray.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template hkMatrix4f * hkAddByteOffset<hkMatrix4f>(hkMatrix4f *, __int64);
template hkArray<hclSimpleMeshBoneDeformOperator::TriangleBonePair, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclSimpleMeshBoneDeformOperator::TriangleBonePair>::hkArrayBase();
template hclSimpleMeshBoneDeformOperator::TriangleBonePair const & hkArrayBase<hclSimpleMeshBoneDeformOperator::TriangleBonePair>::operator[](int) const;
template int hkArrayBase<hclSimpleMeshBoneDeformOperator::TriangleBonePair>::getSize() const;
