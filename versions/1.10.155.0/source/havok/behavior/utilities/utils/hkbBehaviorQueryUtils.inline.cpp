// The inline functions and templates of headers that the original's compiler wrote out for hkbBehaviorQueryUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hklocalpointermap.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/utils/hkbutils.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

template void hkArrayUtil::construct<hkbUtils::NodeBehaviorPair>(hkbUtils::NodeBehaviorPair *, int, hkTrait::TraitBool<0>);
template hkLocalPointerMap<int, bool, hkContainerHeapAllocator>::hkLocalPointerMap(int);
template hkPointerMap<int, bool, hkContainerHeapAllocator>::hkPointerMap(hkPointerMap<int, bool, hkContainerHeapAllocator>::InternalInitializer);
template hkPointerMap<int, bool, hkContainerHeapAllocator>::hkPointerMap<int, bool, hkContainerHeapAllocator>();
template hkStringMap<bool, hkContainerHeapAllocator>::hkStringMap<bool, hkContainerHeapAllocator>();
template hkLocalPointerMap<int, bool, hkContainerHeapAllocator>::~hkLocalPointerMap<int, bool, hkContainerHeapAllocator>();
template hkPointerMap<int, bool, hkContainerHeapAllocator>::~hkPointerMap<int, bool, hkContainerHeapAllocator>();
template hkbUtils::NodeBehaviorPair & hkArrayBase<hkbUtils::NodeBehaviorPair>::_expandOne(hkMemoryAllocator &);
template void hkPointerMap<int, bool, hkContainerHeapAllocator>::clear();
template hkbUtils::NodeBehaviorPair & hkArray<hkbUtils::NodeBehaviorPair, hkContainerHeapAllocator>::expandOne();
template hkBool hkStringMap<bool, hkContainerHeapAllocator>::hasKey(char const *) const;
template void hkStringMap<bool, hkContainerHeapAllocator>::insert(char const *, bool);
template hkResult hkArray<short, hkContainerHeapAllocator>::reserve(int);
template void hkPointerMap<int, bool, hkContainerHeapAllocator>::reserve(int);
