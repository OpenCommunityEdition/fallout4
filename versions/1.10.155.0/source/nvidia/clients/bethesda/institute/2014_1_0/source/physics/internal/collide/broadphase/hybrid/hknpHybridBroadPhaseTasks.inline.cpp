// The inline functions and templates of headers that the original's compiler wrote out for hknpHybridBroadPhaseTasks.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/thread/task/hktask.h"
#include "havok/source/common/base/thread/task/hktaskgraph.h"

template void hkArrayUtil::destruct<hkTask *>(hkTask **, int, hkTrait::TraitBool<1>);
template hkArray<hkTask *, hkContainerTempAllocator>::hkArray(hkTask **, int, int);
template hkArray<hkTaskGraph::Dependency, hkContainerTempAllocator>::hkArray(hkTaskGraph::Dependency *, int, int);
template hkArrayBase<hkTask *>::hkArrayBase(hkTask **, int, int);
template hkArrayBase<hkTaskGraph::Dependency>::hkArrayBase(hkTaskGraph::Dependency *, int, int);
template hkInplaceArray<hkTask *, 26, hkContainerTempAllocator>::hkInplaceArray(int);
template hkInplaceArray<hkTaskGraph::Dependency, 56, hkContainerTempAllocator>::hkInplaceArray(int);
template hkArray<hkTask *, hkContainerTempAllocator>::~hkArray<hkTask *, hkContainerTempAllocator>();
template hkArray<hkTaskGraph::Dependency, hkContainerTempAllocator>::~hkArray<hkTaskGraph::Dependency, hkContainerTempAllocator>();
template hkArrayBase<hkTask *>::~hkArrayBase<hkTask *>();
template hkInplaceArray<hkTask *, 26, hkContainerTempAllocator>::~hkInplaceArray<hkTask *, 26, hkContainerTempAllocator>();
template hkInplaceArray<hkTaskGraph::Dependency, 56, hkContainerTempAllocator>::~hkInplaceArray<hkTaskGraph::Dependency, 56, hkContainerTempAllocator>();
template void hkArrayBase<hkTask *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkTask *>::clear();
template void hkArray<hkTask *, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<hkTaskGraph::Dependency, hkContainerTempAllocator>::clearAndDeallocate();
template int hkArrayBase<hkTask *>::getCapacity() const;
