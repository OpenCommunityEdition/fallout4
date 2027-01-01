// The inline functions and templates of headers that the original's compiler wrote out for hkcdSimdTree.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template unsigned int hkVector4fComparison::allAreSet<15>() const;
template void hkArrayUtil::constructWithCopy<bool>(bool *, int, bool const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<bool>(bool *, int, hkTrait::TraitBool<1>);
template hkArray<bool, hkContainerHeapAllocator>::hkArray<bool, hkContainerHeapAllocator>();
template hkArrayBase<bool>::hkArrayBase<bool>();
template hkInplaceArray<int, 64, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkArray<bool, hkContainerHeapAllocator>::~hkArray<bool, hkContainerHeapAllocator>();
template hkArrayBase<bool>::~hkArrayBase<bool>();
template hkInplaceArray<int, 64, hkContainerHeapAllocator>::~hkInplaceArray<int, 64, hkContainerHeapAllocator>();
template bool & hkArrayBase<bool>::operator[](int);
template void hkArrayBase<bool>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<bool>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<bool>::_setSize(hkMemoryAllocator &, int, bool const &);
template void hkArrayBase<bool>::clear();
template void hkArray<bool, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<bool>::getCapacity() const;
template void hkArray<bool, hkContainerHeapAllocator>::setSize(int, bool const &);
