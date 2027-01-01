// The inline functions and templates of headers that the original's compiler wrote out for hkTrackerPointerMapLayoutHandler.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

template unsigned int hkPointerMap<unsigned int, unsigned int, hkContainerHeapAllocator>::LoadCast<unsigned int>(unsigned __int64);
template Dummy * hkPointerMap<unsigned int, unsigned int, hkContainerHeapAllocator>::getIterator() const;
template Dummy * hkPointerMap<unsigned __int64, unsigned __int64, hkContainerHeapAllocator>::getIterator() const;
template unsigned int hkPointerMap<unsigned int, unsigned int, hkContainerHeapAllocator>::getKey(Dummy *) const;
template unsigned __int64 hkPointerMap<unsigned __int64, unsigned __int64, hkContainerHeapAllocator>::getKey(Dummy *) const;
template int hkPointerMap<void *, void *, hkContainerHeapAllocator>::getMemSize() const;
template void * hkPointerMap<void *, void *, hkContainerHeapAllocator>::getMemStart() const;
template Dummy * hkPointerMap<unsigned int, unsigned int, hkContainerHeapAllocator>::getNext(Dummy *) const;
template Dummy * hkPointerMap<unsigned __int64, unsigned __int64, hkContainerHeapAllocator>::getNext(Dummy *) const;
template unsigned int hkPointerMap<unsigned int, unsigned int, hkContainerHeapAllocator>::getValue(Dummy *) const;
template hkBool hkPointerMap<unsigned int, unsigned int, hkContainerHeapAllocator>::isValid(Dummy *) const;
template hkBool hkPointerMap<unsigned __int64, unsigned __int64, hkContainerHeapAllocator>::isValid(Dummy *) const;
