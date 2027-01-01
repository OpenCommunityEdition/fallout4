// The inline functions and templates of headers that the original's compiler wrote out for BSAnimationGraphVisitation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/node/hkbnodeinfo.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"

template void hkArrayUtil::destruct<hkbNodeChildInfo>(hkbNodeChildInfo *, int, hkTrait::TraitBool<0>);
template hkbNodeChildInfo * hkAllocateStack<hkbNodeChildInfo>(int, char const *);
template void hkDeallocateStack<hkbNodeChildInfo>(hkbNodeChildInfo *, int);
template hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>::hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>();
template hkArrayBase<hkbNodeChildInfo>::hkArrayBase<hkbNodeChildInfo>();
template hkLocalArray<hkbNodeChildInfo>::hkLocalArray(int);
template hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>::~hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>();
template hkArrayBase<hkbNodeChildInfo>::~hkArrayBase<hkbNodeChildInfo>();
template hkLocalArray<hkbNodeChildInfo>::~hkLocalArray<hkbNodeChildInfo>();
template hkbNodeChildInfo & hkArrayBase<hkbNodeChildInfo>::operator[](int);
template void hkArrayBase<hkbNodeChildInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbNodeChildInfo>::clear();
template void hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkbNodeChildInfo>::getCapacity() const;
template int hkArrayBase<hkbNodeChildInfo>::getSize() const;
template hkBool hkLocalArray<hkbNodeChildInfo>::wasReallocated() const;
