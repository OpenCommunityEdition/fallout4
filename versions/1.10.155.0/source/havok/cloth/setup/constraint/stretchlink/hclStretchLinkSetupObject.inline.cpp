// The inline functions and templates of headers that the original's compiler wrote out for hclStretchLinkSetupObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#endif

#ifdef BETAVERSION
template hkArray<hkArray<bool, hkContainerHeapAllocator>, hkContainerHeapAllocator>::hkArray<hkArray<bool, hkContainerHeapAllocator>, hkContainerHeapAllocator>();
template hkArrayBase<hkArray<bool, hkContainerHeapAllocator>>::hkArrayBase<hkArray<bool, hkContainerHeapAllocator>>();
template hkArray<hkArray<bool, hkContainerHeapAllocator>, hkContainerHeapAllocator>::~hkArray<hkArray<bool, hkContainerHeapAllocator>, hkContainerHeapAllocator>();
template hkArrayBase<hkArray<bool, hkContainerHeapAllocator>>::~hkArrayBase<hkArray<bool, hkContainerHeapAllocator>>();
template void hkArrayBase<bool>::operator delete(void *, unsigned __int64);
template void hkArrayBase<hkArray<bool, hkContainerHeapAllocator>>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkArray<bool, hkContainerHeapAllocator>>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkArray<bool, hkContainerHeapAllocator>>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkArray<bool, hkContainerHeapAllocator>>::clear();
template void hkArray<hkArray<bool, hkContainerHeapAllocator>, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkArray<bool, hkContainerHeapAllocator>>::getCapacity() const;
template void hkArray<hkArray<bool, hkContainerHeapAllocator>, hkContainerHeapAllocator>::setSize(int);
#endif
