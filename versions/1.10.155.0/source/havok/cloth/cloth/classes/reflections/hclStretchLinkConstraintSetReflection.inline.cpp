// The inline functions and templates of headers that the original's compiler wrote out for hclStretchLinkConstraintSetReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclStretchLinkConstraintSet;

#include "havok/cloth/cloth/constraint/stretchlink/hclstretchlinkconstraintset.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hclStretchLinkConstraintSet::Link>(hclStretchLinkConstraintSet::Link *, int, hkTrait::TraitBool<0>);
template hkArray<hclStretchLinkConstraintSet::Link, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclStretchLinkConstraintSet::Link>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hclStretchLinkConstraintSet::Link, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclStretchLinkConstraintSet::Link>::~hkArrayBase();
template void hkArrayBase<hclStretchLinkConstraintSet::Link>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclStretchLinkConstraintSet::Link>::clear();
template void hkArray<hclStretchLinkConstraintSet::Link, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclStretchLinkConstraintSet::Link>::getCapacity() const;
