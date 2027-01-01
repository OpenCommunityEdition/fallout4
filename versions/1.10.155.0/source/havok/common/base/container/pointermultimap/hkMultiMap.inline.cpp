// The inline functions and templates of headers that the original's compiler wrote out for hkMultiMap.cxx, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkMultiMapIntegralOperations;

#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermultimap/hkmultimap.h"
#include "havok/common/base/types/hkbasetypes.h"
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
template int hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>::getCapacity() const;
template int hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::getCapacity() const;
template Dummy * hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::getIterator() const;
template unsigned __int64 hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>::getKey(Dummy *) const;
template unsigned __int64 hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::getKey(Dummy *) const;
template void * hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>::getMemStart() const;
template void * hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::getMemStart() const;
template Dummy * hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::getNext(Dummy *) const;
template Dummy * hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::getNext(Dummy *, unsigned __int64) const;
template int hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>::getSize() const;
template int hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::getSize() const;
template unsigned __int64 hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::getValue(Dummy *) const;
template hkBool hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>::hasKey(unsigned __int64) const;
template hkBool hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::hasKey(unsigned __int64) const;
template unsigned int hkMultiMapOperations<unsigned __int64>::hash(unsigned __int64, unsigned int);
template void hkMultiMapOperations<unsigned __int64>::invalidate(unsigned __int64 &);
template bool hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>::isPower2(unsigned int);
template bool hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::isPower2(unsigned int);
template hkBool hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::isValid(Dummy *) const;
template void hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>::setValue(Dummy *, unsigned __int64);
template void hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::setValue(Dummy *, unsigned __int64);
template hkBool hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>::wasReallocated() const;
template hkBool hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::wasReallocated() const;
