// The inline functions and templates of headers that the original's compiler wrote out for hkbHandIkModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbHandIkModifier;

#include <xmmintrin.h>
#include "havok/behavior/behavior/modifier/handik/hkbhandikmodifier.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
__m128 (*phkMath_quadAsin)(const __m128 &) = &hkMath::quadAsin;
__m128 (*phkMath_quadAcos)(const __m128 &) = &hkMath::quadAcos;
template void hkArrayUtil::construct<hkbHandIkModifier::InternalHandData>(hkbHandIkModifier::InternalHandData *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hkbHandIkModifier::Hand>(hkbHandIkModifier::Hand *, int, hkbHandIkModifier::Hand const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbHandIkModifier::Hand>(hkbHandIkModifier::Hand *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbHandIkModifier::InternalHandData>(hkbHandIkModifier::InternalHandData *, int, hkTrait::TraitBool<0>);
template hkArray<hkbHandIkModifier::Hand, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbHandIkModifier::Hand, hkContainerHeapAllocator>::hkArray();
template hkArray<hkbHandIkModifier::InternalHandData, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkbHandIkModifier::Hand>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbHandIkModifier::Hand>::hkArrayBase();
template hkArrayBase<hkbHandIkModifier::InternalHandData>::hkArrayBase();
template hkArray<hkbHandIkModifier::Hand, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbHandIkModifier::InternalHandData, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbHandIkModifier::Hand>::~hkArrayBase();
template hkArrayBase<hkbHandIkModifier::InternalHandData>::~hkArrayBase();
template hkArray<hkbHandIkModifier::Hand, hkContainerHeapAllocator> & hkArray<hkbHandIkModifier::Hand, hkContainerHeapAllocator>::operator=(hkArray<hkbHandIkModifier::Hand, hkContainerHeapAllocator> const &);
template hkbHandIkModifier::Hand & hkArrayBase<hkbHandIkModifier::Hand>::operator[](int);
template hkbHandIkModifier::Hand const & hkArrayBase<hkbHandIkModifier::Hand>::operator[](int) const;
template hkbHandIkModifier::InternalHandData & hkArrayBase<hkbHandIkModifier::InternalHandData>::operator[](int);
template void hkArrayBase<hkbHandIkModifier::Hand>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbHandIkModifier::InternalHandData>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkbHandIkModifier::Hand>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkbHandIkModifier::InternalHandData>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkbHandIkModifier::InternalHandData>::_setSize(hkMemoryAllocator &, int);
template hkbHandIkModifier::InternalHandData * hkArrayBase<hkbHandIkModifier::InternalHandData>::begin();
template void hkArrayBase<hkbHandIkModifier::Hand>::clear();
template void hkArrayBase<hkbHandIkModifier::InternalHandData>::clear();
template void hkArray<hkbHandIkModifier::Hand, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbHandIkModifier::InternalHandData, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<hkbHandIkModifier::Hand>::copy(hkbHandIkModifier::Hand *, hkbHandIkModifier::Hand const *, int);
template hkArrayBase<hkbHandIkModifier::Hand> & hkArrayBase<hkbHandIkModifier::Hand>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkbHandIkModifier::Hand> const &, hkTrait::TraitBool<0>);
template int hkArrayBase<hkbHandIkModifier::Hand>::getCapacity() const;
template int hkArrayBase<hkbHandIkModifier::InternalHandData>::getCapacity() const;
template int hkArrayBase<hkbHandIkModifier::Hand>::getSize() const;
template int hkArrayBase<hkbHandIkModifier::InternalHandData>::getSize() const;
template void hkArray<hkbHandIkModifier::InternalHandData, hkContainerHeapAllocator>::setSize(int);
