// The inline functions and templates of headers that the original's compiler wrote out for hkcdPlanarGeometryPrimitives.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/largeint/hksimdint.h"
#include "havok/common/base/math/vector/hkintvector.h"

int (*phkMath_countBitsSet)(unsigned int) = &hkMath::countBitsSet;
void (*phkSimdInt128Impl_shlHelper_64_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shlHelper<64, 1>;
void (*phkSimdInt128Impl_shlHelper_32_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shlHelper<32, 1>;
void (*phkSimdInt128Impl_shlHelper_16_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shlHelper<16, 1>;
void (*phkSimdInt128Impl_shlHelper_8_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shlHelper<8, 1>;
void (*phkSimdInt128Impl_shlHelper_4_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shlHelper<4, 1>;
void (*phkSimdInt128Impl_shlHelper_2_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shlHelper<2, 1>;
void (*phkSimdInt128Impl_shlHelper_1_0)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shlHelper<1, 0>;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
