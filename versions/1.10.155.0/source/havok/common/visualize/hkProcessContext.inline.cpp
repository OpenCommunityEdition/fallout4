// The inline functions and templates of headers that the original's compiler wrote out for hkProcessContext.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/monitor/hkmonitorstream.h"
#endif

#ifdef BETAVERSION
template void hkArrayUtil::destruct<hkTimerData>(hkTimerData *, int, hkTrait::TraitBool<0>);
template hkArray<hkTimerData, hkContainerTempAllocator>::hkArray<hkTimerData, hkContainerTempAllocator>();
template hkArrayBase<hkTimerData>::hkArrayBase<hkTimerData>();
template hkArray<hkTimerData, hkContainerTempAllocator>::~hkArray<hkTimerData, hkContainerTempAllocator>();
template hkArrayBase<hkTimerData>::~hkArrayBase<hkTimerData>();
template hkTimerData & hkArrayBase<hkTimerData>::operator[](int);
template void hkArrayBase<hkTimerData>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkTimerData>::clear();
template void hkArray<hkTimerData, hkContainerTempAllocator>::clearAndDeallocate();
template int hkArrayBase<hkTimerData>::getCapacity() const;
template int hkArrayBase<hkTimerData>::getSize() const;
#endif
