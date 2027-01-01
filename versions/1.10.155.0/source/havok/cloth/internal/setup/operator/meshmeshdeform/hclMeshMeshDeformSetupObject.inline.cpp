// The inline functions and templates of headers that the original's compiler wrote out for hclMeshMeshDeformSetupObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#endif

#ifdef BETAVERSION
template hkArray<hkBool, hkContainerTempAllocator>::hkArray<hkBool, hkContainerTempAllocator>();
template hkArray<hkBool, hkContainerTempAllocator>::~hkArray<hkBool, hkContainerTempAllocator>();
template hkArray<unsigned short, hkContainerHeapAllocator> & hkArray<unsigned short, hkContainerHeapAllocator>::operator=(hkArrayBase<unsigned short> const &);
template void hkArray<hkBool, hkContainerTempAllocator>::clearAndDeallocate();
template hkBool hkArrayBase<int>::isEmpty() const;
template void hkArray<hkBool, hkContainerTempAllocator>::setSize(int, hkBool const &);
#endif
