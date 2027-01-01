#pragma once
#include <emmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"

__forceinline const hkSimdDouble64 hkSimdDouble64::convert(const __m128d &x) {
    hkSimdDouble64 r;
    r.m_real = x;
    return r;
}

template <int vectorConstant>
__forceinline const hkSimdDouble64 hkSimdDouble64::getConstant() {
    return hkSimdDouble64::convert(g_vectordConstants[vectorConstant].xy);
}

__forceinline const hkSimdDouble64 hkSimdDouble64::getConstant(hkVectorConstant vectorConstant) {
    return hkSimdDouble64::convert(g_vectordConstants[vectorConstant].xy);
}

__forceinline double hkSimdDouble64::getReal() const {
    return _mm_cvtsd_f64(m_real);
}

__forceinline void hkSimdDouble64::setFromFloat(const float &x) {
    const __m128d fx = _mm_cvtps_pd(_mm_load_ss(&x));
    m_real = _mm_shuffle_pd(fx, fx, 0);
}

__forceinline void hkSimdDouble64::setFromFloat(const double &x) {
    m_real = _mm_load1_pd(&x);
}

__forceinline void hkSimdDouble64::setFromHalf(const hkHalf &x) {
    const float f = x;
    setFromFloat(f);
}

__forceinline void hkSimdDouble64::setFromInt32(const int &x) {
    const __m128d s = _mm_cvtsi32_sd(_mm_setzero_pd(), x);
    m_real = _mm_shuffle_pd(s, s, 0);
}

__forceinline void hkSimdDouble64::setFromUint16(const unsigned short &x) {
    const __m128d s = _mm_cvtsi32_sd(_mm_setzero_pd(), x);
    m_real = _mm_shuffle_pd(s, s, 0);
}

__forceinline void hkSimdDouble64::setFromUint8(const unsigned char &x) {
    const __m128d s = _mm_cvtsi32_sd(_mm_setzero_pd(), x);
    m_real = _mm_shuffle_pd(s, s, 0);
}

__forceinline void hkSimdDouble64::setZero() {
    m_real = _mm_setzero_pd();
}

__forceinline void hkSimdDouble64::storeSaturateInt32(int *result) const {
    *result = _mm_cvtsi128_si32(_mm_cvttpd_epi32(m_real));
}

__forceinline void hkSimdDouble64::storeSaturateUint16(unsigned short *result) const {
    const __m128d clamped = _mm_min_pd(_mm_max_pd(m_real, _mm_setzero_pd()), _mm_set1_pd(65535.0));
    *result = static_cast<unsigned short>(_mm_cvtsi128_si32(_mm_cvttpd_epi32(clamped)));
}

__forceinline const hkSimdDouble64 hkSimdDouble64::operator+(const hkSimdDouble64 &a) const {
    return hkSimdDouble64::convert(_mm_add_pd(m_real, a.m_real));
}

__forceinline const hkSimdDouble64 hkSimdDouble64::operator-(const hkSimdDouble64 &a) const {
    return hkSimdDouble64::convert(_mm_sub_pd(m_real, a.m_real));
}

__forceinline const hkSimdDouble64 hkSimdDouble64::operator*(const hkSimdDouble64 &a) const {
    return hkSimdDouble64::convert(_mm_mul_pd(m_real, a.m_real));
}

__forceinline bool hkSimdDouble64::operator<(const hkSimdDouble64 &a) const {
    return _mm_ucomilt_sd(m_real, a.m_real) ? true : false;
}

__forceinline bool hkSimdDouble64::operator<=(const hkSimdDouble64 &a) const {
    return _mm_ucomile_sd(m_real, a.m_real) ? true : false;
}

__forceinline bool hkSimdDouble64::operator>(const hkSimdDouble64 &a) const {
    return _mm_ucomigt_sd(m_real, a.m_real) ? true : false;
}

__forceinline bool hkSimdDouble64::operator>=(const hkSimdDouble64 &a) const {
    return _mm_ucomige_sd(m_real, a.m_real) ? true : false;
}

__forceinline bool hkSimdDouble64::operator==(const hkSimdDouble64 &a) const {
    return _mm_ucomieq_sd(m_real, a.m_real) ? true : false;
}

__forceinline bool hkSimdDouble64::operator!=(const hkSimdDouble64 &a) const {
    return _mm_ucomineq_sd(m_real, a.m_real) ? true : false;
}

__forceinline const hkSimdDouble64 hkSimdDouble64::operator-() const {
    return hkSimdDouble64::convert(_mm_sub_pd(_mm_setzero_pd(), m_real));
}

__forceinline const hkVector4dComparison hkSimdDouble64::less(const hkSimdDouble64 &a) const {
    hkVector4dComparison r;
    r.m_mask.xy = _mm_cmplt_pd(m_real, a.m_real);
    r.m_mask.zw = r.m_mask.xy;
    return r;
}

__forceinline const hkVector4dComparison hkSimdDouble64::lessEqual(const hkSimdDouble64 &a) const {
    hkVector4dComparison r;
    r.m_mask.xy = _mm_cmple_pd(m_real, a.m_real);
    r.m_mask.zw = r.m_mask.xy;
    return r;
}

__forceinline const hkVector4dComparison hkSimdDouble64::greater(const hkSimdDouble64 &a) const {
    hkVector4dComparison r;
    r.m_mask.xy = _mm_cmpgt_pd(m_real, a.m_real);
    r.m_mask.zw = r.m_mask.xy;
    return r;
}

__forceinline const hkVector4dComparison hkSimdDouble64::greaterEqual(const hkSimdDouble64 &a) const {
    hkVector4dComparison r;
    r.m_mask.xy = _mm_cmpge_pd(m_real, a.m_real);
    r.m_mask.zw = r.m_mask.xy;
    return r;
}

__forceinline const hkVector4dComparison hkSimdDouble64::equal(const hkSimdDouble64 &a) const {
    hkVector4dComparison r;
    r.m_mask.xy = _mm_cmpeq_pd(a.m_real, m_real);
    r.m_mask.zw = r.m_mask.xy;
    return r;
}

__forceinline const hkVector4dComparison hkSimdDouble64::notEqual(const hkSimdDouble64 &a) const {
    hkVector4dComparison r;
    r.m_mask.xy = _mm_cmpneq_pd(a.m_real, m_real);
    r.m_mask.zw = r.m_mask.xy;
    return r;
}

__forceinline const hkVector4dComparison hkSimdDouble64::lessZero() const {
    hkVector4dComparison r;
    r.m_mask.xy = _mm_cmplt_pd(m_real, _mm_setzero_pd());
    r.m_mask.zw = r.m_mask.xy;
    return r;
}

__forceinline const hkVector4dComparison hkSimdDouble64::lessEqualZero() const {
    hkVector4dComparison r;
    r.m_mask.xy = _mm_cmple_pd(m_real, _mm_setzero_pd());
    r.m_mask.zw = r.m_mask.xy;
    return r;
}

__forceinline const hkVector4dComparison hkSimdDouble64::greaterZero() const {
    hkVector4dComparison r;
    r.m_mask.xy = _mm_cmpgt_pd(m_real, _mm_setzero_pd());
    r.m_mask.zw = r.m_mask.xy;
    return r;
}

__forceinline const hkVector4dComparison hkSimdDouble64::greaterEqualZero() const {
    hkVector4dComparison r;
    r.m_mask.xy = _mm_cmpge_pd(m_real, _mm_setzero_pd());
    r.m_mask.zw = r.m_mask.xy;
    return r;
}

__forceinline const hkVector4dComparison hkSimdDouble64::equalZero() const {
    hkVector4dComparison r;
    r.m_mask.xy = _mm_cmpeq_pd(m_real, _mm_setzero_pd());
    r.m_mask.zw = r.m_mask.xy;
    return r;
}

__forceinline const hkVector4dComparison hkSimdDouble64::notEqualZero() const {
    hkVector4dComparison r;
    r.m_mask.xy = _mm_cmpneq_pd(m_real, _mm_setzero_pd());
    r.m_mask.zw = r.m_mask.xy;
    return r;
}

__forceinline const hkVector4dComparison hkSimdDouble64::signBitSet() const {
    hkVector4dComparison r;
    r.m_mask.xy = _mm_castsi128_pd(_mm_srai_epi32(_mm_shuffle_epi32(_mm_castpd_si128(m_real), _MM_SHUFFLE(3, 3, 1, 1)), 31));
    r.m_mask.zw = r.m_mask.xy;
    return r;
}

__forceinline const hkVector4dComparison hkSimdDouble64::signBitClear() const {
    hkVector4dComparison r;
    r.m_mask.xy = _mm_castsi128_pd(_mm_cmpeq_epi32(_mm_srai_epi32(_mm_shuffle_epi32(_mm_castpd_si128(m_real), _MM_SHUFFLE(3, 3, 1, 1)), 31), _mm_setzero_si128()));
    r.m_mask.zw = r.m_mask.xy;
    return r;
}

__forceinline unsigned int hkSimdDouble64::isSignBitSet() const {
    return _mm_movemask_pd(m_real);
}

__forceinline unsigned int hkSimdDouble64::isSignBitClear() const {
    return _mm_movemask_pd(m_real) == 0;
}

__forceinline unsigned int hkSimdDouble64::isLess(const hkSimdDouble64 &a) const {
    return _mm_ucomilt_sd(m_real, a.m_real);
}

__forceinline unsigned int hkSimdDouble64::isLessZero() const {
    return _mm_ucomilt_sd(m_real, _mm_setzero_pd());
}

__forceinline unsigned int hkSimdDouble64::isLessEqual(const hkSimdDouble64 &a) const {
    return _mm_ucomile_sd(m_real, a.m_real);
}

__forceinline unsigned int hkSimdDouble64::isLessEqualZero() const {
    return _mm_ucomile_sd(m_real, _mm_setzero_pd());
}

__forceinline unsigned int hkSimdDouble64::isGreater(const hkSimdDouble64 &a) const {
    return _mm_ucomigt_sd(m_real, a.m_real);
}

__forceinline unsigned int hkSimdDouble64::isGreaterZero() const {
    return _mm_ucomigt_sd(m_real, _mm_setzero_pd());
}

__forceinline unsigned int hkSimdDouble64::isGreaterEqual(const hkSimdDouble64 &a) const {
    return _mm_ucomige_sd(m_real, a.m_real);
}

__forceinline unsigned int hkSimdDouble64::isGreaterEqualZero() const {
    return _mm_ucomige_sd(m_real, _mm_setzero_pd());
}

__forceinline unsigned int hkSimdDouble64::isEqual(const hkSimdDouble64 &a) const {
    return _mm_ucomieq_sd(m_real, a.m_real);
}

__forceinline unsigned int hkSimdDouble64::isEqualZero() const {
    return _mm_ucomieq_sd(m_real, _mm_setzero_pd());
}

__forceinline unsigned int hkSimdDouble64::isNotEqual(const hkSimdDouble64 &a) const {
    return _mm_ucomineq_sd(m_real, a.m_real);
}

__forceinline unsigned int hkSimdDouble64::isNotEqualZero() const {
    return _mm_ucomineq_sd(m_real, _mm_setzero_pd());
}

__forceinline unsigned int hkSimdDouble64::isOk() const {
    return _mm_movemask_pd(_mm_cmpord_pd(m_real, m_real));
}

__forceinline void hkSimdDouble64::setSelect(const hkVector4dComparison &comp, const hkSimdDouble64 &trueValue, const hkSimdDouble64 &falseValue) {
    m_real = _mm_or_pd(_mm_and_pd(comp.m_mask.xy, trueValue.m_real), _mm_andnot_pd(comp.m_mask.xy, falseValue.m_real));
}

__forceinline void hkSimdDouble64::zeroIfFalse(const hkVector4dComparison &comp) {
    m_real = _mm_and_pd(comp.m_mask.xy, m_real);
}

__forceinline void hkSimdDouble64::zeroIfTrue(const hkVector4dComparison &comp) {
    m_real = _mm_andnot_pd(comp.m_mask.xy, m_real);
}

__forceinline void hkSimdDouble64::setMin(const hkSimdDouble64 &a, const hkSimdDouble64 &b) {
    m_real = _mm_min_pd(a.m_real, b.m_real);
}

__forceinline void hkSimdDouble64::setMax(const hkSimdDouble64 &a, const hkSimdDouble64 &b) {
    m_real = _mm_max_pd(a.m_real, b.m_real);
}

__forceinline void hkSimdDouble64::setAbs(const hkSimdDouble64 &a) {
    m_real = hkMath::twoFabs(a.m_real);
}

__forceinline void hkSimdDouble64::setFlipSign(const hkSimdDouble64 &a, const hkSimdDouble64 &b) {
    const __m128d sign = _mm_castsi128_pd(_mm_slli_epi64(_mm_srli_epi64(_mm_castpd_si128(b.m_real), 63), 63));
    m_real = _mm_xor_pd(a.m_real, sign);
}

__forceinline void hkSimdDouble64::setFlipSign(const hkSimdDouble64 &a, const hkVector4dComparison &b) {
    const __m128d sign = _mm_castsi128_pd(_mm_slli_epi64(_mm_srli_epi64(_mm_castpd_si128(b.m_mask.xy), 63), 63));
    m_real = _mm_xor_pd(a.m_real, sign);
}

namespace hkSimdReal_AdvancedInterface {

// What is not as accurate as a double is computed with floats.
template <hkMathAccuracyMode A>
__forceinline void avoidDivideByZeroInDebug(const __m128d &isZero, __m128d &v) {
}

template <hkMathAccuracyMode A, hkMathDivByZeroMode D>
struct unrolld_setReciprocal;

template <hkMathAccuracyMode A>
struct unrolld_setReciprocal<A, HK_DIV_IGNORE> {
    static __forceinline void apply(__m128d &self, const hkSimdDouble64 &a) {
        if (A == HK_ACC_FULL) {
            self = _mm_div_pd(g_vectordConstants[HK_QUADREAL_1].xy, a.m_real);
        } else {
            hkSimdFloat32 r;
            r.setReciprocal<A, HK_DIV_IGNORE>(hkSimdFloat32::convert(_mm_cvtpd_ps(a.m_real)));
            self = _mm_cvtps_pd(r.m_real);
        }
    }
};

template <hkMathAccuracyMode A>
struct unrolld_setReciprocal<A, HK_DIV_SET_ZERO> {
    static __forceinline void apply(__m128d &self, const hkSimdDouble64 &a) {
        const __m128d equalsZero = _mm_cmpeq_pd(a.m_real, _mm_setzero_pd());
        hkSimdDouble64 safe = a;
        avoidDivideByZeroInDebug<A>(equalsZero, safe.m_real);
        __m128d e;
        unrolld_setReciprocal<A, HK_DIV_IGNORE>::apply(e, safe);
        self = _mm_andnot_pd(equalsZero, e);
    }
};

template <hkMathAccuracyMode A>
struct unrolld_setReciprocal<A, HK_DIV_SET_HIGH> {
    static __forceinline void apply(__m128d &self, const hkSimdDouble64 &a) {
        const __m128d equalsZero = _mm_cmpeq_pd(a.m_real, _mm_setzero_pd());
        hkSimdDouble64 safe = a;
        avoidDivideByZeroInDebug<A>(equalsZero, safe.m_real);
        __m128d e;
        unrolld_setReciprocal<A, HK_DIV_IGNORE>::apply(e, safe);
        const __m128d sign = _mm_castsi128_pd(_mm_slli_epi64(_mm_srli_epi64(_mm_castpd_si128(a.m_real), 63), 63));
        const __m128d huge = _mm_xor_pd(g_vectordConstants[HK_QUADREAL_HIGH].xy, sign);
        self = _mm_or_pd(_mm_and_pd(huge, equalsZero), _mm_andnot_pd(equalsZero, e));
    }
};

template <hkMathAccuracyMode A>
struct unrolld_setReciprocal<A, HK_DIV_SET_MAX> {
    static __forceinline void apply(__m128d &self, const hkSimdDouble64 &a) {
        const __m128d equalsZero = _mm_cmpeq_pd(a.m_real, _mm_setzero_pd());
        hkSimdDouble64 safe = a;
        avoidDivideByZeroInDebug<A>(equalsZero, safe.m_real);
        __m128d e;
        unrolld_setReciprocal<A, HK_DIV_IGNORE>::apply(e, safe);
        const __m128d sign = _mm_castsi128_pd(_mm_slli_epi64(_mm_srli_epi64(_mm_castpd_si128(a.m_real), 63), 63));
        const __m128d huge = _mm_xor_pd(g_vectordConstants[HK_QUADREAL_MAX].xy, sign);
        self = _mm_or_pd(_mm_and_pd(huge, equalsZero), _mm_andnot_pd(equalsZero, e));
    }
};

template <hkMathAccuracyMode A>
struct unrolld_setReciprocal<A, HK_DIV_SET_ZERO_AND_ONE> {
    static __forceinline void apply(__m128d &self, const hkSimdDouble64 &a) {
        unrolld_setReciprocal<A, HK_DIV_SET_ZERO>::apply(self, a);
        const __m128d one = g_vectordConstants[HK_QUADREAL_1].xy;
        const __m128d isOne = _mm_cmple_pd(hkMath::twoFabs(_mm_sub_pd(self, one)), g_vectordConstants[HK_QUADREAL_EPS].xy);
        self = _mm_or_pd(_mm_andnot_pd(isOne, self), _mm_and_pd(isOne, one));
    }
};

template <hkMathAccuracyMode A, hkMathDivByZeroMode D>
struct unrolld_setDiv;

template <hkMathAccuracyMode A>
struct unrolld_setDiv<A, HK_DIV_IGNORE> {
    static __forceinline void apply(__m128d &self, const hkSimdDouble64 &a, const hkSimdDouble64 &b) {
        if (A == HK_ACC_FULL) {
            self = _mm_div_pd(a.m_real, b.m_real);
        } else {
            hkSimdFloat32 r;
            r.setReciprocal<A, HK_DIV_IGNORE>(hkSimdFloat32::convert(_mm_cvtpd_ps(b.m_real)));
            self = _mm_mul_pd(a.m_real, _mm_cvtps_pd(r.m_real));
        }
    }
};

template <hkMathAccuracyMode A>
struct unrolld_setDiv<A, HK_DIV_SET_ZERO> {
    static __forceinline void apply(__m128d &self, const hkSimdDouble64 &a, const hkSimdDouble64 &b) {
        const __m128d equalsZero = _mm_cmpeq_pd(b.m_real, _mm_setzero_pd());
        hkSimdDouble64 safe = b;
        avoidDivideByZeroInDebug<A>(equalsZero, safe.m_real);
        __m128d e;
        unrolld_setDiv<A, HK_DIV_IGNORE>::apply(e, a, safe);
        self = _mm_andnot_pd(equalsZero, e);
    }
};

template <hkMathAccuracyMode A>
struct unrolld_setDiv<A, HK_DIV_SET_HIGH> {
    static __forceinline void apply(__m128d &self, const hkSimdDouble64 &a, const hkSimdDouble64 &b) {
        const __m128d equalsZero = _mm_cmpeq_pd(b.m_real, _mm_setzero_pd());
        hkSimdDouble64 safe = b;
        avoidDivideByZeroInDebug<A>(equalsZero, safe.m_real);
        __m128d e;
        unrolld_setDiv<A, HK_DIV_IGNORE>::apply(e, a, safe);
        const __m128d sign = _mm_castsi128_pd(_mm_slli_epi64(_mm_srli_epi64(_mm_castpd_si128(a.m_real), 63), 63));
        const __m128d huge = _mm_xor_pd(g_vectordConstants[HK_QUADREAL_HIGH].xy, sign);
        self = _mm_or_pd(_mm_and_pd(huge, equalsZero), _mm_andnot_pd(equalsZero, e));
    }
};

template <hkMathAccuracyMode A>
struct unrolld_setDiv<A, HK_DIV_SET_MAX> {
    static __forceinline void apply(__m128d &self, const hkSimdDouble64 &a, const hkSimdDouble64 &b) {
        const __m128d equalsZero = _mm_cmpeq_pd(b.m_real, _mm_setzero_pd());
        hkSimdDouble64 safe = b;
        avoidDivideByZeroInDebug<A>(equalsZero, safe.m_real);
        __m128d e;
        unrolld_setDiv<A, HK_DIV_IGNORE>::apply(e, a, safe);
        const __m128d sign = _mm_castsi128_pd(_mm_slli_epi64(_mm_srli_epi64(_mm_castpd_si128(a.m_real), 63), 63));
        const __m128d huge = _mm_xor_pd(g_vectordConstants[HK_QUADREAL_MAX].xy, sign);
        self = _mm_or_pd(_mm_and_pd(huge, equalsZero), _mm_andnot_pd(equalsZero, e));
    }
};

template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
struct unrolld_sqrt {
    static __forceinline __m128d apply(const hkSimdDouble64 &self) {
        if (A == HK_ACC_FULL) {
            const __m128d e = _mm_sqrt_pd(self.m_real);
            return S == HK_SQRT_IGNORE ? e : _mm_andnot_pd(_mm_cmple_pd(self.m_real, _mm_setzero_pd()), e);
        }
        const hkSimdFloat32 f = hkSimdFloat32::convert(_mm_cvtpd_ps(self.m_real));
        return _mm_cvtps_pd(f.sqrt<A, S>().m_real);
    }
};

template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
struct unrolld_sqrtInverse {
    static __forceinline __m128d apply(const hkSimdDouble64 &self) {
        if (A == HK_ACC_FULL) {
            const __m128d e = _mm_div_pd(g_vectordConstants[HK_QUADREAL_1].xy, _mm_sqrt_pd(self.m_real));
            return S == HK_SQRT_IGNORE ? e : _mm_andnot_pd(_mm_cmple_pd(self.m_real, _mm_setzero_pd()), e);
        }
        const hkSimdFloat32 f = hkSimdFloat32::convert(_mm_cvtpd_ps(self.m_real));
        return _mm_cvtps_pd(f.sqrtInverse<A, S>().m_real);
    }
};

template <hkMathIoMode A>
struct unrolld_load {
    static __forceinline void apply(__m128d &self, const double *__restrict p) { self = _mm_load1_pd(p); }
};

template <hkMathIoMode A>
struct unrolld_store {
    static __forceinline void apply(const __m128d &self, double *__restrict p) { _mm_store_sd(p, self); }
};

}  // namespace hkSimdReal_AdvancedInterface

template <hkMathAccuracyMode A, hkMathDivByZeroMode D>
__forceinline void hkSimdDouble64::setReciprocal(const hkSimdDouble64 &a) {
    hkSimdReal_AdvancedInterface::unrolld_setReciprocal<A, D>::apply(m_real, a);
}

__forceinline void hkSimdDouble64::setReciprocal(const hkSimdDouble64 &a) {
    hkSimdReal_AdvancedInterface::unrolld_setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>::apply(m_real, a);
}

template <hkMathAccuracyMode A, hkMathDivByZeroMode D>
__forceinline void hkSimdDouble64::setDiv(const hkSimdDouble64 &a, const hkSimdDouble64 &b) {
    hkSimdReal_AdvancedInterface::unrolld_setDiv<A, D>::apply(m_real, a, b);
}

__forceinline void hkSimdDouble64::setDiv(const hkSimdDouble64 &a, const hkSimdDouble64 &b) {
    hkSimdReal_AdvancedInterface::unrolld_setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>::apply(m_real, a, b);
}

template <hkMathAccuracyMode A, hkMathDivByZeroMode D>
__forceinline void hkSimdDouble64::div(const hkSimdDouble64 &a) {
    setDiv<A, D>(*this, a);
}

__forceinline void hkSimdDouble64::div(const hkSimdDouble64 &a) {
    setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(*this, a);
}

__forceinline const hkSimdDouble64 hkSimdDouble64::operator/(const hkSimdDouble64 &a) const {
    hkSimdDouble64 d;
    d.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(*this, a);
    return d;
}

template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
__forceinline const hkSimdDouble64 hkSimdDouble64::sqrt() const {
    return hkSimdDouble64::convert((hkSimdReal_AdvancedInterface::unrolld_sqrt<A, S>::apply(*this)));
}

__forceinline const hkSimdDouble64 hkSimdDouble64::sqrt() const {
    return hkSimdDouble64::convert((hkSimdReal_AdvancedInterface::unrolld_sqrt<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>::apply(*this)));
}

template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
__forceinline const hkSimdDouble64 hkSimdDouble64::sqrtInverse() const {
    return hkSimdDouble64::convert((hkSimdReal_AdvancedInterface::unrolld_sqrtInverse<A, S>::apply(*this)));
}

__forceinline const hkSimdDouble64 hkSimdDouble64::sqrtInverse() const {
    return hkSimdDouble64::convert((hkSimdReal_AdvancedInterface::unrolld_sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>::apply(*this)));
}

template <int N, hkMathIoMode A>
__forceinline void hkSimdDouble64::load(const double *p) {
    hkSimdReal_AdvancedInterface::unrolld_load<A>::apply(m_real, p);
}

template <int N>
__forceinline void hkSimdDouble64::load(const double *p) {
    hkSimdReal_AdvancedInterface::unrolld_load<HK_IO_SIMD_ALIGNED>::apply(m_real, p);
}

template <int N, hkMathIoMode A, hkMathRoundingMode R>
__forceinline void hkSimdDouble64::store(double *p) const {
    hkSimdReal_AdvancedInterface::unrolld_store<A>::apply(m_real, p);
}

template <int N, hkMathIoMode A>
__forceinline void hkSimdDouble64::store(double *p) const {
    hkSimdReal_AdvancedInterface::unrolld_store<A>::apply(m_real, p);
}

template <int N>
__forceinline void hkSimdDouble64::store(double *p) const {
    hkSimdReal_AdvancedInterface::unrolld_store<HK_IO_SIMD_ALIGNED>::apply(m_real, p);
}
