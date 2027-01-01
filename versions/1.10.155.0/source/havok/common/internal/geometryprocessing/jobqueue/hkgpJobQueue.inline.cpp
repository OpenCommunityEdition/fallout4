// The inline functions and templates of headers that the original's compiler wrote out for hkgpJobQueue.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkThread;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/internal/geometryprocessing/jobqueue/hkgpjobqueue.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/memory/system/hkmemorysystem.h"
#include "havok/source/common/base/thread/thread/hkthread.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template void hkArrayUtil::constructWithCopy<hkgpJobQueue::IJob *>(hkgpJobQueue::IJob **, int, hkgpJobQueue::IJob *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkThread *>(hkThread **, int, hkThread *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkgpJobQueue::IJob *>(hkgpJobQueue::IJob **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkThread *>(hkThread **, int, hkTrait::TraitBool<1>);
template hkArray<hkgpJobQueue::IJob *, hkContainerHeapAllocator>::hkArray<hkgpJobQueue::IJob *, hkContainerHeapAllocator>();
template hkArray<hkThread *, hkContainerHeapAllocator>::hkArray(hkThread **, int, int);
template hkArrayBase<hkgpJobQueue::IJob *>::hkArrayBase<hkgpJobQueue::IJob *>();
template hkArrayBase<hkThread *>::hkArrayBase(hkThread **, int, int);
template hkFlags<hkMemorySystem::FlagBits, int>::hkFlags(int);
template hkInplaceArray<hkThread *, 8, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkArray<hkgpJobQueue::IJob *, hkContainerHeapAllocator>::~hkArray<hkgpJobQueue::IJob *, hkContainerHeapAllocator>();
template hkArray<hkThread *, hkContainerHeapAllocator>::~hkArray<hkThread *, hkContainerHeapAllocator>();
template hkArrayBase<hkgpJobQueue::IJob *>::~hkArrayBase<hkgpJobQueue::IJob *>();
template hkArrayBase<hkThread *>::~hkArrayBase<hkThread *>();
template hkInplaceArray<hkThread *, 8, hkContainerHeapAllocator>::~hkInplaceArray<hkThread *, 8, hkContainerHeapAllocator>();
template hkgpJobQueue::IJob *& hkArrayBase<hkgpJobQueue::IJob *>::operator[](int);
template hkThread *& hkArrayBase<hkThread *>::operator[](int);
template void hkArrayBase<hkgpJobQueue::IJob *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkThread *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkgpJobQueue::IJob *>::_pushBack(hkMemoryAllocator &, hkgpJobQueue::IJob *const &);
template hkResult hkArrayBase<hkThread *>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkThread *>::_setSize(hkMemoryAllocator &, int, hkThread *const &);
template hkgpJobQueue::IJob *& hkArrayBase<hkgpJobQueue::IJob *>::back();
template void hkArrayBase<hkgpJobQueue::IJob *>::clear();
template void hkArrayBase<hkThread *>::clear();
template void hkArray<hkgpJobQueue::IJob *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkThread *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkgpJobQueue::IJob *>::getCapacity() const;
template int hkArrayBase<hkThread *>::getCapacity() const;
template int hkArrayBase<hkgpJobQueue::IJob *>::getSize() const;
template int hkArrayBase<hkThread *>::getSize() const;
template void hkArrayBase<hkgpJobQueue::IJob *>::popBack(int);
template void hkArray<hkgpJobQueue::IJob *, hkContainerHeapAllocator>::pushBack(hkgpJobQueue::IJob *const &);
template void hkArrayBase<int>::removeAt(int);
template void hkArrayBase<hkgpJobQueue::IJob *>::removeAt(int);
template void hkArray<hkThread *, hkContainerHeapAllocator>::setSize(int, hkThread *const &);
