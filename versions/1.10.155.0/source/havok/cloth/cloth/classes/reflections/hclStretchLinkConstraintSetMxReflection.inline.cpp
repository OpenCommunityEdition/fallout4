// The inline functions and templates of headers that the original's compiler wrote out for hclStretchLinkConstraintSetMxReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclStretchLinkConstraintSetMx;

#include "havok/cloth/cloth/constraint/stretchlink/hclstretchlinkconstraintsetmx.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hclStretchLinkConstraintSetMx::Batch>(hclStretchLinkConstraintSetMx::Batch *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclStretchLinkConstraintSetMx::Single>(hclStretchLinkConstraintSetMx::Single *, int, hkTrait::TraitBool<0>);
template hkArray<hclStretchLinkConstraintSetMx::Batch, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclStretchLinkConstraintSetMx::Single, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclStretchLinkConstraintSetMx::Batch>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclStretchLinkConstraintSetMx::Single>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hclStretchLinkConstraintSetMx::Batch, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclStretchLinkConstraintSetMx::Single, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclStretchLinkConstraintSetMx::Batch>::~hkArrayBase();
template hkArrayBase<hclStretchLinkConstraintSetMx::Single>::~hkArrayBase();
template void hkArrayBase<hclStretchLinkConstraintSetMx::Batch>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclStretchLinkConstraintSetMx::Single>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclStretchLinkConstraintSetMx::Batch>::clear();
template void hkArrayBase<hclStretchLinkConstraintSetMx::Single>::clear();
template void hkArray<hclStretchLinkConstraintSetMx::Batch, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclStretchLinkConstraintSetMx::Single, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclStretchLinkConstraintSetMx::Batch>::getCapacity() const;
template int hkArrayBase<hclStretchLinkConstraintSetMx::Single>::getCapacity() const;
