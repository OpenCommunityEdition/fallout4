// The inline functions and templates of headers that the original's compiler wrote out for hk1AxisSweep.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/common/base/algorithm/sort/hkradixsort.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkArray<hkRadixSort::SortData32, hkContainerTempAllocator>::hkArray(int);
template hkArray<hkRadixSort::SortData32, hkContainerTempAllocator>::~hkArray();
template void hkArray<hkRadixSort::SortData32, hkContainerTempAllocator>::clearAndDeallocate();
