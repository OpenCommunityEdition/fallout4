// The inline functions and templates of headers that the original's compiler wrote out for hkMultiMap.cxx, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermultimap/hkmultimap.h"
#include "havok/source/common/base/container/pointermultimap/hkmultimap.h"

template void * hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>::operator new(unsigned __int64);
template void * hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>::operator new(unsigned __int64, void *);
template void * hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::operator new(unsigned __int64);
template void * hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::operator new(unsigned __int64, void *);
template void hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>::operator delete(void *, void *);
template void hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>::operator delete(void *, unsigned __int64);
template void hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::operator delete(void *, void *);
template void hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::operator delete(void *, unsigned __int64);
template void * hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>::operator new[](unsigned __int64, void *);
template void * hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::operator new[](unsigned __int64, void *);
template void hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>::operator delete[](void *, void *);
template void hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::operator delete[](void *, void *);
