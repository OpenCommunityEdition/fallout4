// The inline functions and templates of headers that the original's compiler wrote out for hkBitFieldReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkOffsetBitField;
class __declspec(dllexport) hkBitField;

#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"

template void * hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::operator new(unsigned __int64, void *);
template void * hkBitFieldBase<hkOffsetBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::operator new(unsigned __int64, void *);
template void * hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>::operator new(unsigned __int64, void *);
template void * hkOffsetBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>::operator new(unsigned __int64, void *);
template void hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::operator delete(void *, unsigned __int64);
template void hkBitFieldBase<hkOffsetBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::operator delete(void *, unsigned __int64);
template void hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>::operator delete(void *, unsigned __int64);
template void hkOffsetBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>::operator delete(void *, unsigned __int64);
