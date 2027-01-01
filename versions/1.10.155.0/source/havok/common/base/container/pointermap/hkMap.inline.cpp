// The inline functions and templates of headers that the original's compiler wrote out for hkMap.cxx, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/types/hkbasetypes.h"

template hkMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>, hkContainerHeapAllocator>::hkMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>, hkContainerHeapAllocator>(void *, int);
template hkMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>, hkContainerHeapAllocator>::hkMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>, hkContainerHeapAllocator>(hkMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>, hkContainerHeapAllocator>::InternalInitializer);
template hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>>::hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>>(hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>>::InternalInitializer);
template void * hkMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>, hkContainerHeapAllocator>::operator new(unsigned __int64);
template void * hkMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>, hkContainerHeapAllocator>::operator new(unsigned __int64, void *);
template void * hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>>::operator new(unsigned __int64);
template void * hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>>::operator new(unsigned __int64, void *);
template void hkMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>, hkContainerHeapAllocator>::operator delete(void *, void *);
template void hkMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>, hkContainerHeapAllocator>::operator delete(void *, unsigned __int64);
template void hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>>::operator delete(void *, void *);
template void hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>>::operator delete(void *, unsigned __int64);
template void * hkMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>, hkContainerHeapAllocator>::operator new[](unsigned __int64, void *);
template void * hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>>::operator new[](unsigned __int64, void *);
template void hkMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>, hkContainerHeapAllocator>::operator delete[](void *, void *);
template void hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>>::operator delete[](void *, void *);
template unsigned int hkMapOperations<unsigned __int64>::equal(unsigned __int64, unsigned __int64);
template Dummy * hkMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>, hkContainerHeapAllocator>::findOrInsertKey(unsigned __int64, unsigned __int64);
template int hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>>::getCapacity() const;
template unsigned __int64 hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>>::getKey(Dummy *) const;
template void * hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>>::getMemStart() const;
template int hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>>::getSize() const;
template unsigned int hkMapOperations<unsigned __int64>::hash(unsigned __int64, unsigned int);
template void hkMapOperations<unsigned __int64>::invalidate(unsigned __int64 &);
template unsigned int hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>>::isPower2(unsigned int);
template void hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>>::setValue(Dummy *, unsigned __int64);
template unsigned int hkMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>, hkContainerHeapAllocator>::tryInsert(unsigned __int64, unsigned __int64, hkResult &);
template hkBool hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>>::wasReallocated() const;
