// The inline functions and templates of headers that the original's compiler wrote out for hkcdVertexGeometry.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/geometry/collide/datastructures/intaabb/hkcdintaabb.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::constructWithCopy<hkcdIntAabb>(hkcdIntAabb *, int, hkcdIntAabb const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkcdIntAabb>(hkcdIntAabb *, int, hkTrait::TraitBool<0>);
template hkcdIntAabb const * hkAddByteOffsetConst<hkcdIntAabb>(hkcdIntAabb const *, __int64);
template hkArray<hkcdIntAabb, hkContainerHeapAllocator>::hkArray<hkcdIntAabb, hkContainerHeapAllocator>();
template hkArrayBase<hkcdIntAabb>::hkArrayBase<hkcdIntAabb>();
template hkArray<hkcdIntAabb, hkContainerHeapAllocator>::~hkArray<hkcdIntAabb, hkContainerHeapAllocator>();
template hkArrayBase<hkcdIntAabb>::~hkArrayBase<hkcdIntAabb>();
template hkcdIntAabb const & hkArrayBase<hkcdIntAabb>::operator[](int) const;
template void hkArrayBase<hkcdIntAabb>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkcdIntAabb>::_pushBack(hkMemoryAllocator &, hkcdIntAabb const &);
template void hkArrayBase<hkcdIntAabb>::clear();
template void hkArray<hkcdIntAabb, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkcdIntAabb>::getCapacity() const;
template int hkArrayBase<hkcdIntAabb>::getSize() const;
template void hkArray<hkcdIntAabb, hkContainerHeapAllocator>::pushBack(hkcdIntAabb const &);
