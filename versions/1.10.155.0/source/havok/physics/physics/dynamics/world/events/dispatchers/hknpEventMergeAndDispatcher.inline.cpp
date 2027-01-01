// The inline functions and templates of headers that the original's compiler wrote out for hknpEventMergeAndDispatcher.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpEventMergeAndDispatcher;

#include <new>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/dynamics/world/events/dispatchers/hknpeventmergeanddispatcher.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/event/hknpcollideevents.h"

template void hkArrayUtil::constructWithCopy<hknpEventMergeAndDispatcher::TriggerEventWithCount>(hknpEventMergeAndDispatcher::TriggerEventWithCount *, int, hknpEventMergeAndDispatcher::TriggerEventWithCount const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpEventMergeAndDispatcher::TriggerEventWithCount>(hknpEventMergeAndDispatcher::TriggerEventWithCount *, int, hkTrait::TraitBool<0>);
template hknpEventMergeAndDispatcher::TriggerEventWithCount const * hkAddByteOffsetConst<hknpEventMergeAndDispatcher::TriggerEventWithCount>(hknpEventMergeAndDispatcher::TriggerEventWithCount const *, __int64);
template hkArray<hknpEventMergeAndDispatcher::TriggerEventWithCount, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hknpEventMergeAndDispatcher::TriggerEventWithCount>::hkArrayBase();
template hkArray<hknpEventMergeAndDispatcher::TriggerEventWithCount, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hknpEventMergeAndDispatcher::TriggerEventWithCount>::~hkArrayBase();
template void hkEnum<hknpTriggerEvent::Status, unsigned char>::operator=(hknpTriggerEvent::Status);
template hknpEventMergeAndDispatcher::TriggerEventWithCount & hkArrayBase<hknpEventMergeAndDispatcher::TriggerEventWithCount>::operator[](int);
template void hkArrayBase<hknpEventMergeAndDispatcher::TriggerEventWithCount>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpEventMergeAndDispatcher::TriggerEventWithCount>::_pushBack(hkMemoryAllocator &, hknpEventMergeAndDispatcher::TriggerEventWithCount const &);
template void hkArrayBase<hknpEventMergeAndDispatcher::TriggerEventWithCount>::clear();
template void hkArray<hknpEventMergeAndDispatcher::TriggerEventWithCount, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hknpEventMergeAndDispatcher::TriggerEventWithCount>::getCapacity() const;
template int hkArrayBase<hknpEventMergeAndDispatcher::TriggerEventWithCount>::getSize() const;
template void hkArray<hknpEventMergeAndDispatcher::TriggerEventWithCount, hkContainerHeapAllocator>::pushBack(hknpEventMergeAndDispatcher::TriggerEventWithCount const &);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, const hknpTriggerEvent & a0, int a1) { ::new (p) hknpEventMergeAndDispatcher::TriggerEventWithCount(a0, a1); }
#pragma inline_depth()
