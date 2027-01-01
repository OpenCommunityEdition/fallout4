// The inline functions and templates of headers that the original's compiler wrote out for hkJobQueue.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkJob;
class __declspec(dllexport) hkSemaphore;
class __declspec(dllexport) hkHardwareInfo;

#include <new>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/queue/hkqueue.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/system/hardware/hkhardwareinfo.h"
#include "havok/common/base/thread/jobqueue/hkjobqueue.h"
#include "havok/common/base/thread/semaphore/hksemaphore.h"
#include "havok/common/base/thread/thread/hkthreadlocaldata.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/queue/hkqueue.h"
#include "havok/source/common/base/thread/jobqueue/hkjobqueue.h"
#include "havok/source/common/base/thread/semaphore/hksemaphore.h"
#include "havok/source/common/base/thread/thread/hkthreadlocaldata.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template void hkArrayUtil::construct<hkJobQueue::CustomJobTypeSetup>(hkJobQueue::CustomJobTypeSetup *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkJobQueue::CustomJobTypeSetup>(hkJobQueue::CustomJobTypeSetup *, int, hkTrait::TraitBool<0>);
template hkJobQueue::JobQueueEntry * hkAllocateChunk<hkJobQueue::JobQueueEntry>(int, int);
template void hkDeallocateChunk<hkJobQueue::JobQueueEntry>(hkJobQueue::JobQueueEntry *, int, int);
template hkArray<int, hkContainerHeapAllocator>::hkArray(hkArray<int, hkContainerHeapAllocator> const &);
template hkArray<hkJobQueue::CustomJobTypeSetup, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkJobQueue::CustomJobTypeSetup>::hkArrayBase();
template hkEnum<hkJobSpuType, unsigned char>::hkEnum();
template hkEnum<hkJobType, unsigned char>::hkEnum();
template hkQueue<hkJobQueue::JobQueueEntry>::hkQueue();
template hkThreadLocalData<int>::hkThreadLocalData();
template hkArray<hkJobQueue::CustomJobTypeSetup, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkJobQueue::CustomJobTypeSetup>::~hkArrayBase();
template hkQueue<hkJobQueue::JobQueueEntry>::~hkQueue();
template hkThreadLocalData<int>::~hkThreadLocalData();
template hkBool hkEnum<hkJobType, unsigned char>::operator==(hkJobType) const;
template hkJob *const & hkArrayBase<hkJob *>::operator[](int) const;
template hkJobQueue::CustomJobTypeSetup & hkArrayBase<hkJobQueue::CustomJobTypeSetup>::operator[](int);
template struct EmitConversion<hkEnum<hkJobType, unsigned char>, hkJobType>;
template void hkArrayBase<hkJobQueue::CustomJobTypeSetup>::_clearAndDeallocate(hkMemoryAllocator &);
template hkJobQueue::CustomJobTypeSetup & hkArrayBase<hkJobQueue::CustomJobTypeSetup>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkJobQueue::CustomJobTypeSetup>::clear();
template void hkArray<hkJobQueue::CustomJobTypeSetup, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::copy(hkArray<int, hkContainerHeapAllocator> *, hkArray<int, hkContainerHeapAllocator> const *, int);
template void hkQueue<hkJobQueue::JobQueueEntry>::enqueue(hkJobQueue::JobQueueEntry const &);
template void hkQueue<hkJobQueue::JobQueueEntry>::enqueueInFront(hkJobQueue::JobQueueEntry const &);
template hkJobQueue::CustomJobTypeSetup & hkArray<hkJobQueue::CustomJobTypeSetup, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkJobQueue::CustomJobTypeSetup>::getCapacity() const;
template int hkArrayBase<hkJob *>::getSize() const;
template int hkArrayBase<hkJobQueue::CustomJobTypeSetup>::getSize() const;
template int hkQueue<hkJobQueue::JobQueueEntry>::getSize() const;
template void hkQueue<hkJobQueue::JobQueueEntry>::increaseCapacity();
template hkBool hkQueue<hkJobQueue::JobQueueEntry>::isEmpty() const;
template void hkQueue<hkJobQueue::JobQueueEntry>::releaseMemory();
template void hkQueue<hkJobQueue::JobQueueEntry>::setCapacity(int);
template void hkThreadLocalData<int>::setData(int);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hkJobQueue::JobQueueEntry(); }
#pragma inline_depth()
