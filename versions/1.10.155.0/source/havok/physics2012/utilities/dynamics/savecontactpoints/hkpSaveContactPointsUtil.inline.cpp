// The inline functions and templates of headers that the original's compiler wrote out for hkpSaveContactPointsUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/physics/contactpoint/hkcontactpoint.h"

int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
template hkArray<hkContactPoint, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkContactPoint>::hkArrayBase();
template hkArray<hkContactPoint, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkContactPoint>::~hkArrayBase();
template void hkArrayBase<hkContactPoint>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkContactPoint>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkContactPoint>::_setSize(hkMemoryAllocator &, int);
template hkContactPoint * hkArrayBase<hkContactPoint>::begin();
template hkContactPoint const * hkArrayBase<hkContactPoint>::begin() const;
template void hkArrayBase<hkContactPoint>::clear();
template void hkArray<hkContactPoint, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkContactPoint>::getCapacity() const;
template void hkArray<hkContactPoint, hkContainerHeapAllocator>::setSize(int);
