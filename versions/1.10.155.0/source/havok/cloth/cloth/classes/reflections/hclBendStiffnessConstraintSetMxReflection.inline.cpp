// The inline functions and templates of headers that the original's compiler wrote out for hclBendStiffnessConstraintSetMxReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclBendStiffnessConstraintSetMx;

#include "havok/cloth/cloth/constraint/bendstiffness/hclbendstiffnessconstraintsetmx.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hclBendStiffnessConstraintSetMx::Batch>(hclBendStiffnessConstraintSetMx::Batch *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclBendStiffnessConstraintSetMx::Single>(hclBendStiffnessConstraintSetMx::Single *, int, hkTrait::TraitBool<0>);
template hkArray<hclBendStiffnessConstraintSetMx::Batch, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclBendStiffnessConstraintSetMx::Single, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclBendStiffnessConstraintSetMx::Batch>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclBendStiffnessConstraintSetMx::Single>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hclBendStiffnessConstraintSetMx::Batch, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclBendStiffnessConstraintSetMx::Single, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclBendStiffnessConstraintSetMx::Batch>::~hkArrayBase();
template hkArrayBase<hclBendStiffnessConstraintSetMx::Single>::~hkArrayBase();
template void hkArrayBase<hclBendStiffnessConstraintSetMx::Batch>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclBendStiffnessConstraintSetMx::Single>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclBendStiffnessConstraintSetMx::Batch>::clear();
template void hkArrayBase<hclBendStiffnessConstraintSetMx::Single>::clear();
template void hkArray<hclBendStiffnessConstraintSetMx::Batch, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclBendStiffnessConstraintSetMx::Single, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclBendStiffnessConstraintSetMx::Batch>::getCapacity() const;
template int hkArrayBase<hclBendStiffnessConstraintSetMx::Single>::getCapacity() const;
