// The inline functions and templates of headers that the original's compiler wrote out for hkcdPlanarGeometryPlanesCollection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkcdPlanarGeometryPlanesCollection;
class __declspec(dllexport) hkInt64Vector4;
class __declspec(dllexport) hkIntVector;
class __declspec(dllexport) hkVector4d;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/largeint/hkint64vector4.h"
#include "havok/common/base/math/largeint/hksimdint.h"
#include "havok/common/base/math/largeint/sse/hksseint64vector4.inl"
#include "havok/common/base/math/largeint/sse/hkssesimdint128.inl"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hkvector4d.h"
#include "havok/common/base/math/vector/hkvector4dcomparison.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryplanescollection.h"
#include "havok/geometry/collide/datastructures/planar/predicates/hkcdplanargeometrypredicates.h"
#include "havok/geometry/collide/datastructures/planar/primitives/hkcdplanargeometryprimitives.h"
#include "havok/source/common/base/container/array/hkarray.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

int (*phkMath_countBitsSet)(unsigned int) = &hkMath::countBitsSet;
void (*phkSimdInt128Impl_shlHelper_64_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shlHelper<64, 1>;
void (*phkSimdInt128Impl_shlHelper_32_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shlHelper<32, 1>;
void (*phkSimdInt128Impl_shlHelper_16_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shlHelper<16, 1>;
void (*phkSimdInt128Impl_shlHelper_8_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shlHelper<8, 1>;
void (*phkSimdInt128Impl_shlHelper_4_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shlHelper<4, 1>;
void (*phkSimdInt128Impl_shlHelper_2_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shlHelper<2, 1>;
void (*phkSimdInt128Impl_shlHelper_1_0)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shlHelper<1, 0>;
void (*phkSimdInt128Impl_shrHelper_64_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shrHelper<64, 1>;
void (*phkSimdInt128Impl_shrHelper_32_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shrHelper<32, 1>;
void (*phkSimdInt128Impl_shrHelper_16_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shrHelper<16, 1>;
void (*phkSimdInt128Impl_shrHelper_8_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shrHelper<8, 1>;
void (*phkSimdInt128Impl_shrHelper_4_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shrHelper<4, 1>;
void (*phkSimdInt128Impl_shrHelper_2_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shrHelper<2, 1>;
void (*phkSimdInt128Impl_shrHelper_1_0)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shrHelper<1, 0>;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
__int64 (*phkMath_abs___int64)(__int64) = &hkMath::abs<__int64>;
int (*phkMath_max2_int_hkcdPlanarGeometryPlanesCollection_Bounds)(int, hkcdPlanarGeometryPlanesCollection::Bounds) = &hkMath::max2<int, hkcdPlanarGeometryPlanesCollection::Bounds>;
template void hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator>::append<hkcdPlanarGeometryPrimitives::Plane>(hkArrayBase<hkcdPlanarGeometryPrimitives::Plane> const &);
template void hkArrayUtil::constructWithArray<hkcdPlanarGeometryPrimitives::Plane>(hkcdPlanarGeometryPrimitives::Plane *, int, hkcdPlanarGeometryPrimitives::Plane const *, hkTrait::TraitBool<0>);
template struct Emit<void (hkInt64Vector4::*)(hkIntVector &) const, &hkInt64Vector4::countLeadingZeros<1>>;
template void hkInt64Vector4::countLeadingZeros<2>(hkIntVector &) const;
template void hkInt64Vector4::countLeadingZeros<3>(hkIntVector &) const;
template struct Emit<int (*)(unsigned __int64), &hkMath::countTrailingZeros<unsigned __int64>>;
template void hkArrayUtil::destruct<hkcdPlanarGeometryPrimitives::Plane>(hkcdPlanarGeometryPrimitives::Plane *, int, hkTrait::TraitBool<0>);
template struct Emit<__int64 (hkInt64Vector4::*)() const, &hkInt64Vector4::getComponent<3>>;
template struct Emit<const hkVector4dComparison (hkInt64Vector4::*)() const, &hkInt64Vector4::lessZero<class hkVector4dComparison>>;
template void hkIntVector::setComponent<1>(int);
template struct Emit<void (hkInt64Vector4::*)(__int64), &hkInt64Vector4::setComponent<3>>;
template void hkIntVector::setComponent<0>(int);
template struct Emit<void (hkIntVector::*)(const hkIntVector &), &hkIntVector::setHorizontalMaxS32<3>>;
template void hkIntVector::setPermutation<(hkVectorPermutation::Permutation)17>(hkIntVector const &);
template void hkIntVector::setPermutation<(hkVectorPermutation::Permutation)8755>(hkIntVector const &);
template struct Emit<void (hkInt64Vector4::*)(const hkInt64Vector4 &), &hkInt64Vector4::setPermutation<13107>>;
template void hkInt64Vector4::setShiftLeft<4>(hkInt64Vector4 const &);
template void hkInt64Vector4::setShiftRight<1>(hkInt64Vector4 const &, int);
template void hkInt64Vector4::setShiftRight<0>(hkInt64Vector4 const &);
template void hkSimdInt<128>::setShiftRight<25, 1>(hkSimdInt<128> const &);
template void hkSimdInt<128>::setShiftRight<25>(hkSimdInt<128> const &);
template hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkcdPlanarGeometryPrimitives::Plane>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkcdPlanarGeometryPrimitives::Plane>::hkArrayBase();
template hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkcdPlanarGeometryPrimitives::Plane>::~hkArrayBase();
template void hkcdPlanarGeometryPredicates::OrientationCacheBase<12>::operator delete(void *, unsigned __int64);
template hkcdPlanarGeometryPrimitives::Plane & hkArrayBase<hkcdPlanarGeometryPrimitives::Plane>::operator[](int);
template void hkArrayBase<hkcdPlanarGeometryPrimitives::Plane>::_append(hkMemoryAllocator &, hkcdPlanarGeometryPrimitives::Plane const *, int);
template void hkArrayBase<hkcdPlanarGeometryPrimitives::Plane>::_clearAndDeallocate(hkMemoryAllocator &);
template int * hkArrayBase<int>::_expandAt(hkMemoryAllocator &, int, int);
template void hkArrayBase<hkcdPlanarGeometryPrimitives::Plane>::_optimizeCapacity(hkMemoryAllocator &, int, unsigned int);
template hkResult hkArrayBase<hkcdPlanarGeometryPrimitives::Plane>::_reserve(hkMemoryAllocator &, int);
template void hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator>::append(hkcdPlanarGeometryPrimitives::Plane const *, int);
template hkcdPlanarGeometryPrimitives::Plane const * hkArrayBase<hkcdPlanarGeometryPrimitives::Plane>::begin() const;
template void hkArrayBase<hkcdPlanarGeometryPrimitives::Plane>::clear();
template void hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator>::clearAndDeallocate();
template struct Emit<int (hkSimdInt<128>::*)() const, &hkSimdInt<128>::countTrailingZeros>;
template int * hkArray<int, hkContainerHeapAllocator>::expandAt(int, int);
template void hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator>::optimizeCapacity(int, unsigned int);
template hkResult hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator>::reserve(int);
template struct Emit<void (*)(const hkInt64Vector4 &, hkInt64Vector4 &, int), &hkInt64Vector4Impl::Shr<1>::shr>;
template void hkSimdInt128Impl::Shr<25, 1>::shr(hkSimdInt<128> const &, hkSimdInt<128> &);
template void hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator>::swap(hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator> &);
