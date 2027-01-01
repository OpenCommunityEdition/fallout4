// The inline functions and templates of headers that the original's compiler wrote out for hclSimpleMeshBoneDeformOperatorCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/source/cloth/cloth/operator/meshbonedeform/hclsimplemeshbonedeformoperator.h"
#include "havok/source/common/base/container/array/hkarray.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template hkMatrix4f * hkAddByteOffset<hkMatrix4f>(hkMatrix4f *, __int64);
template hkArray<hclSimpleMeshBoneDeformOperator::TriangleBonePair, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclSimpleMeshBoneDeformOperator::TriangleBonePair>::hkArrayBase();
template hclSimpleMeshBoneDeformOperator::TriangleBonePair const & hkArrayBase<hclSimpleMeshBoneDeformOperator::TriangleBonePair>::operator[](int) const;
template int hkArrayBase<hclSimpleMeshBoneDeformOperator::TriangleBonePair>::getSize() const;

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
#endif
