// The inline functions and templates of headers that the original's compiler wrote out for hclBendStiffnessConstraintSetReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclBendStiffnessConstraintSet;

#include "havok/cloth/cloth/constraint/bendstiffness/hclbendstiffnessconstraintset.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hclBendStiffnessConstraintSet::Link>(hclBendStiffnessConstraintSet::Link *, int, hkTrait::TraitBool<0>);
template hkArray<hclBendStiffnessConstraintSet::Link, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclBendStiffnessConstraintSet::Link>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hclBendStiffnessConstraintSet::Link, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclBendStiffnessConstraintSet::Link>::~hkArrayBase();
template void hkArrayBase<hclBendStiffnessConstraintSet::Link>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclBendStiffnessConstraintSet::Link>::clear();
template void hkArray<hclBendStiffnessConstraintSet::Link, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclBendStiffnessConstraintSet::Link>::getCapacity() const;
