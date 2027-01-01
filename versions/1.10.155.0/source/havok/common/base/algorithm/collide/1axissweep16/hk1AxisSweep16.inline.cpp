// The inline functions and templates of headers that the original's compiler wrote out for hk1AxisSweep16.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkAabb16;
struct __declspec(dllexport) hkAabb24_16_24_WithKey;
struct __declspec(dllexport) hkAabb24_16_24;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/geometry/aabb16/hkaabb16.h"
#include "havok/common/base/types/geometry/aabb20/hkaabb20.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/algorithm/sort/hkradixsort.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/aabb16/hkaabb16.h"

template hkRadixSort::SortData16 * hkMemoryAllocator::_bufAlloc<hkRadixSort::SortData16>(int &);
template hkAabb16 * hkMemoryAllocator::_bufAlloc<hkAabb16>(int &);
template hkAabb24_16_24_WithKey * hkMemoryAllocator::_bufAlloc<hkAabb24_16_24_WithKey>(int &);
template void hkArrayUtil::construct<hkRadixSort::SortData16>(hkRadixSort::SortData16 *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkAabb24_16_24_WithKey>(hkAabb24_16_24_WithKey *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkRadixSort::SortData16>(hkRadixSort::SortData16 *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkAabb24_16_24_WithKey>(hkAabb24_16_24_WithKey *, int, hkTrait::TraitBool<0>);
template void hkIntVector::setShiftLeft128<2>(hkIntVector const &);
template hkArray<hkRadixSort::SortData16, hkContainerHeapAllocator>::hkArray(int);
template hkArray<hkAabb16, hkContainerHeapAllocator>::hkArray(int);
template hkArray<hkAabb24_16_24_WithKey, hkContainerHeapAllocator>::hkArray(int);
template hkArrayBase<hkRadixSort::SortData16>::hkArrayBase();
template hkArrayBase<hkAabb24_16_24_WithKey>::hkArrayBase();
template hkArray<hkRadixSort::SortData16, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkAabb24_16_24_WithKey, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkRadixSort::SortData16>::~hkArrayBase();
template hkArrayBase<hkAabb24_16_24_WithKey>::~hkArrayBase();
template hkRadixSort::SortData16 & hkArrayBase<hkRadixSort::SortData16>::operator[](int);
template hkAabb24_16_24_WithKey & hkArrayBase<hkAabb24_16_24_WithKey>::operator[](int);
template void hkArrayBase<hkRadixSort::SortData16>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkAabb24_16_24_WithKey>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRadixSort::SortData16>::_setDataUnchecked(hkRadixSort::SortData16 *, int, int);
template void hkArrayBase<hkAabb16>::_setDataUnchecked(hkAabb16 *, int, int);
template void hkArrayBase<hkAabb24_16_24_WithKey>::_setDataUnchecked(hkAabb24_16_24_WithKey *, int, int);
template hkAabb24_16_24_WithKey * hkArrayBase<hkAabb24_16_24_WithKey>::begin();
template void hkArrayBase<hkRadixSort::SortData16>::clear();
template void hkArrayBase<hkAabb24_16_24_WithKey>::clear();
template void hkArray<hkRadixSort::SortData16, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkAabb24_16_24_WithKey, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkRadixSort::SortData16>::getCapacity() const;
template int hkArrayBase<hkAabb24_16_24_WithKey>::getCapacity() const;
