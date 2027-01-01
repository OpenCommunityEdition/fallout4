// The inline functions and templates of headers that the original's compiler wrote out for hkSingleton.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/object/hksingleton.h"

template hkStringMap<hkSingletonInitNode const *, hkContainerHeapAllocator>::hkStringMap<hkSingletonInitNode const *, hkContainerHeapAllocator>();
template hkSingletonInitNode const * hkStringMap<hkSingletonInitNode const *, hkContainerHeapAllocator>::getWithDefault(char const *, hkSingletonInitNode const *) const;
template void hkStringMap<hkSingletonInitNode const *, hkContainerHeapAllocator>::insert(char const *, hkSingletonInitNode const *);
