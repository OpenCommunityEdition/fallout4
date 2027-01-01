// The inline functions and templates of headers that the original's compiler wrote out for hkbEventsFromRangeModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbEventsFromRangeModifier;

#include "havok/behavior/behavior/modifier/eventsfromrange/hkbeventsfromrangemodifier.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template void hkArrayUtil::construct<hkBool>(hkBool *, int, hkTrait::TraitBool<1>);
template hkArray<hkbEventRangeData, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkbEventRangeData>::hkArrayBase();
template hkRefPtr<hkbEventRangeDataArray>::hkRefPtr(hkRefPtr<hkbEventRangeDataArray> const &);
template hkRefPtr<hkbEventRangeDataArray>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkbEventRangeDataArray>::hkRefPtr();
template hkRefPtr<hkbEventRangeDataArray>::~hkRefPtr();
template hkBool hkEnum<hkbEventRangeData::EventRangeMode, signed char>::operator==(hkbEventRangeData::EventRangeMode) const;
template hkbEventRangeData & hkArrayBase<hkbEventRangeData>::operator[](int);
template struct EmitConversion<hkRefPtr<hkbEventRangeDataArray>, hkbEventRangeDataArray *>;
template hkbEventRangeDataArray * hkRefPtr<hkbEventRangeDataArray>::operator->() const;
template hkResult hkArrayBase<hkbEventRangeData>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkBool>::_reserveExactly(hkMemoryAllocator &, int);
template void hkArrayBase<hkBool>::_setSize(hkMemoryAllocator &, int);
template int hkArrayBase<hkbEventRangeData>::getSize() const;
template hkResult hkArray<hkBool, hkContainerHeapAllocator>::reserveExactly(int);
template void hkArray<hkBool, hkContainerHeapAllocator>::setSize(int);
template hkbEventRangeDataArray * hkRefPtr<hkbEventRangeDataArray>::val() const;
