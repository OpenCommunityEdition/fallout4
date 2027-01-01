// The inline functions and templates of headers that the original's compiler wrote out for hkgpIndexedMesh.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkArray<int, hkContainerHeapAllocator> & hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::_expandOne(hkMemoryAllocator &);
template hkArray<int, hkContainerHeapAllocator> & hkArray<hkArray<int, hkContainerHeapAllocator>, hkContainerHeapAllocator>::expandOne();
