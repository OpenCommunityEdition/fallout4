// The inline functions and templates of headers that the original's compiler wrote out for hkTrackerTypeTreeCache.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkTrackerTypeTreeNode;
class __declspec(dllexport) hkTrackerTypeTreeCache;

#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/reflection/typetree/hktrackertypetreecache.h"
#include "havok/common/base/reflection/typetree/hktrackertypetreenode.h"
#include "havok/common/base/types/hkbasetypes.h"

template hkStringMap<hkTrackerTypeTreeNode const *, hkContainerHeapAllocator>::hkStringMap<hkTrackerTypeTreeNode const *, hkContainerHeapAllocator>();
template hkStringMap<hkTrackerTypeTreeNode const *, hkContainerHeapAllocator>::~hkStringMap<hkTrackerTypeTreeNode const *, hkContainerHeapAllocator>();
template char & hkFixedArray<char>::operator[](int);
template void hkStringMap<hkTrackerTypeTreeNode const *, hkContainerHeapAllocator>::clear();
template Dummy * hkStringMap<hkTrackerTypeTreeNode const *, hkContainerHeapAllocator>::findKey(char const *) const;
template hkTrackerTypeTreeNode const * hkStringMap<hkTrackerTypeTreeNode const *, hkContainerHeapAllocator>::getValue(Dummy *) const;
template hkTrackerTypeTreeNode const * hkStringMap<hkTrackerTypeTreeNode const *, hkContainerHeapAllocator>::getWithDefault(char const *, hkTrackerTypeTreeNode const *) const;
template void hkStringMap<hkTrackerTypeTreeNode const *, hkContainerHeapAllocator>::insert(char const *, hkTrackerTypeTreeNode const *);
template hkBool hkStringMap<hkTrackerTypeTreeNode const *, hkContainerHeapAllocator>::isValid(Dummy *) const;
