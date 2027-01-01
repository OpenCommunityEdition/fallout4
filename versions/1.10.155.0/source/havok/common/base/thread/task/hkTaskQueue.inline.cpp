// The inline functions and templates of headers that the original's compiler wrote out for hkTaskQueue.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkTaskQueue;
class __declspec(dllexport) hkTaskScheduler;

#include <new>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/freelistarray/hkfreelistarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/minheap/hkminheap.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/thread/task/hktaskqueue.h"
#include "havok/common/base/thread/task/hktaskscheduler.h"
#include "havok/common/base/types/hkbasedefs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/freelistarray/hkfreelistarray.h"
#include "havok/source/common/base/container/minheap/hkminheap.h"
#include "havok/source/common/base/thread/task/hktaskgraph.h"
#include "havok/source/common/base/thread/task/hktaskqueue.h"
#include "havok/source/common/base/thread/task/hktaskscheduler.h"
#include "havok/source/common/base/types/hkbasedefs.h"
#include "havok/source/common/base/types/hkhandle.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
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
template hkFreeListArray<hkTaskQueue::GraphInfo, hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>, 8, hkTaskQueue::GraphInfo::FreeListArrayOperations>::~hkFreeListArray();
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
template void hkFreeListArray<hkTaskQueue::GraphInfo, hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>, 8, hkTaskQueue::GraphInfo::FreeListArrayOperations>::_clear(hkTrait::TraitBool<1>);
template void hkArrayBase<hkFreeListArrayElement<hkTaskQueue::GraphInfo>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkTaskQueue::PrioritizedTask>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkTaskScheduler::TaskInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template int hkMinHeap<hkTaskQueue::PrioritizedTask, hkMinHeapDefaultOperations<hkTaskQueue::PrioritizedTask>>::_getSmallerChild(int) const;
template unsigned int hkFreeListArray<hkTaskQueue::GraphInfo, hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>, 8, hkTaskQueue::GraphInfo::FreeListArrayOperations>::_isAllocated(hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>, hkTrait::TraitBool<1>) const;
template void hkArrayBase<hkTaskQueue::PrioritizedTask>::_pushBack(hkMemoryAllocator &, hkTaskQueue::PrioritizedTask const &);
template hkResult hkArrayBase<hkFreeListArrayElement<hkTaskQueue::GraphInfo>>::_reserveExactly(hkMemoryAllocator &, int);
template void hkMinHeap<hkTaskQueue::PrioritizedTask, hkMinHeapDefaultOperations<hkTaskQueue::PrioritizedTask>>::addEntry(hkTaskQueue::PrioritizedTask const &);
template hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant> hkFreeListArray<hkTaskQueue::GraphInfo, hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>, 8, hkTaskQueue::GraphInfo::FreeListArrayOperations>::allocate();
template hkTaskQueue::PrioritizedTask * hkArrayBase<hkTaskQueue::PrioritizedTask>::begin();
template struct Emit<void (hkTaskQueue::GraphInfo::*)() const, &hkTaskQueue::GraphInfo::checkThreadOwnership>;
template void hkArrayBase<hkFreeListArrayElement<hkTaskQueue::GraphInfo>>::clear();
template void hkArrayBase<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>::clear();
template void hkArrayBase<hkTaskQueue::PrioritizedTask>::clear();
template void hkArrayBase<hkTaskScheduler::TaskInfo>::clear();
template void hkFreeListArray<hkTaskQueue::GraphInfo, hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>, 8, hkTaskQueue::GraphInfo::FreeListArrayOperations>::clear();
template void hkArray<hkFreeListArrayElement<hkTaskQueue::GraphInfo>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkTaskQueue::PrioritizedTask, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkTaskScheduler::TaskInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template hkFreeListArrayElement<hkTaskQueue::GraphInfo> * hkArrayBase<hkFreeListArrayElement<hkTaskQueue::GraphInfo>>::expandByUnchecked(int);
template int hkArrayBase<hkFreeListArrayElement<hkTaskQueue::GraphInfo>>::getCapacity() const;
template int hkArrayBase<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>::getCapacity() const;
template int hkArrayBase<hkTaskQueue::PrioritizedTask>::getCapacity() const;
template int hkArrayBase<hkTaskScheduler::TaskInfo>::getCapacity() const;
template hkArray<hkTaskQueue::PrioritizedTask, hkContainerHeapAllocator> & hkMinHeap<hkTaskQueue::PrioritizedTask, hkMinHeapDefaultOperations<hkTaskQueue::PrioritizedTask>>::getContents();
template hkTaskQueue::PrioritizedTask & hkMinHeap<hkTaskQueue::PrioritizedTask, hkMinHeapDefaultOperations<hkTaskQueue::PrioritizedTask>>::getEntry(int);
template int hkMinHeap<hkTaskQueue::PrioritizedTask, hkMinHeapDefaultOperations<hkTaskQueue::PrioritizedTask>>::getLeftChild(int);
template struct Emit<unsigned int (*)(const hkTaskQueue::GraphInfo &), &hkTaskQueue::GraphInfo::FreeListArrayOperations::getNext>;
template int hkMinHeap<hkTaskQueue::PrioritizedTask, hkMinHeapDefaultOperations<hkTaskQueue::PrioritizedTask>>::getParent(int);
template int hkMinHeap<hkTaskQueue::PrioritizedTask, hkMinHeapDefaultOperations<hkTaskQueue::PrioritizedTask>>::getRightChild(int);
template int hkArrayBase<hkFreeListArrayElement<hkTaskQueue::GraphInfo>>::getSize() const;
template int hkArrayBase<hkTaskQueue::PrioritizedTask>::getSize() const;
template struct Emit<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> (hkTaskQueue::PrioritizedTask::*)() const, &hkTaskQueue::PrioritizedTask::getTaskId>;
template hkTaskQueue::PrioritizedTask const & hkMinHeap<hkTaskQueue::PrioritizedTask, hkMinHeapDefaultOperations<hkTaskQueue::PrioritizedTask>>::getTop() const;
template hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant> hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>::invalid();
template unsigned int hkFreeListArray<hkTaskQueue::GraphInfo, hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>, 8, hkTaskQueue::GraphInfo::FreeListArrayOperations>::isAllocated(hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>) const;
template unsigned int hkMinHeap<hkTaskQueue::PrioritizedTask, hkMinHeapDefaultOperations<hkTaskQueue::PrioritizedTask>>::isEmpty() const;
template struct Emit<unsigned int (*)(const hkTaskQueue::GraphInfo &), &hkTaskQueue::GraphInfo::FreeListArrayOperations::isEmpty>;
template unsigned int hkMinHeapDefaultOperations<hkTaskQueue::PrioritizedTask>::lessThan(hkTaskQueue::PrioritizedTask const &, hkTaskQueue::PrioritizedTask const &);
template void hkArrayBase<hkTaskQueue::PrioritizedTask>::popBack(int);
template void hkMinHeap<hkTaskQueue::PrioritizedTask, hkMinHeapDefaultOperations<hkTaskQueue::PrioritizedTask>>::popTop();
template void hkArray<hkTaskQueue::PrioritizedTask, hkContainerHeapAllocator>::pushBack(hkTaskQueue::PrioritizedTask const &);
template void hkFreeListArray<hkTaskQueue::GraphInfo, hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>, 8, hkTaskQueue::GraphInfo::FreeListArrayOperations>::release(hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>);
template void hkMinHeap<hkTaskQueue::PrioritizedTask, hkMinHeapDefaultOperations<hkTaskQueue::PrioritizedTask>>::removeEntry(int);
template hkResult hkArray<hkFreeListArrayElement<hkTaskQueue::GraphInfo>, hkContainerHeapAllocator>::reserveExactly(int);
template struct Emit<void (*)(hkTaskQueue::GraphInfo &, unsigned int), &hkTaskQueue::GraphInfo::FreeListArrayOperations::setEmpty>;
template void hkMinHeapDefaultOperations<hkTaskQueue::PrioritizedTask>::setIndex(hkTaskQueue::PrioritizedTask const &, int);
template struct Emit<void (hkTaskQueue::PrioritizedTask::*)(unsigned char, hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>), &hkTaskQueue::PrioritizedTask::setPriorityAndTaskId>;
template unsigned char hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>::value() const;
template unsigned short hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>::value() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hkTaskQueue::GraphInfo(); }
void EmitCall2(void *p) { ::new (p) hkTaskQueue::PrioritizedTask(); }
void EmitCall3(hkTaskQueue::EmptyTask *p) { p->hkTaskQueue::EmptyTask::process(); }
#pragma inline_depth()
