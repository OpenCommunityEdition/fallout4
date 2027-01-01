// The inline functions and templates of headers that the original's compiler wrote out for hkStringPtr.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<char>(char *, int, hkTrait::TraitBool<1>);
template char * hkAllocate<char>(int, int);
template hkArray<char, hkContainerHeapAllocator>::hkArray(char *, int, int);
template hkArrayBase<char>::hkArrayBase(char *, int, int);
template hkInplaceArray<char, 255, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkArray<char, hkContainerHeapAllocator>::~hkArray<char, hkContainerHeapAllocator>();
template hkArrayBase<char>::~hkArrayBase<char>();
template hkInplaceArray<char, 255, hkContainerHeapAllocator>::~hkInplaceArray<char, 255, hkContainerHeapAllocator>();
template void hkArrayBase<char>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<char>::_reserve(hkMemoryAllocator &, int);
template char * hkArrayBase<char>::begin();
template void hkArrayBase<char>::clear();
template void hkArray<char, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<char>::getCapacity() const;
template hkResult hkArray<char, hkContainerHeapAllocator>::reserve(int);
