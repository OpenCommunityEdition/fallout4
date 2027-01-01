// The inline functions and templates of headers that the original's compiler wrote out for hkgpMesh.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

template void hkArrayUtil::construct<unsigned __int64[2]>(unsigned __int64 (*)[2], int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<unsigned __int64[2]>(unsigned __int64 (*)[2], int, hkTrait::TraitBool<1>);
template hkArray<unsigned __int64[2], hkContainerHeapAllocator>::hkArray<unsigned __int64[2], hkContainerHeapAllocator>();
template hkArrayBase<unsigned __int64[2]>::hkArrayBase<unsigned __int64[2]>();
template hkInplaceArray<int, 8, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<unsigned __int64, 2, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkArray<unsigned __int64[2], hkContainerHeapAllocator>::~hkArray<unsigned __int64[2], hkContainerHeapAllocator>();
template hkArrayBase<unsigned __int64[2]>::~hkArrayBase<unsigned __int64[2]>();
template hkInplaceArray<int, 8, hkContainerHeapAllocator>::~hkInplaceArray<int, 8, hkContainerHeapAllocator>();
template hkInplaceArray<unsigned __int64, 2, hkContainerHeapAllocator>::~hkInplaceArray<unsigned __int64, 2, hkContainerHeapAllocator>();
template hkArray<unsigned __int64, hkContainerHeapAllocator> & hkInplaceArray<unsigned __int64, 2, hkContainerHeapAllocator>::operator=(hkInplaceArray<unsigned __int64, 2, hkContainerHeapAllocator> const &);
template unsigned __int64 const & hkArrayBase<unsigned __int64>::operator[](int) const;
template void hkArrayBase<unsigned __int64[2]>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<unsigned __int64[2]>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<unsigned __int64[2]>::clear();
template void hkArray<unsigned __int64[2], hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<unsigned __int64[2]>::getCapacity() const;
template int hkArrayBase<unsigned __int64[2]>::getSize() const;
template int hkPointerMap<int, int, hkContainerHeapAllocator>::getSize() const;
template int hkArrayBase<unsigned __int64>::indexOf(unsigned __int64 const &, int, int) const;
template hkResult hkArray<unsigned __int64[2], hkContainerHeapAllocator>::reserve(int);
