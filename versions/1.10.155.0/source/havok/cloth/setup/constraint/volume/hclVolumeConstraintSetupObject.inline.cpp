// The inline functions and templates of headers that the original's compiler wrote out for hclVolumeConstraintSetupObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hclVolumeConstraint;
class __declspec(dllexport) hclVolumeConstraintMx;
#endif

#ifdef BETAVERSION
#include "havok/cloth/cloth/constraint/volume/hclvolumeconstraint.h"
#include "havok/cloth/cloth/constraint/volume/hclvolumeconstraintmx.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#endif

#ifdef BETAVERSION
template void hkArrayUtil::construct<hclVolumeConstraintMx::ApplyBatchData>(hclVolumeConstraintMx::ApplyBatchData *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hclVolumeConstraintMx::ApplySingleData>(hclVolumeConstraintMx::ApplySingleData *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hclVolumeConstraintMx::FrameBatchData>(hclVolumeConstraintMx::FrameBatchData *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hclVolumeConstraintMx::FrameSingleData>(hclVolumeConstraintMx::FrameSingleData *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hclVolumeConstraint::ApplyData>(hclVolumeConstraint::ApplyData *, int, hclVolumeConstraint::ApplyData const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hclVolumeConstraint::FrameData>(hclVolumeConstraint::FrameData *, int, hclVolumeConstraint::FrameData const &, hkTrait::TraitBool<0>);
template hclVolumeConstraint::ApplyData const * hkAddByteOffsetConst<hclVolumeConstraint::ApplyData>(hclVolumeConstraint::ApplyData const *, __int64);
template hclVolumeConstraint::FrameData const * hkAddByteOffsetConst<hclVolumeConstraint::FrameData>(hclVolumeConstraint::FrameData const *, __int64);
template hclVolumeConstraintMx::ApplyBatchData & hkArrayBase<hclVolumeConstraintMx::ApplyBatchData>::operator[](int);
template hclVolumeConstraintMx::ApplySingleData & hkArrayBase<hclVolumeConstraintMx::ApplySingleData>::operator[](int);
template hclVolumeConstraintMx::FrameBatchData & hkArrayBase<hclVolumeConstraintMx::FrameBatchData>::operator[](int);
template hclVolumeConstraint::FrameData & hkArrayBase<hclVolumeConstraint::FrameData>::operator[](int);
template hclVolumeConstraintMx::FrameSingleData & hkArrayBase<hclVolumeConstraintMx::FrameSingleData>::operator[](int);
template void hkArrayBase<hclVolumeConstraint::ApplyData>::_pushBack(hkMemoryAllocator &, hclVolumeConstraint::ApplyData const &);
template void hkArrayBase<hclVolumeConstraint::FrameData>::_pushBack(hkMemoryAllocator &, hclVolumeConstraint::FrameData const &);
template hkResult hkArrayBase<hclVolumeConstraintMx::ApplyBatchData>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hclVolumeConstraintMx::ApplySingleData>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hclVolumeConstraintMx::FrameBatchData>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hclVolumeConstraintMx::FrameSingleData>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hclVolumeConstraintMx::ApplyBatchData>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hclVolumeConstraintMx::ApplySingleData>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hclVolumeConstraintMx::FrameBatchData>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hclVolumeConstraintMx::FrameSingleData>::_setSize(hkMemoryAllocator &, int);
template void hkArray<hclVolumeConstraint::ApplyData, hkContainerHeapAllocator>::pushBack(hclVolumeConstraint::ApplyData const &);
template void hkArray<hclVolumeConstraint::FrameData, hkContainerHeapAllocator>::pushBack(hclVolumeConstraint::FrameData const &);
template void hkArray<hclVolumeConstraintMx::ApplyBatchData, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hclVolumeConstraintMx::ApplySingleData, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hclVolumeConstraintMx::FrameBatchData, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hclVolumeConstraintMx::FrameSingleData, hkContainerHeapAllocator>::setSize(int);
#endif
