// The inline functions and templates of headers that the original's compiler wrote out for hclTransformSetUsageTracker.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/cloth/cloth/transformset/usage/hcltransformsetusagetracker.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/cloth/cloth/state/hclclothstate.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hclTransformSetUsageTracker::ComponentTransformTrackers>(hclTransformSetUsageTracker::ComponentTransformTrackers *, int, hkTrait::TraitBool<0>);
template hkArray<hclTransformSetUsageTracker::ComponentTransformTrackers, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclTransformSetUsageTracker::ComponentTransformTrackers>::hkArrayBase();
template hkArray<hclTransformSetUsageTracker::ComponentTransformTrackers, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclTransformSetUsageTracker::ComponentTransformTrackers>::~hkArrayBase();
template hclTransformSetUsageTracker::ComponentTransformTrackers & hkArrayBase<hclTransformSetUsageTracker::ComponentTransformTrackers>::operator[](int);
template hclTransformSetUsageTracker::ComponentTransformTrackers const & hkArrayBase<hclTransformSetUsageTracker::ComponentTransformTrackers>::operator[](int) const;
template hclClothState::TransformSetAccess & hkArrayBase<hclClothState::TransformSetAccess>::operator[](int);
template void hkArrayBase<hclTransformSetUsageTracker::ComponentTransformTrackers>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hclTransformSetUsageTracker::ComponentTransformTrackers>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hclTransformSetUsageTracker::ComponentTransformTrackers>::clear();
template void hkArray<hclTransformSetUsageTracker::ComponentTransformTrackers, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclTransformSetUsageTracker::ComponentTransformTrackers>::getCapacity() const;
