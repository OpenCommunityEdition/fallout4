// The inline functions and templates of headers that the original's compiler wrote out for hknpVehicleDataReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<signed char>(signed char *, int, hkTrait::TraitBool<1>);
template hkArray<signed char, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<signed char>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<signed char, hkContainerHeapAllocator>::~hkArray<signed char, hkContainerHeapAllocator>();
template hkArrayBase<signed char>::~hkArrayBase<signed char>();
template void hkArrayBase<signed char>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<signed char>::clear();
template void hkArray<signed char, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<signed char>::getCapacity() const;
