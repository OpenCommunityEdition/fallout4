#pragma once
#include <emmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"

inline const hkSimdFloat32 hkSimdFloat32::convert(const __m128 &x) {
    hkSimdFloat32 r;
    r.m_real = x;
    return r;
}

inline const hkSimdFloat32 hkSimdFloat32::getConstant(hkVectorConstant vectorConstant) {
    return hkSimdFloat32::convert(g_vectorfConstants[vectorConstant]);
}

template <int vectorConstant>
inline const hkSimdFloat32 hkSimdFloat32::getConstant() {
    return hkSimdFloat32::convert(g_vectorfConstants[vectorConstant]);
}

inline hkSimdFloat32::hkSimdFloat32(const float &x) {
    m_real = _mm_load_ps1(&x);
}

inline hkSimdFloat32::operator float() const {
    return _mm_cvtss_f32(m_real);
}

inline float hkSimdFloat32::getReal() const {
    return _mm_cvtss_f32(m_real);
}

inline void hkSimdFloat32::setFromFloat(const float &x) {
    m_real = _mm_load_ps1(&x);
}

inline void hkSimdFloat32::setFromFloat(const double &x) {
    const __m128 s = _mm_cvtpd_ps(_mm_load_sd(&x));
    m_real = _mm_shuffle_ps(s, s, 0);
}

inline void hkSimdFloat32::setFromHalf(const hkHalf &x) {
    const float f = x;
    setFromFloat(f);
}

inline void hkSimdFloat32::setFromInt32(const int &x) {
    const __m128 s = _mm_cvtsi32_ss(_mm_setzero_ps(), x);
    m_real = _mm_shuffle_ps(s, s, 0);
}

inline void hkSimdFloat32::setFromUint16(const unsigned short &x) {
    const __m128 s = _mm_cvtsi32_ss(_mm_setzero_ps(), x);
    m_real = _mm_shuffle_ps(s, s, 0);
}

inline void hkSimdFloat32::setFromUint8(const unsigned char &x) {
    const __m128 s = _mm_cvtsi32_ss(_mm_setzero_ps(), x);
    m_real = _mm_shuffle_ps(s, s, 0);
}

inline void hkSimdFloat32::setZero() {
    m_real = _mm_setzero_ps();
}

inline void hkSimdFloat32::storeSaturateInt32(int *result) const {
    *result = _mm_cvtsi128_si32(_mm_cvttps_epi32(m_real));
}

inline void hkSimdFloat32::storeSaturateUint16(unsigned short *result) const {
    const __m128 clamped = _mm_min_ps(_mm_max_ps(m_real, _mm_setzero_ps()), _mm_set_ps1(65535.0f));
    *result = static_cast<unsigned short>(_mm_cvtsi128_si32(_mm_cvttps_epi32(clamped)));
}

inline const hkSimdFloat32 hkSimdFloat32::operator+(const hkSimdFloat32 &a) const {
    return hkSimdFloat32::convert(_mm_add_ps(m_real, a.m_real));
}

inline const hkSimdFloat32 hkSimdFloat32::operator-(const hkSimdFloat32 &a) const {
    return hkSimdFloat32::convert(_mm_sub_ps(m_real, a.m_real));
}

inline const hkSimdFloat32 hkSimdFloat32::operator*(const hkSimdFloat32 &a) const {
    return hkSimdFloat32::convert(_mm_mul_ps(m_real, a.m_real));
}

inline bool hkSimdFloat32::operator<(const hkSimdFloat32 &a) const {
    return _mm_ucomilt_ss(m_real, a.m_real) != 0;
}

inline bool hkSimdFloat32::operator<=(const hkSimdFloat32 &a) const {
    return _mm_ucomile_ss(m_real, a.m_real) != 0;
}

inline bool hkSimdFloat32::operator>(const hkSimdFloat32 &a) const {
    return _mm_ucomigt_ss(m_real, a.m_real) != 0;
}

inline bool hkSimdFloat32::operator>=(const hkSimdFloat32 &a) const {
    return _mm_ucomige_ss(m_real, a.m_real) != 0;
}

inline bool hkSimdFloat32::operator==(const hkSimdFloat32 &a) const {
    return _mm_ucomieq_ss(m_real, a.m_real) != 0;
}

inline bool hkSimdFloat32::operator!=(const hkSimdFloat32 &a) const {
    return _mm_ucomineq_ss(m_real, a.m_real) != 0;
}

inline const hkSimdFloat32 hkSimdFloat32::operator-() const {
    return hkSimdFloat32::convert(_mm_sub_ps(_mm_setzero_ps(), m_real));
}

inline const hkVector4fComparison hkSimdFloat32::less(const hkSimdFloat32 &a) const {
    return hkVector4fComparison::convert(_mm_cmplt_ps(m_real, a.m_real));
}

inline const hkVector4fComparison hkSimdFloat32::lessEqual(const hkSimdFloat32 &a) const {
    return hkVector4fComparison::convert(_mm_cmple_ps(m_real, a.m_real));
}

inline const hkVector4fComparison hkSimdFloat32::greater(const hkSimdFloat32 &a) const {
    return hkVector4fComparison::convert(_mm_cmpgt_ps(m_real, a.m_real));
}

inline const hkVector4fComparison hkSimdFloat32::greaterEqual(const hkSimdFloat32 &a) const {
    return hkVector4fComparison::convert(_mm_cmpge_ps(m_real, a.m_real));
}

inline const hkVector4fComparison hkSimdFloat32::equal(const hkSimdFloat32 &a) const {
    return hkVector4fComparison::convert(_mm_cmpeq_ps(a.m_real, m_real));
}

inline const hkVector4fComparison hkSimdFloat32::notEqual(const hkSimdFloat32 &a) const {
    return hkVector4fComparison::convert(_mm_cmpneq_ps(a.m_real, m_real));
}

inline const hkVector4fComparison hkSimdFloat32::lessZero() const {
    return hkVector4fComparison::convert(_mm_cmplt_ps(m_real, _mm_setzero_ps()));
}

inline const hkVector4fComparison hkSimdFloat32::lessEqualZero() const {
    return hkVector4fComparison::convert(_mm_cmple_ps(m_real, _mm_setzero_ps()));
}

inline const hkVector4fComparison hkSimdFloat32::greaterZero() const {
    return hkVector4fComparison::convert(_mm_cmpgt_ps(m_real, _mm_setzero_ps()));
}

inline const hkVector4fComparison hkSimdFloat32::greaterEqualZero() const {
    return hkVector4fComparison::convert(_mm_cmpge_ps(m_real, _mm_setzero_ps()));
}

inline const hkVector4fComparison hkSimdFloat32::equalZero() const {
    return hkVector4fComparison::convert(_mm_cmpeq_ps(m_real, _mm_setzero_ps()));
}

inline const hkVector4fComparison hkSimdFloat32::notEqualZero() const {
    return hkVector4fComparison::convert(_mm_cmpneq_ps(m_real, _mm_setzero_ps()));
}

inline unsigned int hkSimdFloat32::isSignBitSet() const {
    return _mm_movemask_ps(m_real);
}

inline unsigned int hkSimdFloat32::isSignBitClear() const {
    return _mm_movemask_ps(m_real) == 0;
}

inline const hkVector4fComparison hkSimdFloat32::signBitSet() const {
    return hkVector4fComparison::convert(_mm_castsi128_ps(_mm_srai_epi32(_mm_castps_si128(m_real), 31)));
}

inline const hkVector4fComparison hkSimdFloat32::signBitClear() const {
    return hkVector4fComparison::convert(_mm_castsi128_ps(_mm_cmpeq_epi32(_mm_srai_epi32(_mm_castps_si128(m_real), 31), _mm_setzero_si128())));
}

inline unsigned int hkSimdFloat32::isLess(const hkSimdFloat32 &a) const {
    return _mm_ucomilt_ss(m_real, a.m_real);
}

inline unsigned int hkSimdFloat32::isLessEqual(const hkSimdFloat32 &a) const {
    return _mm_ucomile_ss(m_real, a.m_real);
}

inline unsigned int hkSimdFloat32::isGreater(const hkSimdFloat32 &a) const {
    return _mm_ucomigt_ss(m_real, a.m_real);
}

inline unsigned int hkSimdFloat32::isGreaterEqual(const hkSimdFloat32 &a) const {
    return _mm_ucomige_ss(m_real, a.m_real);
}

inline unsigned int hkSimdFloat32::isEqual(const hkSimdFloat32 &a) const {
    return _mm_ucomieq_ss(m_real, a.m_real);
}

inline unsigned int hkSimdFloat32::isNotEqual(const hkSimdFloat32 &a) const {
    return _mm_ucomineq_ss(m_real, a.m_real);
}

inline unsigned int hkSimdFloat32::isLessZero() const {
    return _mm_ucomilt_ss(m_real, _mm_setzero_ps());
}

inline unsigned int hkSimdFloat32::isLessEqualZero() const {
    return _mm_ucomile_ss(m_real, _mm_setzero_ps());
}

inline unsigned int hkSimdFloat32::isGreaterZero() const {
    return _mm_ucomigt_ss(m_real, _mm_setzero_ps());
}

inline unsigned int hkSimdFloat32::isGreaterEqualZero() const {
    return _mm_ucomige_ss(m_real, _mm_setzero_ps());
}

inline unsigned int hkSimdFloat32::isEqualZero() const {
    return _mm_ucomieq_ss(m_real, _mm_setzero_ps());
}

inline unsigned int hkSimdFloat32::isNotEqualZero() const {
    return _mm_ucomineq_ss(m_real, _mm_setzero_ps());
}

inline unsigned int hkSimdFloat32::isOk() const {
    return _mm_movemask_ps(_mm_cmpord_ps(m_real, m_real));
}

inline void hkSimdFloat32::setSelect(const hkVector4fComparison &comp, const hkSimdFloat32 &trueValue, const hkSimdFloat32 &falseValue) {
    m_real = _mm_or_ps(_mm_and_ps(comp.m_mask, trueValue.m_real), _mm_andnot_ps(comp.m_mask, falseValue.m_real));
}

inline void hkSimdFloat32::zeroIfFalse(const hkVector4fComparison &comp) {
    m_real = _mm_and_ps(comp.m_mask, m_real);
}

inline void hkSimdFloat32::zeroIfTrue(const hkVector4fComparison &comp) {
    m_real = _mm_andnot_ps(comp.m_mask, m_real);
}

inline void hkSimdFloat32::setMin(const hkSimdFloat32 &a, const hkSimdFloat32 &b) {
    m_real = _mm_min_ps(a.m_real, b.m_real);
}

inline void hkSimdFloat32::setMax(const hkSimdFloat32 &a, const hkSimdFloat32 &b) {
    m_real = _mm_max_ps(a.m_real, b.m_real);
}

inline void hkSimdFloat32::setAbs(const hkSimdFloat32 &a) {
    m_real = hkMath::quadFabs(a.m_real);
}

inline void hkSimdFloat32::setFloor(const hkSimdFloat32 &a) {
    m_real = hkMath::quadFloor(a.m_real);
}

inline void hkSimdFloat32::setFlipSign(const hkSimdFloat32 &a, const hkSimdFloat32 &b) {
    const __m128 sign = _mm_castsi128_ps(_mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(b.m_real), 31), 31));
    m_real = _mm_xor_ps(a.m_real, sign);
}

inline void hkSimdFloat32::setFlipSign(const hkSimdFloat32 &a, const hkVector4fComparison &b) {
    const __m128 sign = _mm_castsi128_ps(_mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(b.m_mask), 31), 31));
    m_real = _mm_xor_ps(a.m_real, sign);
}

namespace hkSimdReal_AdvancedInterface {

// 1 / b with the accuracy that A asks for.
template <hkMathAccuracyMode A>
__forceinline __m128 quadReciprocalAcc(const __m128 &b);

template <>
__forceinline __m128 quadReciprocalAcc<HK_ACC_FULL>(const __m128 &b) {
    return _mm_div_ps(g_vectorfConstants[HK_QUADREAL_1], b);
}

template <>
__forceinline __m128 quadReciprocalAcc<HK_ACC_23_BIT>(const __m128 &b) {
    return hkMath::quadReciprocal(b);
}

template <>
__forceinline __m128 quadReciprocalAcc<HK_ACC_12_BIT>(const __m128 &b) {
    return _mm_rcp_ps(b);
}

template <hkMathAccuracyMode A>
__forceinline __m128 quadSqrtInverseAcc(const __m128 &a);

template <>
__forceinline __m128 quadSqrtInverseAcc<HK_ACC_FULL>(const __m128 &a) {
    return _mm_div_ps(g_vectorfConstants[HK_QUADREAL_1], _mm_sqrt_ps(a));
}

template <>
__forceinline __m128 quadSqrtInverseAcc<HK_ACC_23_BIT>(const __m128 &a) {
    return hkMath::quadReciprocalSquareRoot(a);
}

template <>
__forceinline __m128 quadSqrtInverseAcc<HK_ACC_12_BIT>(const __m128 &a) {
    return _mm_rsqrt_ps(a);
}

template <hkMathAccuracyMode A>
__forceinline __m128 quadSqrtAcc(const __m128 &a) {
    return _mm_mul_ps(a, quadSqrtInverseAcc<A>(a));
}

template <>
__forceinline __m128 quadSqrtAcc<HK_ACC_FULL>(const __m128 &a) {
    return _mm_sqrt_ps(a);
}

template <hkMathAccuracyMode A>
__forceinline __m128 quadDivAcc(const __m128 &a, const __m128 &b) {
    return _mm_mul_ps(a, quadReciprocalAcc<A>(b));
}

template <>
__forceinline __m128 quadDivAcc<HK_ACC_FULL>(const __m128 &a, const __m128 &b) {
    return _mm_div_ps(a, b);
}

// a / b, and what takes the place of a division by 0. The large numbers have the sign of a.
template <hkMathAccuracyMode A, hkMathDivByZeroMode D>
__forceinline __m128 quadDivFixed(const __m128 &a, const __m128 &b) {
    static_assert(D != HK_DIV_SET_ZERO_AND_ONE, "This mode is not written.");
    if (D == HK_DIV_IGNORE) {
        return quadDivAcc<A>(a, b);
    }
    const __m128 isZero = _mm_cmpeq_ps(b, _mm_setzero_ps());
    const __m128 val = quadDivAcc<A>(a, b);
    if (D == HK_DIV_SET_ZERO) {
        return _mm_andnot_ps(isZero, val);
    }
    const __m128 sign = _mm_castsi128_ps(_mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(a), 31), 31));
    const __m128 huge = _mm_xor_ps(_mm_set_ps1(D == HK_DIV_SET_HIGH ? 1.8446725e+19f : 3.40282e+38f), sign);
    return _mm_or_ps(_mm_and_ps(huge, isZero), _mm_andnot_ps(isZero, val));
}

template <hkMathAccuracyMode A, hkMathDivByZeroMode D>
__forceinline __m128 quadReciprocalFixed(const __m128 &b) {
    static_assert(D != HK_DIV_SET_ZERO_AND_ONE, "This mode is not written.");
    if (D == HK_DIV_IGNORE) {
        return quadReciprocalAcc<A>(b);
    }
    const __m128 isZero = _mm_cmpeq_ps(b, _mm_setzero_ps());
    const __m128 val = quadReciprocalAcc<A>(b);
    if (D == HK_DIV_SET_ZERO) {
        return _mm_andnot_ps(isZero, val);
    }
    const __m128 sign = _mm_castsi128_ps(_mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(b), 31), 31));
    const __m128 huge = _mm_xor_ps(_mm_set_ps1(D == HK_DIV_SET_HIGH ? 1.8446725e+19f : 3.40282e+38f), sign);
    return _mm_or_ps(_mm_and_ps(huge, isZero), _mm_andnot_ps(isZero, val));
}

// The root of what is not positive is 0 if it has to be something.
template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
__forceinline __m128 quadSqrtFixed(const __m128 &a) {
    if (S == HK_SQRT_IGNORE) {
        return quadSqrtAcc<A>(a);
    }
    const __m128 val = quadSqrtAcc<A>(a);
    return _mm_andnot_ps(_mm_cmple_ps(a, _mm_setzero_ps()), val);
}

template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
__forceinline __m128 quadSqrtInverseFixed(const __m128 &a) {
    if (S == HK_SQRT_IGNORE) {
        return quadSqrtInverseAcc<A>(a);
    }
    const __m128 val = quadSqrtInverseAcc<A>(a);
    return _mm_andnot_ps(_mm_cmple_ps(a, _mm_setzero_ps()), val);
}

template <hkMathAccuracyMode A, hkMathDivByZeroMode D>
struct unrollf_setReciprocal {
    static __forceinline void apply(__m128 &self, const hkSimdFloat32 &a) {
        self = quadReciprocalFixed<A, D>(a.m_real);
    }
};

template <hkMathAccuracyMode A, hkMathDivByZeroMode D>
struct unrollf_setDiv {
    static __forceinline void apply(__m128 &self, const hkSimdFloat32 &a, const hkSimdFloat32 &b) {
        self = quadDivFixed<A, D>(a.m_real, b.m_real);
    }
};

template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
struct unrollf_sqrt {
    static __forceinline __m128 apply(const hkSimdFloat32 &self) { return quadSqrtFixed<A, S>(self.m_real); }
};

template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
struct unrollf_sqrtInverse {
    static __forceinline __m128 apply(const hkSimdFloat32 &self) { return quadSqrtInverseFixed<A, S>(self.m_real); }
};

// One number is read and written the same way whatever its alignment.
template <hkMathIoMode A>
struct unrollf_load {
    static __forceinline void apply(__m128 &self, const float *__restrict p) { self = _mm_load_ps1(p); }
};

template <hkMathIoMode A>
struct unrollf_loadH {
    static __forceinline void apply(__m128 &self, const hkHalf *__restrict p) {
        const __m128i i = _mm_cvtsi32_si128(p->getStorage() << 16);
        self = _mm_castsi128_ps(_mm_shuffle_epi32(i, 0));
    }
};

template <hkMathIoMode A>
struct unrollf_store {
    static __forceinline void apply(const __m128 &self, float *__restrict p) { _mm_store_ss(p, self); }
};

template <hkMathIoMode A, hkMathRoundingMode R>
struct unrollf_storeH {
    static __forceinline void apply(const __m128 &self, hkHalf *__restrict p) {
        const __m128i s = _mm_srai_epi32(_mm_castps_si128(self), 16);
        union {
            float f;
            short h[2];
        } u;
        _mm_store_ss(&u.f, _mm_castsi128_ps(_mm_packs_epi32(s, s)));
        p->setStorage(u.h[0]);
    }
};

}  // namespace hkSimdReal_AdvancedInterface

template <hkMathAccuracyMode A, hkMathDivByZeroMode D>
inline void hkSimdFloat32::setReciprocal(const hkSimdFloat32 &a) {
    hkSimdReal_AdvancedInterface::unrollf_setReciprocal<A, D>::apply(m_real, a);
}

inline void hkSimdFloat32::setReciprocal(const hkSimdFloat32 &a) {
    hkSimdReal_AdvancedInterface::unrollf_setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>::apply(m_real, a);
}

template <hkMathAccuracyMode A, hkMathDivByZeroMode D>
inline void hkSimdFloat32::setDiv(const hkSimdFloat32 &a, const hkSimdFloat32 &b) {
    hkSimdReal_AdvancedInterface::unrollf_setDiv<A, D>::apply(m_real, a, b);
}

inline void hkSimdFloat32::setDiv(const hkSimdFloat32 &a, const hkSimdFloat32 &b) {
    hkSimdReal_AdvancedInterface::unrollf_setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>::apply(m_real, a, b);
}

template <hkMathAccuracyMode A, hkMathDivByZeroMode D>
inline void hkSimdFloat32::div(const hkSimdFloat32 &a) {
    setDiv<A, D>(*this, a);
}

inline void hkSimdFloat32::div(const hkSimdFloat32 &a) {
    setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(*this, a);
}

inline const hkSimdFloat32 hkSimdFloat32::operator/(const hkSimdFloat32 &a) const {
    hkSimdFloat32 d;
    d.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(*this, a);
    return d;
}

template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
inline const hkSimdFloat32 hkSimdFloat32::sqrt() const {
    return hkSimdFloat32::convert((hkSimdReal_AdvancedInterface::unrollf_sqrt<A, S>::apply(*this)));
}

inline const hkSimdFloat32 hkSimdFloat32::sqrt() const {
    return hkSimdFloat32::convert((hkSimdReal_AdvancedInterface::unrollf_sqrt<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>::apply(*this)));
}

template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
inline const hkSimdFloat32 hkSimdFloat32::sqrtInverse() const {
    return hkSimdFloat32::convert((hkSimdReal_AdvancedInterface::unrollf_sqrtInverse<A, S>::apply(*this)));
}

inline const hkSimdFloat32 hkSimdFloat32::sqrtInverse() const {
    return hkSimdFloat32::convert((hkSimdReal_AdvancedInterface::unrollf_sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>::apply(*this)));
}

template <int N, hkMathIoMode A>
inline void hkSimdFloat32::load(const float *p) {
    hkSimdReal_AdvancedInterface::unrollf_load<A>::apply(m_real, p);
}

template <int N>
inline void hkSimdFloat32::load(const float *p) {
    hkSimdReal_AdvancedInterface::unrollf_load<HK_IO_SIMD_ALIGNED>::apply(m_real, p);
}

template <int N, hkMathIoMode A>
inline void hkSimdFloat32::store(float *p) const {
    hkSimdReal_AdvancedInterface::unrollf_store<A>::apply(m_real, p);
}

template <int N>
inline void hkSimdFloat32::store(float *p) const {
    hkSimdReal_AdvancedInterface::unrollf_store<HK_IO_SIMD_ALIGNED>::apply(m_real, p);
}

template <int N>
inline void hkSimdFloat32::load(const hkHalf *p) {
    hkSimdReal_AdvancedInterface::unrollf_loadH<HK_IO_SIMD_ALIGNED>::apply(m_real, p);
}

template <int N>
inline void hkSimdFloat32::store(hkHalf *p) const {
    hkSimdReal_AdvancedInterface::unrollf_storeH<HK_IO_SIMD_ALIGNED, HK_ROUND_DEFAULT>::apply(m_real, p);
}
