// The inline functions and templates of headers that the original's compiler wrote out for hkaSkeletonMapper.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayBase<short>::_setSize(hkMemoryAllocator &, int, short const &);
template int hkLocalBuffer<short>::getSize() const;
template void hkArray<short, hkContainerHeapAllocator>::setSize(int, short const &);
template void hkArrayBase<int>::setSizeUnchecked(int);
