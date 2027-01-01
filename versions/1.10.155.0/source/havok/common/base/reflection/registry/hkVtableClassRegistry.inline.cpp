// The inline functions and templates of headers that the original's compiler wrote out for hkVtableClassRegistry.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

template void const * hkPointerMap<void const *, hkClass const *, hkContainerHeapAllocator>::LoadCast<void const *>(unsigned __int64);
template void const * hkPointerMap<void const *, hkClass const *, hkContainerHeapAllocator>::getKey(Dummy *) const;
template unsigned int hkPointerMap<void const *, hkClass const *, hkContainerHeapAllocator>::insert(void const *, hkClass const *);
