// The inline functions and templates of headers that the original's compiler wrote out for hkaSkeletonUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"

template void hkArrayUtil::constructWithCopy<hkBool>(hkBool *, int, hkBool const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkBool>(hkBool *, int, hkTrait::TraitBool<1>);
template hkBool * hkAllocateStack<hkBool>(int, char const *);
template void hkDeallocateStack<hkBool>(hkBool *, int);
template hkArray<hkBool, hkContainerHeapAllocator>::hkArray<hkBool, hkContainerHeapAllocator>();
template hkArrayBase<hkBool>::hkArrayBase<hkBool>();
template hkInplaceArray<unsigned int, 8, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkLocalArray<hkBool>::hkLocalArray(int);
template hkArray<hkBool, hkContainerHeapAllocator>::~hkArray<hkBool, hkContainerHeapAllocator>();
template hkArrayBase<hkBool>::~hkArrayBase<hkBool>();
template hkInplaceArray<unsigned int, 8, hkContainerHeapAllocator>::~hkInplaceArray<unsigned int, 8, hkContainerHeapAllocator>();
template hkLocalArray<hkBool>::~hkLocalArray<hkBool>();
template hkArray<unsigned int, hkContainerHeapAllocator> & hkInplaceArray<unsigned int, 8, hkContainerHeapAllocator>::operator=(hkInplaceArray<unsigned int, 8, hkContainerHeapAllocator> const &);
template hkBool & hkArrayBase<hkBool>::operator[](int);
template void hkArrayBase<hkBool>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkBool>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<short>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkBool>::_setSize(hkMemoryAllocator &, int, hkBool const &);
template void hkArrayBase<hkBool>::clear();
template void hkArray<hkBool, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkBool>::getCapacity() const;
template void hkArray<short, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkBool, hkContainerHeapAllocator>::setSize(int, hkBool const &);
template hkBool hkLocalArray<hkBool>::wasReallocated() const;
