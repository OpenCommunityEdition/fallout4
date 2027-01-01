// The inline functions and templates of headers that the original's compiler wrote out for hclBufferUsageTracker.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/cloth/cloth/buffer/usage/hclbufferusagetracker.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/cloth/cloth/state/hclclothstate.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hclBufferUsageTracker::BufferTracker>(hclBufferUsageTracker::BufferTracker *, int, hkTrait::TraitBool<0>);
template hkArray<hclBufferUsageTracker::BufferTracker, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclBufferUsageTracker::BufferTracker>::hkArrayBase();
template hkArray<hclBufferUsageTracker::BufferTracker, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclBufferUsageTracker::BufferTracker>::~hkArrayBase();
template hclClothState::BufferAccess & hkArrayBase<hclClothState::BufferAccess>::operator[](int);
template hclBufferUsageTracker::BufferTracker & hkArrayBase<hclBufferUsageTracker::BufferTracker>::operator[](int);
template hclBufferUsageTracker::BufferTracker const & hkArrayBase<hclBufferUsageTracker::BufferTracker>::operator[](int) const;
template void hkArrayBase<hclBufferUsageTracker::BufferTracker>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hclBufferUsageTracker::BufferTracker>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hclBufferUsageTracker::BufferTracker>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hclBufferUsageTracker::BufferTracker>::clear();
template void hkArray<hclBufferUsageTracker::BufferTracker, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclBufferUsageTracker::BufferTracker>::getCapacity() const;
template void hkArray<hclBufferUsageTracker::BufferTracker, hkContainerHeapAllocator>::setSize(int);
