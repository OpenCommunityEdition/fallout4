// The inline functions and templates of headers that the original's compiler wrote out for hclLocalRangeConstraintSetReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclLocalRangeConstraintSet;

#include "havok/cloth/cloth/constraint/localrange/hcllocalrangeconstraintset.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template void hkArrayUtil::destruct<hclLocalRangeConstraintSet::LocalConstraint>(hclLocalRangeConstraintSet::LocalConstraint *, int, hkTrait::TraitBool<0>);
template hkArray<hclLocalRangeConstraintSet::LocalConstraint, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclLocalRangeConstraintSet::LocalConstraint>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkEnum<hclLocalRangeConstraintSet::ShapeType, unsigned int>::hkEnum();
template hkArray<hclLocalRangeConstraintSet::LocalConstraint, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclLocalRangeConstraintSet::LocalConstraint>::~hkArrayBase();
template void hkArrayBase<hclLocalRangeConstraintSet::LocalConstraint>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclLocalRangeConstraintSet::LocalConstraint>::clear();
template void hkArray<hclLocalRangeConstraintSet::LocalConstraint, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclLocalRangeConstraintSet::LocalConstraint>::getCapacity() const;
