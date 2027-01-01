// The inline functions and templates of headers that the original's compiler wrote out for hkbParametricMotionTriangulatorInternal.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector2f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"

template void hkArrayUtil::construct<hkVector2f>(hkVector2f *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkVector2f>(hkVector2f *, int, hkTrait::TraitBool<1>);
template hkVector2f * hkAllocateStack<hkVector2f>(int, char const *);
template void hkDeallocateStack<hkVector2f>(hkVector2f *, int);
template hkArray<hkVector2f, hkContainerHeapAllocator>::hkArray<hkVector2f, hkContainerHeapAllocator>();
template hkArrayBase<hkVector2f>::hkArrayBase<hkVector2f>();
template hkLocalArray<hkVector2f>::hkLocalArray(int);
template hkArray<hkVector2f, hkContainerHeapAllocator>::~hkArray<hkVector2f, hkContainerHeapAllocator>();
template hkArrayBase<hkVector2f>::~hkArrayBase<hkVector2f>();
template hkLocalArray<hkVector2f>::~hkLocalArray<hkVector2f>();
template hkVector2f & hkArrayBase<hkVector2f>::operator[](int);
template void hkArrayBase<hkVector2f>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkVector2f>::clear();
template void hkArray<hkVector2f, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkVector2f>::getCapacity() const;
template void hkArrayBase<hkVector2f>::setSizeUnchecked(int);
template hkBool hkLocalArray<hkVector2f>::wasReallocated() const;
