// The inline functions and templates of headers that the original's compiler wrote out for BSLimbCycle.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/character/hkbboneindexarray.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
template void hkArrayUtil::construct<hkArray<short, hkContainerHeapAllocator>>(hkArray<short, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkArray<short, hkContainerHeapAllocator>>(hkArray<short, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template hkArray<hkArray<short, hkContainerHeapAllocator>, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkArray<short, hkContainerHeapAllocator>>::hkArrayBase();
template hkLocalArray<hkQsTransformf>::hkLocalArray(int);
template hkRefPtr<hkbBoneIndexArray>::hkRefPtr(hkRefPtr<hkbBoneIndexArray> const &);
template hkRefPtr<hkbBoneIndexArray>::hkRefPtr(hkbBoneIndexArray *);
template hkArray<hkArray<short, hkContainerHeapAllocator>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkArray<short, hkContainerHeapAllocator>>::~hkArrayBase();
template hkLocalArray<hkQsTransformf>::~hkLocalArray();
template void hkArrayBase<short>::operator delete(void *, unsigned __int64);
template hkArray<short, hkContainerHeapAllocator> & hkArrayBase<hkArray<short, hkContainerHeapAllocator>>::operator[](int);
template void hkArrayBase<hkArray<short, hkContainerHeapAllocator>>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkArray<short, hkContainerHeapAllocator>>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkArray<short, hkContainerHeapAllocator>>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkArray<short, hkContainerHeapAllocator>>::clear();
template void hkArray<hkArray<short, hkContainerHeapAllocator>, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkArray<short, hkContainerHeapAllocator>>::getCapacity() const;
template int hkArrayBase<hkArray<short, hkContainerHeapAllocator>>::getSize() const;
template void hkArray<hkArray<short, hkContainerHeapAllocator>, hkContainerHeapAllocator>::setSize(int);
template hkBool hkLocalArray<hkQsTransformf>::wasReallocated() const;
