// The inline functions and templates of headers that the original's compiler wrote out for hclTransformSetUsageTracker.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/cloth/cloth/transformset/usage/hcltransformsetusagetracker.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/state/hclclothstate.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkArray<hclTransformSetUsageTracker::ComponentTransformTrackers, hkContainerHeapAllocator>::hkArray<hclTransformSetUsageTracker::ComponentTransformTrackers, hkContainerHeapAllocator>();
template hkArrayBase<hclTransformSetUsageTracker::ComponentTransformTrackers>::hkArrayBase<hclTransformSetUsageTracker::ComponentTransformTrackers>();
template hkArrayBase<hclTransformSetUsageTracker::ComponentTransformTrackers>::~hkArrayBase<hclTransformSetUsageTracker::ComponentTransformTrackers>();
template hclTransformSetUsageTracker::ComponentTransformTrackers & hkArrayBase<hclTransformSetUsageTracker::ComponentTransformTrackers>::operator[](int);
template hclTransformSetUsageTracker::ComponentTransformTrackers const & hkArrayBase<hclTransformSetUsageTracker::ComponentTransformTrackers>::operator[](int) const;
template hclClothState::TransformSetAccess & hkArrayBase<hclClothState::TransformSetAccess>::operator[](int);
template hkResult hkArrayBase<hclTransformSetUsageTracker::ComponentTransformTrackers>::_reserve(hkMemoryAllocator &, int);
template int hkArrayBase<hclTransformSetUsageTracker::ComponentTransformTrackers>::getCapacity() const;
