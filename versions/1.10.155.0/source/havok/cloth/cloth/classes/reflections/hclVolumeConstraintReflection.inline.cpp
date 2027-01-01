// The inline functions and templates of headers that the original's compiler wrote out for hclVolumeConstraintReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclVolumeConstraint;

#include "havok/cloth/cloth/constraint/volume/hclvolumeconstraint.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hclVolumeConstraint::ApplyData>(hclVolumeConstraint::ApplyData *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclVolumeConstraint::FrameData>(hclVolumeConstraint::FrameData *, int, hkTrait::TraitBool<0>);
template hkArray<hclVolumeConstraint::ApplyData, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclVolumeConstraint::FrameData, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclVolumeConstraint::ApplyData>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclVolumeConstraint::FrameData>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hclVolumeConstraint::ApplyData, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclVolumeConstraint::FrameData, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclVolumeConstraint::ApplyData>::~hkArrayBase();
template hkArrayBase<hclVolumeConstraint::FrameData>::~hkArrayBase();
template void hkArrayBase<hclVolumeConstraint::ApplyData>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclVolumeConstraint::FrameData>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclVolumeConstraint::ApplyData>::clear();
template void hkArrayBase<hclVolumeConstraint::FrameData>::clear();
template void hkArray<hclVolumeConstraint::ApplyData, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclVolumeConstraint::FrameData, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclVolumeConstraint::ApplyData>::getCapacity() const;
template int hkArrayBase<hclVolumeConstraint::FrameData>::getCapacity() const;
