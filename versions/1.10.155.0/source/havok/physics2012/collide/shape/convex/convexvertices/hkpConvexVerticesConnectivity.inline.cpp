// The inline functions and templates of headers that the original's compiler wrote out for hkpConvexVerticesConnectivity.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#endif

#ifdef BETAVERSION
template Dummy * hkPointerMap<unsigned int, unsigned int, hkContainerHeapAllocator>::getIterator() const;
template Dummy * hkPointerMap<unsigned int, unsigned int, hkContainerHeapAllocator>::getNext(Dummy *) const;
template void hkPointerMap<unsigned int, unsigned int, hkContainerHeapAllocator>::setValue(Dummy *, unsigned int);
#endif
