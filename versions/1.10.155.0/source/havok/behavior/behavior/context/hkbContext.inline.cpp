// The inline functions and templates of headers that the original's compiler wrote out for hkbContext.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbEventBase;

#include "havok/behavior/behavior/event/hkbsharedeventqueue.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/node/hkbnodeinfo.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template void hkArrayUtil::constructWithCopy<hkbSharedEventQueue::QueueEntry>(hkbSharedEventQueue::QueueEntry *, int, hkbSharedEventQueue::QueueEntry const &, hkTrait::TraitBool<0>);
template hkbSharedEventQueue::QueueEntry const * hkAddByteOffsetConst<hkbSharedEventQueue::QueueEntry>(hkbSharedEventQueue::QueueEntry const *, __int64);
template void hkArrayBase<hkbSharedEventQueue::QueueEntry>::_pushBack(hkMemoryAllocator &, hkbSharedEventQueue::QueueEntry const &);
template unsigned int hkFlags<hkbNodeInfo::Flags, signed char>::anyIsSet(signed char) const;
template int hkArrayBase<hkbSharedEventQueue::QueueEntry>::getCapacity() const;
template void hkArray<hkbSharedEventQueue::QueueEntry, hkContainerHeapAllocator>::pushBack(hkbSharedEventQueue::QueueEntry const &);
