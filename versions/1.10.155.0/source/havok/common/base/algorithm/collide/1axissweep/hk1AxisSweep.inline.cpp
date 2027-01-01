// The inline functions and templates of headers that the original's compiler wrote out for hk1AxisSweep.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/algorithm/collide/1axissweep/hk1axissweep.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/algorithm/sort/hkradixsort.h"
#include "havok/source/common/base/container/array/hkarray.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void hkArrayUtil::construct<hkKeyPair>(hkKeyPair *, int, hkTrait::TraitBool<0>);
template hkArray<hk1AxisSweep::AabbInt, hkContainerTempAllocator>::hkArray(int);
template hkArray<hkRadixSort::SortData32, hkContainerTempAllocator>::hkArray(int);
template hkArray<hk1AxisSweep::AabbInt, hkContainerTempAllocator>::~hkArray();
template hkArray<hkRadixSort::SortData32, hkContainerTempAllocator>::~hkArray();
template hkKeyPair & hkArrayBase<hkKeyPair>::_expandOne(hkMemoryAllocator &);
template void hkArray<hk1AxisSweep::AabbInt, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<hkRadixSort::SortData32, hkContainerTempAllocator>::clearAndDeallocate();
template hkKeyPair & hkArray<hkKeyPair, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkKeyPair>::getCapacity() const;
template struct Emit<const unsigned int & (hk1AxisSweep::AabbInt::*)() const, &hk1AxisSweep::AabbInt::getKey>;
template struct Emit<unsigned int (*)(const hk1AxisSweep::AabbInt &, const hk1AxisSweep::AabbInt &), &hk1AxisSweep::AabbInt::yzDisjoint>;
