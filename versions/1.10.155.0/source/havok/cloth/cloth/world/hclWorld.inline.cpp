// The inline functions and templates of headers that the original's compiler wrote out for hclWorld.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclOperatorExecutionData;
class __declspec(dllexport) hclWorldListener;

#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/thread/jobqueue/hkjobqueue.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/cloth/cloth/action/hclaction.h"
#include "havok/source/cloth/cloth/buffer/hclbuffer.h"
#include "havok/source/cloth/cloth/cloth/hclclothinstance.h"
#include "havok/source/cloth/cloth/collide/hclcollidable.h"
#include "havok/source/cloth/cloth/job/fullcloth/hclfullclothjob.h"
#include "havok/source/cloth/cloth/operator/hcloperatorexecutiondata.h"
#include "havok/source/cloth/cloth/state/hclclothstate.h"
#include "havok/source/cloth/cloth/transformset/hcltransformset.h"
#include "havok/source/cloth/cloth/world/hclworldlistener.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/thread/jobqueue/hkjobqueue.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void hkArrayUtil::constructWithCopy<hclClothInstance *>(hclClothInstance **, int, hclClothInstance *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hclWorldListener *>(hclWorldListener **, int, hclWorldListener *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hclAction const *>(hclAction const **, int, hclAction const *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hclCollidable const *>(hclCollidable const **, int, hclCollidable const *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hclFullClothJob>(hclFullClothJob *, int, hclFullClothJob const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclClothInstance *>(hclClothInstance **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hclWorldListener *>(hclWorldListener **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hclAction const *>(hclAction const **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hclCollidable const *>(hclCollidable const **, int, hkTrait::TraitBool<1>);
template hclFullClothJob const * hkAddByteOffsetConst<hclFullClothJob>(hclFullClothJob const *, __int64);
template void hkAlgorithm::quickSort<hclClothInstance *, bool (*)(hclClothInstance *, hclClothInstance *)>(hclClothInstance **, int, bool (*)(hclClothInstance *, hclClothInstance *));
template void hkAlgorithm::quickSortRecursive<hclClothInstance *, bool (*)(hclClothInstance *, hclClothInstance *)>(hclClothInstance **, int, int, bool (*)(hclClothInstance *, hclClothInstance *));
template hkArray<hclClothInstance *, hkContainerHeapAllocator>::hkArray();
template hkArray<hclWorldListener *, hkContainerHeapAllocator>::hkArray();
template hkArray<hclAction const *, hkContainerHeapAllocator>::hkArray();
template hkArray<hclCollidable const *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclClothInstance *>::hkArrayBase();
template hkArrayBase<hclWorldListener *>::hkArrayBase();
template hkArrayBase<hclAction const *>::hkArrayBase();
template hkArrayBase<hclCollidable const *>::hkArrayBase();
template hkArray<hclClothInstance *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclWorldListener *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclAction const *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclCollidable const *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclClothInstance *>::~hkArrayBase();
template hkArrayBase<hclWorldListener *>::~hkArrayBase();
template hkArrayBase<hclAction const *>::~hkArrayBase();
template hkArrayBase<hclCollidable const *>::~hkArrayBase();
template hclBuffer *const & hkArrayBase<hclBuffer *>::operator[](int) const;
template hclClothInstance *& hkArrayBase<hclClothInstance *>::operator[](int);
template hclClothInstance *const & hkArrayBase<hclClothInstance *>::operator[](int) const;
template hclCollidable *const & hkArrayBase<hclCollidable *>::operator[](int) const;
template hclTransformSet *const & hkArrayBase<hclTransformSet *>::operator[](int) const;
template hclWorldListener *& hkArrayBase<hclWorldListener *>::operator[](int);
template hclAction const *& hkArrayBase<hclAction const *>::operator[](int);
template hclCollidable const *& hkArrayBase<hclCollidable const *>::operator[](int);
template hclClothState::BufferAccess const & hkArrayBase<hclClothState::BufferAccess>::operator[](int) const;
template void hkArrayBase<hclClothInstance *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclWorldListener *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclAction const *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclCollidable const *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclClothInstance *>::_pushBack(hkMemoryAllocator &, hclClothInstance *const &);
template void hkArrayBase<hclWorldListener *>::_pushBack(hkMemoryAllocator &, hclWorldListener *const &);
template void hkArrayBase<hclAction const *>::_pushBack(hkMemoryAllocator &, hclAction const *const &);
template void hkArrayBase<hclCollidable const *>::_pushBack(hkMemoryAllocator &, hclCollidable const *const &);
template void hkArrayBase<hclFullClothJob>::_pushBack(hkMemoryAllocator &, hclFullClothJob const &);
template hkResult hkArrayBase<void *>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<void *>::_setSize(hkMemoryAllocator &, int, void *const &);
template void hkArrayBase<hclClothInstance *>::clear();
template void hkArrayBase<hclWorldListener *>::clear();
template void hkArrayBase<hclAction const *>::clear();
template void hkArrayBase<hclCollidable const *>::clear();
template void hkArray<hclClothInstance *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclWorldListener *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclAction const *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclCollidable const *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclClothInstance *>::getCapacity() const;
template int hkArrayBase<hclWorldListener *>::getCapacity() const;
template int hkArrayBase<hclAction const *>::getCapacity() const;
template int hkArrayBase<hclCollidable const *>::getCapacity() const;
template int hkArrayBase<hclCollidable *>::getSize() const;
template int hkArrayBase<hclWorldListener *>::getSize() const;
template int hkArrayBase<hclAction const *>::getSize() const;
template int hkArrayBase<hclCollidable const *>::getSize() const;
template int hkArrayBase<hclClothState::BufferAccess>::getSize() const;
template int hkArrayBase<hclWorldListener *>::indexOf(hclWorldListener *const &, int, int) const;
template int hkArrayBase<hclAction const *>::indexOf(hclAction const *const &, int, int) const;
template int hkArrayBase<hclCollidable const *>::indexOf(hclCollidable const *const &, int, int) const;
template struct Emit<void (hkJobQueue::hkJobHandlerFuncs::*)(hkJobQueue::JobStatus (__cdecl **)(hkJobQueue &, hkJobQueue::JobQueueEntry &), int), &hkJobQueue::hkJobHandlerFuncs::initProcessJobFuncs>;
template void hkArray<hclClothInstance *, hkContainerHeapAllocator>::pushBack(hclClothInstance *const &);
template void hkArray<hclWorldListener *, hkContainerHeapAllocator>::pushBack(hclWorldListener *const &);
template void hkArray<hclAction const *, hkContainerHeapAllocator>::pushBack(hclAction const *const &);
template void hkArray<hclCollidable const *, hkContainerHeapAllocator>::pushBack(hclCollidable const *const &);
template void hkArray<hclFullClothJob, hkContainerHeapAllocator>::pushBack(hclFullClothJob const &);
template struct Emit<void (hkJobQueue::hkJobHandlerFuncs::*)(unsigned char, hkJobQueue::JobStatus (*)(hkJobQueue &, hkJobQueue::JobQueueEntry &)), &hkJobQueue::hkJobHandlerFuncs::registerProcessJobFunc>;
template void hkArrayBase<hclClothInstance *>::removeAt(int);
template void hkArrayBase<hclWorldListener *>::removeAt(int);
template void hkArrayBase<hclAction const *>::removeAt(int);
template void hkArrayBase<hclCollidable const *>::removeAt(int);
template void hkArray<void *, hkContainerHeapAllocator>::setSize(int, void *const &);
