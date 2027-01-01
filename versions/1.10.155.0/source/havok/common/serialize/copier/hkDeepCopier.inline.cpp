// The inline functions and templates of headers that the original's compiler wrote out for hkDeepCopier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

template unsigned __int64 hkPointerMap<void const *, void *, hkContainerHeapAllocator>::StoreCast<void *>(void *);
template unsigned __int64 hkPointerMap<void const *, void *, hkContainerHeapAllocator>::StoreCast<void const *>(void const *);
template hkPointerMap<void *, int, hkContainerHeapAllocator>::hkPointerMap<void *, int, hkContainerHeapAllocator>();
template hkPointerMap<void *, int, hkContainerHeapAllocator>::~hkPointerMap<void *, int, hkContainerHeapAllocator>();
template void * hkPointerMap<void const *, void *, hkContainerHeapAllocator>::getWithDefault(void const *, void *) const;
template unsigned int hkPointerMap<void const *, void *, hkContainerHeapAllocator>::insert(void const *, void *);
