// The inline functions and templates of headers that the original's compiler wrote out for hclBendLinkConstraintSetReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclBendLinkConstraintSet;

#include "havok/cloth/cloth/constraint/bendlink/hclbendlinkconstraintset.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hclBendLinkConstraintSet::Link>(hclBendLinkConstraintSet::Link *, int, hkTrait::TraitBool<0>);
template hkArray<hclBendLinkConstraintSet::Link, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclBendLinkConstraintSet::Link>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hclBendLinkConstraintSet::Link, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclBendLinkConstraintSet::Link>::~hkArrayBase();
template void hkArrayBase<hclBendLinkConstraintSet::Link>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclBendLinkConstraintSet::Link>::clear();
template void hkArray<hclBendLinkConstraintSet::Link, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclBendLinkConstraintSet::Link>::getCapacity() const;
