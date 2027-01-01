// The inline functions and templates of headers that the original's compiler wrote out for hclVolumeConstraintMxCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclVolumeConstraintMxInstanceData;
class __declspec(dllexport) hkVector4f;

#include <xmmintrin.h>
#include "havok/cloth/cloth/constraint/volume/hclvolumeconstraintmx.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.inl"
#include "havok/common/base/math/vector/mx/hkmxvectorutil.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
void (*phkMath_forcePrefetch_512)(const void *) = &hkMath::forcePrefetch<512>;
template hclVolumeConstraintMx::ApplyBatchData const * hkAddByteOffsetConst<hclVolumeConstraintMx::ApplyBatchData>(hclVolumeConstraintMx::ApplyBatchData const *, __int64);
template hclVolumeConstraintMx::FrameBatchData const * hkAddByteOffsetConst<hclVolumeConstraintMx::FrameBatchData>(hclVolumeConstraintMx::FrameBatchData const *, __int64);
template void hkMxVectorf<4>::setScalarBroadcast<1>(hkMxVectorf<4> const &);
template void hkMxVectorf<4>::setScalarBroadcast<2>(hkMxVectorf<4> const &);
template void hkMxVectorf<4>::setScalarBroadcast<0>(hkMxVectorf<4> const &);
template hkArray<hclVolumeConstraintMx::ApplyBatchData, hkContainerHeapAllocator>::hkArray();
template hkArray<hclVolumeConstraintMx::ApplySingleData, hkContainerHeapAllocator>::hkArray();
template hkArray<hclVolumeConstraintMx::FrameBatchData, hkContainerHeapAllocator>::hkArray();
template hkArray<hclVolumeConstraintMx::FrameSingleData, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclVolumeConstraintMx::ApplyBatchData>::hkArrayBase();
template hkArrayBase<hclVolumeConstraintMx::ApplySingleData>::hkArrayBase();
template hkArrayBase<hclVolumeConstraintMx::FrameBatchData>::hkArrayBase();
template hkArrayBase<hclVolumeConstraintMx::FrameSingleData>::hkArrayBase();
template void hkMxVectorf_Implementation::setScalarBroadcastH<1, 1>::apply(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::setScalarBroadcastH<1, 2>::apply(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::setScalarBroadcastH<1, 0>::apply(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::setScalarBroadcastH<2, 1>::apply(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::setScalarBroadcastH<2, 2>::apply(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::setScalarBroadcastH<2, 0>::apply(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::setScalarBroadcastH<3, 1>::apply(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::setScalarBroadcastH<3, 2>::apply(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::setScalarBroadcastH<3, 0>::apply(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::setScalarBroadcastH<4, 1>::apply(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::setScalarBroadcastH<4, 2>::apply(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::setScalarBroadcastH<4, 0>::apply(hkVector4f *, hkVector4f const *);
template hclVolumeConstraintMx::ApplyBatchData const * hkArrayBase<hclVolumeConstraintMx::ApplyBatchData>::begin() const;
template hclVolumeConstraintMx::FrameBatchData const * hkArrayBase<hclVolumeConstraintMx::FrameBatchData>::begin() const;
template int hkArrayBase<hclVolumeConstraintMx::ApplyBatchData>::getSize() const;
template int hkArrayBase<hclVolumeConstraintMx::ApplySingleData>::getSize() const;
template int hkArrayBase<hclVolumeConstraintMx::FrameBatchData>::getSize() const;
template int hkArrayBase<hclVolumeConstraintMx::FrameSingleData>::getSize() const;

template void hkMxVectorf_Implementation::setMulH<4>(hkVector4f *, hkVector4f const *, hkVector4f const *);
template void hkMxVectorf<4>::setMul(hkMxVectorf<4> const &, hkMxVectorf<4> const &);
