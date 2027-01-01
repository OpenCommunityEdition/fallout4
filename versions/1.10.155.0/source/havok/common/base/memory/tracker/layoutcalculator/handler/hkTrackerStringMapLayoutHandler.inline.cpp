// The inline functions and templates of headers that the original's compiler wrote out for hkTrackerStringMapLayoutHandler.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/types/hkbasetypes.h"

template int hkStringMap<void *, hkContainerHeapAllocator>::getCapacity() const;
template Dummy * hkStringMap<void *, hkContainerHeapAllocator>::getIterator() const;
template char const * hkStringMap<void *, hkContainerHeapAllocator>::getKey(Dummy *) const;
template Dummy * hkStringMap<void *, hkContainerHeapAllocator>::getNext(Dummy *) const;
template void * hkStringMap<void *, hkContainerHeapAllocator>::getValue(Dummy *) const;
template hkBool hkStringMap<void *, hkContainerHeapAllocator>::isValid(Dummy *) const;
