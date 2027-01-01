// The inline functions and templates of headers that the original's compiler wrote out for hkcdConvexCellsTree3D.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::construct<hkIntVector>(hkIntVector *, int, hkTrait::TraitBool<0>);
template void hkAlgorithm::quickSort<hkIntVector, unsigned int (*)(hkIntVector const &, hkIntVector const &)>(hkIntVector *, int, unsigned int (*)(hkIntVector const &, hkIntVector const &));
template int hkAlgorithm::removeDuplicatesFromSortedList<hkIntVector, unsigned int (*)(hkIntVector const &, hkIntVector const &)>(hkIntVector *__restrict, int, unsigned int (*)(hkIntVector const &, hkIntVector const &));
template hkArray<hkIntVector, hkContainerHeapAllocator>::hkArray(hkIntVector *, int, int);
template hkArrayBase<hkIntVector>::hkArrayBase(hkIntVector *, int, int);
template hkInplaceArray<hkIntVector, 128, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<hkIntVector, 128, hkContainerHeapAllocator>::~hkInplaceArray<hkIntVector, 128, hkContainerHeapAllocator>();
template hkIntVector * hkArrayBase<hkIntVector>::_expandBy(hkMemoryAllocator &, int);
template void hkArrayBase<hkIntVector>::_setSize(hkMemoryAllocator &, int);
template hkIntVector * hkArrayBase<hkIntVector>::begin();
template hkIntVector * hkArray<hkIntVector, hkContainerHeapAllocator>::expandBy(int);
template int hkArrayBase<hkIntVector>::getSize() const;
template void hkArray<hkIntVector, hkContainerHeapAllocator>::setSize(int);
