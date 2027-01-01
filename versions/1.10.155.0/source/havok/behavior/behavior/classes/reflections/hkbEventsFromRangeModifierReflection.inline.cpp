// The inline functions and templates of headers that the original's compiler wrote out for hkbEventsFromRangeModifierReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkbEventRangeData;
class __declspec(dllexport) hkbEventRangeDataArray;
class __declspec(dllexport) hkbEventsFromRangeModifier;

#include "havok/behavior/behavior/modifier/eventsfromrange/hkbeventsfromrangemodifier.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template hkArray<hkbEventRangeData, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbEventRangeData>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkEnum<hkbEventRangeData::EventRangeMode, signed char>::hkEnum<hkbEventRangeData::EventRangeMode, signed char>();
template hkArrayBase<hkbEventRangeData>::~hkArrayBase<hkbEventRangeData>();
template int hkArrayBase<hkbEventRangeData>::getCapacity() const;
