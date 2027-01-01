// The inline functions and templates of headers that the original's compiler wrote out for hkTrackerTypeTreeParser.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/reflection/typetree/hktrackertypetreenode.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::constructWithCopy<hkTrackerTypeTreeNode const **>(hkTrackerTypeTreeNode const ***, int, hkTrackerTypeTreeNode const **const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkTrackerTypeTreeNode const **>(hkTrackerTypeTreeNode const ***, int, hkTrait::TraitBool<1>);
template hkArray<hkTrackerTypeTreeNode const **, hkContainerTempAllocator>::hkArray<hkTrackerTypeTreeNode const **, hkContainerTempAllocator>();
template hkArrayBase<hkTrackerTypeTreeNode const **>::hkArrayBase<hkTrackerTypeTreeNode const **>();
template hkArray<hkTrackerTypeTreeNode const **, hkContainerTempAllocator>::~hkArray<hkTrackerTypeTreeNode const **, hkContainerTempAllocator>();
template hkArrayBase<hkTrackerTypeTreeNode const **>::~hkArrayBase<hkTrackerTypeTreeNode const **>();
template hkTrackerTypeTreeNode const **& hkArrayBase<hkTrackerTypeTreeNode const **>::operator[](int);
template void hkArrayBase<hkTrackerTypeTreeNode const **>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkTrackerTypeTreeNode const **>::_pushBack(hkMemoryAllocator &, hkTrackerTypeTreeNode const **const &);
template void hkArrayBase<hkTrackerTypeTreeNode const **>::clear();
template void hkArray<hkTrackerTypeTreeNode const **, hkContainerTempAllocator>::clearAndDeallocate();
template int hkArrayBase<hkTrackerTypeTreeNode const **>::getCapacity() const;
template int hkArrayBase<hkTrackerTypeTreeNode const **>::getSize() const;
template void hkArray<hkTrackerTypeTreeNode const **, hkContainerTempAllocator>::pushBack(hkTrackerTypeTreeNode const **const &);
