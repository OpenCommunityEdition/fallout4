// The inline functions and templates of headers that the original's compiler wrote out for hkaSkeletonMapperUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkVector4fComparison;

#include "havok/animation/animation/mapper/hkaskeletonmapperutils.local.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::construct<Match>(Match *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<Match>(Match *, int, hkTrait::TraitBool<0>);
template hkArray<Match, hkContainerHeapAllocator>::hkArray<Match, hkContainerHeapAllocator>();
template hkArrayBase<Match>::hkArrayBase<Match>();
template hkArray<Match, hkContainerHeapAllocator>::~hkArray<Match, hkContainerHeapAllocator>();
template hkArrayBase<Match>::~hkArrayBase<Match>();
template Match & hkArrayBase<Match>::operator[](int);
template void hkArrayBase<Match>::_clearAndDeallocate(hkMemoryAllocator &);
template Match & hkArrayBase<Match>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<Match>::clear();
template void hkArray<Match, hkContainerHeapAllocator>::clearAndDeallocate();
template Match & hkArray<Match, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<Match>::getCapacity() const;
template int hkArrayBase<Match>::getSize() const;
