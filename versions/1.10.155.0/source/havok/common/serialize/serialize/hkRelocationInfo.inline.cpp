// The inline functions and templates of headers that the original's compiler wrote out for hkRelocationInfo.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <new>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/stringmap/hkstoragestringmap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/serialize/serialize/hkrelocationinfo.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::constructWithCopy<hkRelocationInfo::Import>(hkRelocationInfo::Import *, int, hkRelocationInfo::Import const &, hkTrait::TraitBool<1>);
template void * hkStorageStringMap<int, hkContainerHeapAllocator>::operator new(unsigned __int64);
template void hkStorageStringMap<int, hkContainerHeapAllocator>::operator delete(void *, unsigned __int64);
template void hkArrayBase<hkRelocationInfo::Import>::_pushBack(hkMemoryAllocator &, hkRelocationInfo::Import const &);
template void hkArray<hkRelocationInfo::Import, hkContainerHeapAllocator>::pushBack(hkRelocationInfo::Import const &);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, int a0, const char * a1) { ::new (p) hkRelocationInfo::Import(a0, a1); }
#pragma inline_depth()
