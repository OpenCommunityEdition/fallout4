// The inline functions and templates of headers that the original's compiler wrote out for hkStringMap.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkStringMapOperations;

#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/stringmap/hkcachedhashmap.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/stringmap/hkcachedhashmap.h"
#include "havok/source/common/base/container/stringmap/hkstringmap.h"

template hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::Elem * hkMemoryAllocator::_blockAlloc<hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::Elem>(int);
template void * hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::operator new(unsigned __int64);
template void * hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::operator new(unsigned __int64, void *);
template void hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::operator delete(void *, void *);
template void hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::operator delete(void *, unsigned __int64);
template void * hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::operator new[](unsigned __int64, void *);
template void hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::operator delete[](void *, void *);
template hkBool hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::hasKey(unsigned __int64) const;
