// The inline functions and templates of headers that the original's compiler wrote out for hkbEventsFromRangeModifierReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkbEventRangeData;
class __declspec(dllexport) hkbEventRangeDataArray;
class __declspec(dllexport) hkbEventsFromRangeModifier;

#include "havok/behavior/behavior/modifier/eventsfromrange/hkbeventsfromrangemodifier.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template void hkArrayUtil::destruct<hkbEventRangeData>(hkbEventRangeData *, int, hkTrait::TraitBool<0>);
template hkArray<hkbEventRangeData, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbEventRangeData>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkEnum<hkbEventRangeData::EventRangeMode, signed char>::hkEnum();
template hkArray<hkbEventRangeData, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbEventRangeData>::~hkArrayBase();
template void hkArrayBase<hkbEventRangeData>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbEventRangeData>::clear();
template void hkArray<hkbEventRangeData, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkbEventRangeData>::getCapacity() const;
