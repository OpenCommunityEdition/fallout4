// The inline functions and templates of headers that the original's compiler wrote out for hclOptimizeConstraintsUtility.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/source/common/base/container/array/hkarray.h"
#endif

#ifdef BETAVERSION
template hkArray<unsigned int, hkContainerHeapAllocator> * hkMemoryAllocator::_bufAlloc<hkArray<unsigned int, hkContainerHeapAllocator>>(int &);
template hkArray<hkArray<unsigned int, hkContainerHeapAllocator>, hkContainerHeapAllocator>::hkArray(int);
#endif
