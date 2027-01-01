// The inline functions and templates of headers that the original's compiler wrote out for hkBitFieldReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkBitField;
class __declspec(dllexport) hkOffsetBitField;

#include "havok/common/base/container/bitfield/hkbitfield.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"

template hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::hkBitFieldBase(hkFinishLoadedObjectFlag);
template hkBitFieldBase<hkOffsetBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::hkBitFieldBase(hkFinishLoadedObjectFlag);
template hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>::hkBitFieldStorage(hkFinishLoadedObjectFlag);
template hkOffsetBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>::hkOffsetBitFieldStorage(hkFinishLoadedObjectFlag);
template hkBitFieldBase<hkOffsetBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::~hkBitFieldBase();
template hkOffsetBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>::~hkOffsetBitFieldStorage();
template void * hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::operator new(unsigned __int64, void *);
template void * hkBitFieldBase<hkOffsetBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::operator new(unsigned __int64, void *);
template void * hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>::operator new(unsigned __int64, void *);
template void * hkOffsetBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>::operator new(unsigned __int64, void *);
template void hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::operator delete(void *, unsigned __int64);
template void hkBitFieldBase<hkOffsetBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::operator delete(void *, unsigned __int64);
template void hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>::operator delete(void *, unsigned __int64);
template void hkOffsetBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>::operator delete(void *, unsigned __int64);
