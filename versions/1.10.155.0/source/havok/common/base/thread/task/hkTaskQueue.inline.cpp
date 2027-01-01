// The inline functions and templates of headers that the original's compiler wrote out for hkTaskQueue.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkTaskQueue;

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/minheap/hkminheap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/freelistarray/hkfreelistarray.h"
#include "havok/source/common/base/container/minheap/hkminheap.h"
#include "havok/source/common/base/thread/task/hktaskgraph.h"
#include "havok/source/common/base/thread/task/hktaskqueue.h"
#include "havok/source/common/base/thread/task/hktaskscheduler.h"
#include "havok/source/common/base/types/hkbasedefs.h"
#include "havok/source/common/base/types/hkhandle.h"

template void hkArrayUtil::construct<hkFreeListArrayElement<hkTaskQueue::GraphInfo>>(hkFreeListArrayElement<hkTaskQueue::GraphInfo> *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkTaskQueue::PrioritizedTask>(hkTaskQueue::PrioritizedTask *, int, hkTaskQueue::PrioritizedTask const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkFreeListArrayElement<hkTaskQueue::GraphInfo>>(hkFreeListArrayElement<hkTaskQueue::GraphInfo> *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>(hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkTaskQueue::PrioritizedTask>(hkTaskQueue::PrioritizedTask *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkTaskScheduler::TaskInfo>(hkTaskScheduler::TaskInfo *, int, hkTrait::TraitBool<0>);
template hkTaskQueue::PrioritizedTask const * hkAddByteOffsetConst<hkTaskQueue::PrioritizedTask>(hkTaskQueue::PrioritizedTask const *, __int64);
template void hkMath::swap<hkTaskQueue::PrioritizedTask>(hkTaskQueue::PrioritizedTask &, hkTaskQueue::PrioritizedTask &);
template hkArray<hkFreeListArrayElement<hkTaskQueue::GraphInfo>, hkContainerHeapAllocator>::hkArray();
template hkArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>, hkContainerHeapAllocator>::hkArray();
template hkArray<hkTaskQueue::PrioritizedTask, hkContainerHeapAllocator>::hkArray();
template hkArray<hkTaskScheduler::TaskInfo, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkFreeListArrayElement<hkTaskQueue::GraphInfo>>::hkArrayBase();
template hkArrayBase<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>::hkArrayBase();
template hkArrayBase<hkTaskQueue::PrioritizedTask>::hkArrayBase();
template hkArrayBase<hkTaskScheduler::TaskInfo>::hkArrayBase();
template hkDebugOnlyMember<int>::hkDebugOnlyMember();
template hkFreeListArray<hkTaskQueue::GraphInfo, hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>, 8, hkTaskQueue::GraphInfo::FreeListArrayOperations>::hkFreeListArray();
template hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>::hkHandle(int);
template hkArray<hkFreeListArrayElement<hkTaskQueue::GraphInfo>, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkTaskQueue::PrioritizedTask, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkTaskScheduler::TaskInfo, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkFreeListArrayElement<hkTaskQueue::GraphInfo>>::~hkArrayBase();
template hkArrayBase<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>::~hkArrayBase();
template hkArrayBase<hkTaskQueue::PrioritizedTask>::~hkArrayBase();
template hkArrayBase<hkTaskScheduler::TaskInfo>::~hkArrayBase();
template hkMinHeap<hkTaskQueue::PrioritizedTask, hkMinHeapDefaultOperations<hkTaskQueue::PrioritizedTask>>::~hkMinHeap();
template hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant> & hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>::operator=(hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>);
template bool hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>::operator==(hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>) const;
template bool hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>::operator!=(hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>) const;
template hkFreeListArrayElement<hkTaskQueue::GraphInfo> & hkArrayBase<hkFreeListArrayElement<hkTaskQueue::GraphInfo>>::operator[](int);
template hkFreeListArrayElement<hkTaskQueue::GraphInfo> const & hkArrayBase<hkFreeListArrayElement<hkTaskQueue::GraphInfo>>::operator[](int) const;
template hkTaskQueue::PrioritizedTask & hkArrayBase<hkTaskQueue::PrioritizedTask>::operator[](int);
template hkTaskQueue::PrioritizedTask const & hkArrayBase<hkTaskQueue::PrioritizedTask>::operator[](int) const;
template hkTaskScheduler::TaskInfo const & hkArrayBase<hkTaskScheduler::TaskInfo>::operator[](int) const;
template hkTaskQueue::GraphInfo & hkFreeListArray<hkTaskQueue::GraphInfo, hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>, 8, hkTaskQueue::GraphInfo::FreeListArrayOperations>::operator[](hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>);
template hkTaskQueue::GraphInfo const & hkFreeListArray<hkTaskQueue::GraphInfo, hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>, 8, hkTaskQueue::GraphInfo::FreeListArrayOperations>::operator[](hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>) const;
template void hkArrayBase<hkFreeListArrayElement<hkTaskQueue::GraphInfo>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkTaskQueue::PrioritizedTask>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkTaskScheduler::TaskInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkTaskQueue::PrioritizedTask>::_pushBack(hkMemoryAllocator &, hkTaskQueue::PrioritizedTask const &);
template hkResult hkArrayBase<hkFreeListArrayElement<hkTaskQueue::GraphInfo>>::_reserveExactly(hkMemoryAllocator &, int);
template hkTaskQueue::PrioritizedTask * hkArrayBase<hkTaskQueue::PrioritizedTask>::begin();
template void hkArrayBase<hkFreeListArrayElement<hkTaskQueue::GraphInfo>>::clear();
template void hkArrayBase<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>::clear();
template void hkArrayBase<hkTaskQueue::PrioritizedTask>::clear();
template void hkArrayBase<hkTaskScheduler::TaskInfo>::clear();
template void hkArray<hkFreeListArrayElement<hkTaskQueue::GraphInfo>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkTaskQueue::PrioritizedTask, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkTaskScheduler::TaskInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template hkFreeListArrayElement<hkTaskQueue::GraphInfo> * hkArrayBase<hkFreeListArrayElement<hkTaskQueue::GraphInfo>>::expandByUnchecked(int);
template int hkArrayBase<hkFreeListArrayElement<hkTaskQueue::GraphInfo>>::getCapacity() const;
template int hkArrayBase<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>::getCapacity() const;
template int hkArrayBase<hkTaskQueue::PrioritizedTask>::getCapacity() const;
template int hkArrayBase<hkTaskScheduler::TaskInfo>::getCapacity() const;
template int hkArrayBase<hkFreeListArrayElement<hkTaskQueue::GraphInfo>>::getSize() const;
template int hkArrayBase<hkTaskQueue::PrioritizedTask>::getSize() const;
template hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant> hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>::invalid();
template void hkArrayBase<hkTaskQueue::PrioritizedTask>::popBack(int);
template void hkArray<hkTaskQueue::PrioritizedTask, hkContainerHeapAllocator>::pushBack(hkTaskQueue::PrioritizedTask const &);
template hkResult hkArray<hkFreeListArrayElement<hkTaskQueue::GraphInfo>, hkContainerHeapAllocator>::reserveExactly(int);
template unsigned char hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>::value() const;
template unsigned short hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>::value() const;
