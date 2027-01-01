// The inline functions and templates of headers that the original's compiler wrote out for hclCompressibleLinkConstraintSetMxReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclCompressibleLinkConstraintSetMx;

#include "havok/cloth/cloth/constraint/compressiblelink/hclcompressiblelinkconstraintsetmx.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hclCompressibleLinkConstraintSetMx::Batch>(hclCompressibleLinkConstraintSetMx::Batch *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclCompressibleLinkConstraintSetMx::Single>(hclCompressibleLinkConstraintSetMx::Single *, int, hkTrait::TraitBool<0>);
template hkArray<hclCompressibleLinkConstraintSetMx::Batch, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclCompressibleLinkConstraintSetMx::Single, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclCompressibleLinkConstraintSetMx::Batch>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclCompressibleLinkConstraintSetMx::Single>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hclCompressibleLinkConstraintSetMx::Batch, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclCompressibleLinkConstraintSetMx::Single, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclCompressibleLinkConstraintSetMx::Batch>::~hkArrayBase();
template hkArrayBase<hclCompressibleLinkConstraintSetMx::Single>::~hkArrayBase();
template void hkArrayBase<hclCompressibleLinkConstraintSetMx::Batch>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclCompressibleLinkConstraintSetMx::Single>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclCompressibleLinkConstraintSetMx::Batch>::clear();
template void hkArrayBase<hclCompressibleLinkConstraintSetMx::Single>::clear();
template void hkArray<hclCompressibleLinkConstraintSetMx::Batch, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclCompressibleLinkConstraintSetMx::Single, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclCompressibleLinkConstraintSetMx::Batch>::getCapacity() const;
template int hkArrayBase<hclCompressibleLinkConstraintSetMx::Single>::getCapacity() const;
