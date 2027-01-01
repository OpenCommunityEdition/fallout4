// The inline functions and templates of headers that the original's compiler wrote out for hkbBehaviorGraphData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/event/hkbeventinfo.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalue.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hkbEventInfo>(hkbEventInfo *, int, hkTrait::TraitBool<0>);
template void hkMemUtil::memCpyOneAligned<6, 2>(void *, void const *);
template hkArray<hkbVariableBounds, hkContainerHeapAllocator>::hkArray<hkbVariableBounds, hkContainerHeapAllocator>();
template hkArray<hkbEventInfo, hkContainerHeapAllocator>::hkArray<hkbEventInfo, hkContainerHeapAllocator>();
template hkArrayBase<hkbVariableBounds>::hkArrayBase<hkbVariableBounds>();
template hkArrayBase<hkbEventInfo>::hkArrayBase<hkbEventInfo>();
template hkArray<hkbVariableBounds, hkContainerHeapAllocator>::~hkArray<hkbVariableBounds, hkContainerHeapAllocator>();
template hkArray<hkbEventInfo, hkContainerHeapAllocator>::~hkArray<hkbEventInfo, hkContainerHeapAllocator>();
template hkArrayBase<hkbVariableBounds>::~hkArrayBase<hkbVariableBounds>();
template hkArrayBase<hkbEventInfo>::~hkArrayBase<hkbEventInfo>();
template void hkArrayBase<hkbVariableBounds>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbEventInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbEventInfo>::clear();
template void hkArray<hkbVariableBounds, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbEventInfo, hkContainerHeapAllocator>::clearAndDeallocate();
