// The inline functions and templates of headers that the original's compiler wrote out for hclStandardLinkConstraintSetMxReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclStandardLinkConstraintSetMx;

#include "havok/cloth/cloth/constraint/standardlink/hclstandardlinkconstraintsetmx.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hclStandardLinkConstraintSetMx::Batch>(hclStandardLinkConstraintSetMx::Batch *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclStandardLinkConstraintSetMx::Single>(hclStandardLinkConstraintSetMx::Single *, int, hkTrait::TraitBool<0>);
template hkArray<hclStandardLinkConstraintSetMx::Batch, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclStandardLinkConstraintSetMx::Single, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclStandardLinkConstraintSetMx::Batch>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclStandardLinkConstraintSetMx::Single>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hclStandardLinkConstraintSetMx::Batch, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclStandardLinkConstraintSetMx::Single, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclStandardLinkConstraintSetMx::Batch>::~hkArrayBase();
template hkArrayBase<hclStandardLinkConstraintSetMx::Single>::~hkArrayBase();
template void hkArrayBase<hclStandardLinkConstraintSetMx::Batch>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclStandardLinkConstraintSetMx::Single>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclStandardLinkConstraintSetMx::Batch>::clear();
template void hkArrayBase<hclStandardLinkConstraintSetMx::Single>::clear();
template void hkArray<hclStandardLinkConstraintSetMx::Batch, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclStandardLinkConstraintSetMx::Single, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclStandardLinkConstraintSetMx::Batch>::getCapacity() const;
template int hkArrayBase<hclStandardLinkConstraintSetMx::Single>::getCapacity() const;
