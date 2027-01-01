// The inline functions and templates of headers that the original's compiler wrote out for hkpConvexVerticesConnectivityUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkFreeList;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/freelist/hkfreelist.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/memory/allocator/freelist/hkfreelist.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template unsigned int hkPointerMap<unsigned int, unsigned int, hkContainerHeapAllocator>::LoadCast<unsigned int>(unsigned __int64);
template unsigned __int64 hkPointerMap<unsigned int, unsigned int, hkContainerHeapAllocator>::StoreCast<unsigned int>(unsigned int);

template void hkArrayUtil::construct<hkBool>(hkBool *, int, hkTrait::TraitBool<1>);







template hkSimdFloat32 const hkSimdFloat32::getConstant<8>();




template hkArray<hkBool, hkContainerHeapAllocator>::hkArray();



template hkArrayBase<hkBool>::hkArrayBase();
template hkInplaceArray<int, 8, hkContainerHeapAllocator>::hkInplaceArray(int);


template hkInplaceArray<hkVector4f, 32, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkPointerMap<unsigned int, unsigned int, hkContainerHeapAllocator>::hkPointerMap();



template hkArray<hkBool, hkContainerHeapAllocator>::~hkArray();




template hkArrayBase<hkBool>::~hkArrayBase();

template hkInplaceArray<int, 8, hkContainerHeapAllocator>::~hkInplaceArray();



template hkInplaceArray<hkVector4f, 32, hkContainerHeapAllocator>::~hkInplaceArray();
template hkPointerMap<unsigned int, unsigned int, hkContainerHeapAllocator>::~hkPointerMap();



template hkBool & hkArrayBase<hkBool>::operator[](int);




template void hkArrayBase<hkBool>::_clearAndDeallocate(hkMemoryAllocator &);




template hkResult hkArrayBase<hkBool>::_reserve(hkMemoryAllocator &, int);


template void hkArrayBase<hkBool>::_setSize(hkMemoryAllocator &, int);



template void hkArrayBase<hkBool>::clear();




template void hkArray<hkBool, hkContainerHeapAllocator>::clearAndDeallocate();

template Dummy * hkPointerMap<unsigned int, unsigned int, hkContainerHeapAllocator>::findKey(unsigned int) const;



template int hkArrayBase<hkBool>::getCapacity() const;



template int hkArrayBase<hkBool>::getSize() const;

template unsigned int hkPointerMap<unsigned int, unsigned int, hkContainerHeapAllocator>::getValue(Dummy *) const;
template unsigned int hkPointerMap<unsigned int, unsigned int, hkContainerHeapAllocator>::insert(unsigned int, unsigned int);
template hkBool hkPointerMap<unsigned int, unsigned int, hkContainerHeapAllocator>::isValid(Dummy *) const;


template void hkPointerMap<unsigned int, unsigned int, hkContainerHeapAllocator>::reserve(int);


template void hkArray<hkBool, hkContainerHeapAllocator>::setSize(int);
