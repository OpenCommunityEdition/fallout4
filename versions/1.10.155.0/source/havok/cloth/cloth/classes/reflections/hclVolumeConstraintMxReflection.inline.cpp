// The inline functions and templates of headers that the original's compiler wrote out for hclVolumeConstraintMxReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclVolumeConstraintMx;

#include "havok/cloth/cloth/constraint/volume/hclvolumeconstraintmx.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hclVolumeConstraintMx::ApplyBatchData>(hclVolumeConstraintMx::ApplyBatchData *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclVolumeConstraintMx::ApplySingleData>(hclVolumeConstraintMx::ApplySingleData *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclVolumeConstraintMx::FrameBatchData>(hclVolumeConstraintMx::FrameBatchData *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclVolumeConstraintMx::FrameSingleData>(hclVolumeConstraintMx::FrameSingleData *, int, hkTrait::TraitBool<0>);
template hkArray<hclVolumeConstraintMx::ApplyBatchData, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclVolumeConstraintMx::ApplySingleData, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclVolumeConstraintMx::FrameBatchData, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclVolumeConstraintMx::FrameSingleData, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclVolumeConstraintMx::ApplyBatchData>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclVolumeConstraintMx::ApplySingleData>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclVolumeConstraintMx::FrameBatchData>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclVolumeConstraintMx::FrameSingleData>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hclVolumeConstraintMx::ApplyBatchData, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclVolumeConstraintMx::ApplySingleData, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclVolumeConstraintMx::FrameBatchData, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclVolumeConstraintMx::FrameSingleData, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclVolumeConstraintMx::ApplyBatchData>::~hkArrayBase();
template hkArrayBase<hclVolumeConstraintMx::ApplySingleData>::~hkArrayBase();
template hkArrayBase<hclVolumeConstraintMx::FrameBatchData>::~hkArrayBase();
template hkArrayBase<hclVolumeConstraintMx::FrameSingleData>::~hkArrayBase();
template void hkArrayBase<hclVolumeConstraintMx::ApplyBatchData>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclVolumeConstraintMx::ApplySingleData>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclVolumeConstraintMx::FrameBatchData>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclVolumeConstraintMx::FrameSingleData>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclVolumeConstraintMx::ApplyBatchData>::clear();
template void hkArrayBase<hclVolumeConstraintMx::ApplySingleData>::clear();
template void hkArrayBase<hclVolumeConstraintMx::FrameBatchData>::clear();
template void hkArrayBase<hclVolumeConstraintMx::FrameSingleData>::clear();
template void hkArray<hclVolumeConstraintMx::ApplyBatchData, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclVolumeConstraintMx::ApplySingleData, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclVolumeConstraintMx::FrameBatchData, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclVolumeConstraintMx::FrameSingleData, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclVolumeConstraintMx::ApplyBatchData>::getCapacity() const;
template int hkArrayBase<hclVolumeConstraintMx::ApplySingleData>::getCapacity() const;
template int hkArrayBase<hclVolumeConstraintMx::FrameBatchData>::getCapacity() const;
template int hkArrayBase<hclVolumeConstraintMx::FrameSingleData>::getCapacity() const;
