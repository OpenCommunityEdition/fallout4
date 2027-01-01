// The inline functions and templates of headers that the original's compiler wrote out for hkaMirroredSkeleton.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"

template short * hkAlignedAllocate<short>(int, int, int);
template void hkAlignedDeallocate<short>(short *);
template hkStringMap<char const *, hkContainerHeapAllocator>::hkStringMap<char const *, hkContainerHeapAllocator>();
template hkResult hkArrayBase<unsigned int>::_reserveExactly(hkMemoryAllocator &, int);
template void hkStringMap<char const *, hkContainerHeapAllocator>::clear();
template hkResult hkStringMap<char const *, hkContainerHeapAllocator>::get(char const *, char const **) const;
template void hkStringMap<char const *, hkContainerHeapAllocator>::insert(char const *, char const *);
template hkResult hkArray<unsigned int, hkContainerHeapAllocator>::reserveExactly(int);
