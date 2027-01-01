// The inline functions and templates of headers that the original's compiler wrote out for hkbBehaviorGraphDataReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/event/hkbeventinfo.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalue.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkArray<hkbVariableBounds, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbEventInfo, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbVariableBounds>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbEventInfo>::hkArrayBase(hkFinishLoadedObjectFlag);
