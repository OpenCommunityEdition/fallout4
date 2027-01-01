// The inline functions and templates of headers that the original's compiler wrote out for hclBendLinkConstraintSetMxReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclBendLinkConstraintSetMx;

#include "havok/cloth/cloth/constraint/bendlink/hclbendlinkconstraintsetmx.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hclBendLinkConstraintSetMx::Batch>(hclBendLinkConstraintSetMx::Batch *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclBendLinkConstraintSetMx::Single>(hclBendLinkConstraintSetMx::Single *, int, hkTrait::TraitBool<0>);
template hkArray<hclBendLinkConstraintSetMx::Batch, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclBendLinkConstraintSetMx::Single, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclBendLinkConstraintSetMx::Batch>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclBendLinkConstraintSetMx::Single>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hclBendLinkConstraintSetMx::Batch, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclBendLinkConstraintSetMx::Single, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclBendLinkConstraintSetMx::Batch>::~hkArrayBase();
template hkArrayBase<hclBendLinkConstraintSetMx::Single>::~hkArrayBase();
template void hkArrayBase<hclBendLinkConstraintSetMx::Batch>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclBendLinkConstraintSetMx::Single>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclBendLinkConstraintSetMx::Batch>::clear();
template void hkArrayBase<hclBendLinkConstraintSetMx::Single>::clear();
template void hkArray<hclBendLinkConstraintSetMx::Batch, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclBendLinkConstraintSetMx::Single, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclBendLinkConstraintSetMx::Batch>::getCapacity() const;
template int hkArrayBase<hclBendLinkConstraintSetMx::Single>::getCapacity() const;
