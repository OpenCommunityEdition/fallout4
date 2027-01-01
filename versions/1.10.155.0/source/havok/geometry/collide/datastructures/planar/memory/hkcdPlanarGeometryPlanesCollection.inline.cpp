// The inline functions and templates of headers that the original's compiler wrote out for hkcdPlanarGeometryPlanesCollection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/largeint/hkint64vector4.h"
#include "havok/common/base/math/largeint/hksimdint.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hkvector4dcomparison.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryplanescollection.h"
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
