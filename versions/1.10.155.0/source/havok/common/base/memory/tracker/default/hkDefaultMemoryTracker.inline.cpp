// The inline functions and templates of headers that the original's compiler wrote out for hkDefaultMemoryTracker.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkDefaultMemoryTracker;
struct __declspec(dllexport) hkDefaultMemoryTrackerAllocator;

#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/container/stringmap/hkcachedhashmap.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/tracker/default/hkdefaultmemorytracker.h"
#include "havok/common/base/memory/tracker/hkmemorytracker.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/container/stringmap/hkcachedhashmap.h"
#include "havok/source/common/base/container/stringmap/hkstringmap.h"

template unsigned __int64 hkPointerMap<void *, int, hkDefaultMemoryTrackerAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<void *, hkDefaultMemoryTracker::ClassAlloc *, hkDefaultMemoryTrackerAllocator>::StoreCast<hkDefaultMemoryTracker::ClassAlloc *>(hkDefaultMemoryTracker::ClassAlloc *);
template unsigned __int64 hkPointerMap<void *, int, hkDefaultMemoryTrackerAllocator>::StoreCast<void *>(void *);
template unsigned __int64 hkPointerMap<void *, hkDefaultMemoryTracker::ClassAlloc *, hkDefaultMemoryTrackerAllocator>::StoreCast<void *>(void *);
template hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::Elem * hkMemoryAllocator::_blockAlloc<hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::Elem>(int);
template hkMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>, hkDefaultMemoryTrackerAllocator>::hkMap(int);
template hkPointerMap<void *, int, hkDefaultMemoryTrackerAllocator>::hkPointerMap();
template hkPointerMap<void *, hkDefaultMemoryTracker::ClassAlloc *, hkDefaultMemoryTrackerAllocator>::hkPointerMap();
template hkStringMap<hkMemoryTracker::TypeDefinition const *, hkDefaultMemoryTrackerAllocator>::hkStringMap();
template hkMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>, hkDefaultMemoryTrackerAllocator>::~hkMap();
template hkPointerMap<void *, int, hkDefaultMemoryTrackerAllocator>::~hkPointerMap();
template hkPointerMap<void *, hkDefaultMemoryTracker::ClassAlloc *, hkDefaultMemoryTrackerAllocator>::~hkPointerMap();
template hkStringMap<hkMemoryTracker::TypeDefinition const *, hkDefaultMemoryTrackerAllocator>::~hkStringMap();
template void * hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::operator new(unsigned __int64);
template void * hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::operator new(unsigned __int64, void *);
template void hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::operator delete(void *, void *);
template void hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::operator delete(void *, unsigned __int64);
template void * hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::operator new[](unsigned __int64, void *);
template void hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::operator delete[](void *, void *);
template unsigned __int64 hkPointerMapCast<hkDefaultMemoryTracker::ClassAlloc *, unsigned __int64>::StoreCast(hkDefaultMemoryTracker::ClassAlloc *);
template void hkPointerMap<void *, int, hkDefaultMemoryTrackerAllocator>::clear();
template void hkPointerMap<void *, hkDefaultMemoryTracker::ClassAlloc *, hkDefaultMemoryTrackerAllocator>::clear();
template Dummy * hkPointerMap<void *, hkDefaultMemoryTracker::ClassAlloc *, hkDefaultMemoryTrackerAllocator>::findKey(void *) const;
template Dummy * hkStringMap<hkMemoryTracker::TypeDefinition const *, hkDefaultMemoryTrackerAllocator>::getIterator() const;
template Dummy * hkStringMap<hkMemoryTracker::TypeDefinition const *, hkDefaultMemoryTrackerAllocator>::getNext(Dummy *) const;
template int hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::getSize() const;
template int hkStringMap<hkMemoryTracker::TypeDefinition const *, hkDefaultMemoryTrackerAllocator>::getSize() const;
template hkMemoryTracker::TypeDefinition const * hkStringMap<hkMemoryTracker::TypeDefinition const *, hkDefaultMemoryTrackerAllocator>::getValue(Dummy *) const;
template hkDefaultMemoryTracker::ClassAlloc * hkPointerMap<void *, hkDefaultMemoryTracker::ClassAlloc *, hkDefaultMemoryTrackerAllocator>::getWithDefault(void *, hkDefaultMemoryTracker::ClassAlloc *) const;
template hkMemoryTracker::TypeDefinition const * hkStringMap<hkMemoryTracker::TypeDefinition const *, hkDefaultMemoryTrackerAllocator>::getWithDefault(char const *, hkMemoryTracker::TypeDefinition const *) const;
template hkBool hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::hasKey(unsigned __int64) const;
template unsigned int hkMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>, hkDefaultMemoryTrackerAllocator>::insert(unsigned __int64, unsigned __int64);
template unsigned int hkPointerMap<void *, int, hkDefaultMemoryTrackerAllocator>::insert(void *, int);
template unsigned int hkPointerMap<void *, hkDefaultMemoryTracker::ClassAlloc *, hkDefaultMemoryTrackerAllocator>::insert(void *, hkDefaultMemoryTracker::ClassAlloc *);
template void hkStringMap<hkMemoryTracker::TypeDefinition const *, hkDefaultMemoryTrackerAllocator>::insert(char const *, hkMemoryTracker::TypeDefinition const *);
template hkBool hkStringMap<hkMemoryTracker::TypeDefinition const *, hkDefaultMemoryTrackerAllocator>::isValid(Dummy *) const;
template void hkPointerMap<void *, hkDefaultMemoryTracker::ClassAlloc *, hkDefaultMemoryTrackerAllocator>::remove(Dummy *);
template void hkMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>, hkDefaultMemoryTrackerAllocator>::reserve(int);
template void hkStringMap<hkMemoryTracker::TypeDefinition const *, hkDefaultMemoryTrackerAllocator>::reset();
