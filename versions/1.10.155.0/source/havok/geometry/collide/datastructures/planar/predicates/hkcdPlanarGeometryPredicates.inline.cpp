// The inline functions and templates of headers that the original's compiler wrote out for hkcdPlanarGeometryPredicates.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkSimdDouble64;
class __declspec(dllexport) hkInt64Vector4;
class __declspec(dllexport) hkInt128Vector4;
class __declspec(dllexport) hkIntVector;

#include <emmintrin.h>
#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/largeint/hkint128vector4.h"
#include "havok/common/base/math/largeint/hkint64vector4.h"
#include "havok/common/base/math/largeint/hksimdint.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hksimddouble64.h"
#include "havok/common/base/math/vector/hkvector4d.h"
#include "havok/common/base/math/vector/hkvector4dcomparison.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128d (*phkMath_twoFabs)(const __m128d &) = &hkMath::twoFabs;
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
template hkVector4d const & hkVector4d::getConstant<33>();
template struct Emit<const hkSimdDouble64 (hkVector4d::*)() const, &hkVector4d::horizontalMax<4>>;
template struct Emit<const hkSimdDouble64 (hkVector4d::*)() const, &hkVector4d::horizontalMin<4>>;
template struct Emit<const hkVector4dComparison (hkVector4dComparison::*)() const, &hkVector4dComparison::horizontalOr<3>>;
template struct Emit<const hkVector4fComparison (hkInt128Vector4::*)(const hkInt128Vector4 &) const, &hkInt128Vector4::less<3>>;
template void hkVector4dComparison::set<6>();
template void hkVector4dComparison::set<9>();
template struct Emit<void (hkVector4fComparison::*)(const hkVector4fComparison &, const hkVector4fComparison &), &hkVector4fComparison::setSelect<1>>;
template struct Emit<void (hkVector4fComparison::*)(const hkVector4fComparison &, const hkVector4fComparison &), &hkVector4fComparison::setSelect<3>>;
template void hkVector4fComparison::setSelect<4>(hkVector4fComparison const &, hkVector4fComparison const &);
template void hkSimdInt<256>::setShiftLeft<256>(hkSimdInt<256> const &);
template void hkSimdInt<128>::setShiftLeft<28>(hkSimdInt<128> const &);
template void hkSimdInt<256>::setShiftLeft<128>(hkSimdInt<256> const &);
template struct Emit<void (hkSimdInt<128>::*)(const hkSimdInt<128> &), &hkSimdInt<128>::setShiftLeft<128>>;
template void hkIntVector::setShiftRight32<2>(hkIntVector const &);
template struct Emit<void (hkSimdInt<128>::*)(const hkSimdInt<128> &), &hkSimdInt<128>::setShiftRight<0, 1>>;
template void hkSimdInt<128>::setShiftRight<0>(hkSimdInt<128> const &);
template struct Emit<void (hkInt128Vector4::*)(const hkInt128Vector4 &, const hkInt128Vector4 &), &hkInt128Vector4::setUnsignedDiv<3>>;
template int hkSimdInt<512>::countLeadingZeros() const;
template hkVector4fComparison const hkSimdInt<256>::equal(hkSimdInt<256> const &);
template hkVector4fComparison const hkSimdInt<512>::equalZero() const;
template struct Emit<const hkSimdInt<128> (hkInt128Vector4::*)(int) const, &hkInt128Vector4::getComponent>;
template void hkSimdInt<512>::increment();
template hkVector4fComparison const hkSimdInt<512>::lessZero() const;
template void hkSimdInt<512>::setAnd(hkSimdInt<512> const &, hkSimdInt<512> const &);
template void hkSimdInt<512>::setFlipSign(hkSimdInt<512> const &, hkVector4fComparison const &);
template void hkSimdInt<512>::setNeg(hkSimdInt<512> const &);
template void hkSimdInt<512>::setNot(hkSimdInt<512> const &);
template void hkSimdInt<256>::setOr(hkSimdInt<256> const &, hkSimdInt<256> const &);
template void hkSimdInt<512>::setOr(hkSimdInt<512> const &, hkSimdInt<512> const &);
template void hkSimdInt<512>::setSelect(hkVector4fComparison const &, hkSimdInt<512> const &, hkSimdInt<512> const &);
template void hkSimdInt<512>::setSub(hkSimdInt<512> const &, hkSimdInt<512> const &);
template void hkSimdInt<256>::setZero();
template void hkSimdInt<512>::setZero();
template void hkSimdInt<512>::subMul(hkSimdInt<256> const &, hkSimdInt<256> const &);
