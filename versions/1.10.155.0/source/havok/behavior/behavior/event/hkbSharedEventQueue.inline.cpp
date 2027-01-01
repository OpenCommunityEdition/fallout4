// The inline functions and templates of headers that the original's compiler wrote out for hkbSharedEventQueue.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/behavior/behavior/event/hkbeventqueue.h"
#include "havok/behavior/behavior/event/hkbsharedeventqueue.h"
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

template int hkPointerMap<hkbCharacter const *, int, hkContainerHeapAllocator>::LoadCast<int>(unsigned __int64);
template hkbEventQueue * hkPointerMap<hkbCharacter const *, hkbEventQueue *, hkContainerHeapAllocator>::LoadCast<hkbEventQueue *>(unsigned __int64);
template void hkArrayUtil::construct<hkbSharedEventQueue::QueueEntry>(hkbSharedEventQueue::QueueEntry *, int, hkTrait::TraitBool<0>);
template void hkAlgorithm::quickSort<hkbSharedEventQueue::QueueEntry, hkBool (*)(hkbSharedEventQueue::QueueEntry const &, hkbSharedEventQueue::QueueEntry const &)>(hkbSharedEventQueue::QueueEntry *, int, hkBool (*)(hkbSharedEventQueue::QueueEntry const &, hkbSharedEventQueue::QueueEntry const &));
template void hkAlgorithm::quickSortRecursive<hkbSharedEventQueue::QueueEntry, hkBool (*)(hkbSharedEventQueue::QueueEntry const &, hkbSharedEventQueue::QueueEntry const &)>(hkbSharedEventQueue::QueueEntry *, int, int, hkBool (*)(hkbSharedEventQueue::QueueEntry const &, hkbSharedEventQueue::QueueEntry const &));
template hkbSharedEventQueue::QueueEntry & hkArrayBase<hkbSharedEventQueue::QueueEntry>::operator[](int);
template hkbEventQueue * hkPointerMapCast<hkbEventQueue *, unsigned __int64>::LoadCast(unsigned __int64);
template hkResult hkArrayBase<hkbSharedEventQueue::QueueEntry>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkbSharedEventQueue::QueueEntry>::_setSize(hkMemoryAllocator &, int);
template hkbSharedEventQueue::QueueEntry * hkArrayBase<hkbSharedEventQueue::QueueEntry>::begin();
template int hkPointerMap<hkbCharacter const *, int, hkContainerHeapAllocator>::getWithDefault(hkbCharacter const *, int) const;
template hkbEventQueue * hkPointerMap<hkbCharacter const *, hkbEventQueue *, hkContainerHeapAllocator>::getWithDefault(hkbCharacter const *, hkbEventQueue *) const;
template void hkArray<hkbSharedEventQueue::QueueEntry, hkContainerHeapAllocator>::setSize(int);
