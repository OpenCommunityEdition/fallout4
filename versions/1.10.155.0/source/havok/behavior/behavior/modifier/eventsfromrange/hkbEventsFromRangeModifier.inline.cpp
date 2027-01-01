// The inline functions and templates of headers that the original's compiler wrote out for hkbEventsFromRangeModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbEventsFromRangeModifier;

#include "havok/behavior/behavior/modifier/eventsfromrange/hkbeventsfromrangemodifier.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

template void hkArrayUtil::construct<hkBool>(hkBool *, int, hkTrait::TraitBool<1>);
template hkArray<hkbEventRangeData, hkContainerHeapAllocator>::hkArray<hkbEventRangeData, hkContainerHeapAllocator>();
template hkArrayBase<hkbEventRangeData>::hkArrayBase<hkbEventRangeData>();
template hkRefPtr<hkbEventRangeDataArray>::hkRefPtr(hkRefPtr<hkbEventRangeDataArray> const &);
template hkRefPtr<hkbEventRangeDataArray>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkbEventRangeDataArray>::hkRefPtr<hkbEventRangeDataArray>();
template hkRefPtr<hkbEventRangeDataArray>::~hkRefPtr<hkbEventRangeDataArray>();
template hkBool hkEnum<hkbEventRangeData::EventRangeMode, signed char>::operator==(hkbEventRangeData::EventRangeMode) const;
template hkbEventRangeData & hkArrayBase<hkbEventRangeData>::operator[](int);
template hkbEventRangeDataArray * hkRefPtr<hkbEventRangeDataArray>::operator->() const;
template hkResult hkArrayBase<hkbEventRangeData>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkBool>::_reserveExactly(hkMemoryAllocator &, int);
template void hkArrayBase<hkBool>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkbEventRangeData>::copy(hkbEventRangeData *, hkbEventRangeData const *, int);
template int hkArrayBase<hkbEventRangeData>::getSize() const;
template hkResult hkArray<hkBool, hkContainerHeapAllocator>::reserveExactly(int);
template void hkArray<hkBool, hkContainerHeapAllocator>::setSize(int);
template hkbEventRangeDataArray * hkRefPtr<hkbEventRangeDataArray>::val() const;
