#pragma once
#include <emmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"

__forceinline const hkSimdFloat32 hkSimdFloat32::convert(const __m128 &x) {
    hkSimdFloat32 r;
    r.m_real = x;
    return r;
}

__forceinline const hkSimdFloat32 hkSimdFloat32::getConstant(hkVectorConstant vectorConstant) {
    return hkSimdFloat32::convert(g_vectorfConstants[vectorConstant]);
}

template <int vectorConstant>
__forceinline const hkSimdFloat32 hkSimdFloat32::getConstant() {
    return hkSimdFloat32::convert(g_vectorfConstants[vectorConstant]);
}

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
__forceinline hkSimdFloat32::hkSimdFloat32(const float &x) {
    m_real = _mm_load_ps1(&x);
}
#endif

#ifndef HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
__forceinline hkSimdFloat32::operator float() const {
    return _mm_cvtss_f32(m_real);
}
#endif

__forceinline float hkSimdFloat32::getReal() const {
    return _mm_cvtss_f32(m_real);
}

__forceinline void hkSimdFloat32::setFromFloat(const float &x) {
    const __m128 fx = _mm_load_ss(&x);
    m_real = _mm_shuffle_ps(fx, fx, 0);
}

__forceinline void hkSimdFloat32::setFromFloat(const double &x) {
    const __m128 s = _mm_cvtpd_ps(_mm_load_sd(&x));
    m_real = _mm_shuffle_ps(s, s, 0);
}

__forceinline void hkSimdFloat32::setFromHalf(const hkHalf &x) {
    const float f = x;
    setFromFloat(f);
}

__forceinline void hkSimdFloat32::setFromInt32(const int &x) {
    const __m128 s = _mm_cvtsi32_ss(_mm_setzero_ps(), x);
    m_real = _mm_shuffle_ps(s, s, 0);
}

__forceinline void hkSimdFloat32::setFromUint16(const unsigned short &x) {
    const __m128 s = _mm_cvtsi32_ss(_mm_setzero_ps(), x);
    m_real = _mm_shuffle_ps(s, s, 0);
}

__forceinline void hkSimdFloat32::setFromUint8(const unsigned char &x) {
    const __m128 s = _mm_cvtsi32_ss(_mm_setzero_ps(), x);
    m_real = _mm_shuffle_ps(s, s, 0);
}

__forceinline void hkSimdFloat32::setZero() {
    m_real = _mm_setzero_ps();
}

__forceinline void hkSimdFloat32::storeSaturateInt32(int *result) const {
    *result = _mm_cvtsi128_si32(_mm_cvttps_epi32(m_real));
}

__forceinline void hkSimdFloat32::storeSaturateUint16(unsigned short *result) const {
    const __m128 clamped = _mm_min_ps(_mm_max_ps(m_real, _mm_setzero_ps()), _mm_set_ps1(65535.0f));
    *result = static_cast<unsigned short>(_mm_cvtsi128_si32(_mm_cvttps_epi32(clamped)));
}

__forceinline const hkSimdFloat32 hkSimdFloat32::operator+(const hkSimdFloat32 &a) const {
    return hkSimdFloat32::convert(_mm_add_ps(m_real, a.m_real));
}

__forceinline const hkSimdFloat32 hkSimdFloat32::operator-(const hkSimdFloat32 &a) const {
    return hkSimdFloat32::convert(_mm_sub_ps(m_real, a.m_real));
}

__forceinline const hkSimdFloat32 hkSimdFloat32::operator*(const hkSimdFloat32 &a) const {
    return hkSimdFloat32::convert(_mm_mul_ps(m_real, a.m_real));
}

#ifdef HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
__forceinline bool hkSimdFloat32::operator<(const hkSimdFloat32 &a) const {
    return _mm_ucomilt_ss(m_real, a.m_real) ? true : false;
}

__forceinline bool hkSimdFloat32::operator<=(const hkSimdFloat32 &a) const {
    return _mm_ucomile_ss(m_real, a.m_real) ? true : false;
}

__forceinline bool hkSimdFloat32::operator>(const hkSimdFloat32 &a) const {
    return _mm_ucomigt_ss(m_real, a.m_real) ? true : false;
}

__forceinline bool hkSimdFloat32::operator>=(const hkSimdFloat32 &a) const {
    return _mm_ucomige_ss(m_real, a.m_real) ? true : false;
}

__forceinline bool hkSimdFloat32::operator==(const hkSimdFloat32 &a) const {
    return _mm_ucomieq_ss(m_real, a.m_real) ? true : false;
}

__forceinline bool hkSimdFloat32::operator!=(const hkSimdFloat32 &a) const {
    return _mm_ucomineq_ss(m_real, a.m_real) ? true : false;
}
#endif

__forceinline const hkSimdFloat32 hkSimdFloat32::operator-() const {
    return hkSimdFloat32::convert(_mm_sub_ps(_mm_setzero_ps(), m_real));
}

__forceinline const hkVector4fComparison hkSimdFloat32::less(const hkSimdFloat32 &a) const {
    return hkVector4fComparison::convert(_mm_cmplt_ps(m_real, a.m_real));
}

__forceinline const hkVector4fComparison hkSimdFloat32::lessEqual(const hkSimdFloat32 &a) const {
    return hkVector4fComparison::convert(_mm_cmple_ps(m_real, a.m_real));
}

__forceinline const hkVector4fComparison hkSimdFloat32::greater(const hkSimdFloat32 &a) const {
    return hkVector4fComparison::convert(_mm_cmpgt_ps(m_real, a.m_real));
}

__forceinline const hkVector4fComparison hkSimdFloat32::greaterEqual(const hkSimdFloat32 &a) const {
    return hkVector4fComparison::convert(_mm_cmpge_ps(m_real, a.m_real));
}

__forceinline const hkVector4fComparison hkSimdFloat32::equal(const hkSimdFloat32 &a) const {
    return hkVector4fComparison::convert(_mm_cmpeq_ps(a.m_real, m_real));
}

__forceinline const hkVector4fComparison hkSimdFloat32::notEqual(const hkSimdFloat32 &a) const {
    return hkVector4fComparison::convert(_mm_cmpneq_ps(a.m_real, m_real));
}

__forceinline const hkVector4fComparison hkSimdFloat32::lessZero() const {
    return hkVector4fComparison::convert(_mm_cmplt_ps(m_real, _mm_setzero_ps()));
}

__forceinline const hkVector4fComparison hkSimdFloat32::lessEqualZero() const {
    return hkVector4fComparison::convert(_mm_cmple_ps(m_real, _mm_setzero_ps()));
}

__forceinline const hkVector4fComparison hkSimdFloat32::greaterZero() const {
    return hkVector4fComparison::convert(_mm_cmpgt_ps(m_real, _mm_setzero_ps()));
}

__forceinline const hkVector4fComparison hkSimdFloat32::greaterEqualZero() const {
    return hkVector4fComparison::convert(_mm_cmpge_ps(m_real, _mm_setzero_ps()));
}

__forceinline const hkVector4fComparison hkSimdFloat32::equalZero() const {
    return hkVector4fComparison::convert(_mm_cmpeq_ps(m_real, _mm_setzero_ps()));
}

__forceinline const hkVector4fComparison hkSimdFloat32::notEqualZero() const {
    return hkVector4fComparison::convert(_mm_cmpneq_ps(m_real, _mm_setzero_ps()));
}

__forceinline unsigned int hkSimdFloat32::isSignBitSet() const {
    return _mm_movemask_ps(m_real);
}

__forceinline unsigned int hkSimdFloat32::isSignBitClear() const {
    return _mm_movemask_ps(m_real) == 0;
}

__forceinline const hkVector4fComparison hkSimdFloat32::signBitSet() const {
    return hkVector4fComparison::convert(_mm_castsi128_ps(_mm_srai_epi32(_mm_castps_si128(m_real), 31)));
}

__forceinline const hkVector4fComparison hkSimdFloat32::signBitClear() const {
    return hkVector4fComparison::convert(_mm_castsi128_ps(_mm_cmpeq_epi32(_mm_srai_epi32(_mm_castps_si128(m_real), 31), _mm_setzero_si128())));
}

__forceinline unsigned int hkSimdFloat32::isLess(const hkSimdFloat32 &a) const {
    return _mm_ucomilt_ss(m_real, a.m_real);
}

__forceinline unsigned int hkSimdFloat32::isLessEqual(const hkSimdFloat32 &a) const {
    return _mm_ucomile_ss(m_real, a.m_real);
}

__forceinline unsigned int hkSimdFloat32::isGreater(const hkSimdFloat32 &a) const {
    return _mm_ucomigt_ss(m_real, a.m_real);
}

__forceinline unsigned int hkSimdFloat32::isGreaterEqual(const hkSimdFloat32 &a) const {
    return _mm_ucomige_ss(m_real, a.m_real);
}

__forceinline unsigned int hkSimdFloat32::isEqual(const hkSimdFloat32 &a) const {
    return _mm_ucomieq_ss(m_real, a.m_real);
}

__forceinline unsigned int hkSimdFloat32::isNotEqual(const hkSimdFloat32 &a) const {
    return _mm_ucomineq_ss(m_real, a.m_real);
}

__forceinline unsigned int hkSimdFloat32::isLessZero() const {
    return _mm_ucomilt_ss(m_real, _mm_setzero_ps());
}

__forceinline unsigned int hkSimdFloat32::isLessEqualZero() const {
    return _mm_ucomile_ss(m_real, _mm_setzero_ps());
}

__forceinline unsigned int hkSimdFloat32::isGreaterZero() const {
    return _mm_ucomigt_ss(m_real, _mm_setzero_ps());
}

__forceinline unsigned int hkSimdFloat32::isGreaterEqualZero() const {
    return _mm_ucomige_ss(m_real, _mm_setzero_ps());
}

__forceinline unsigned int hkSimdFloat32::isEqualZero() const {
    return _mm_ucomieq_ss(m_real, _mm_setzero_ps());
}

__forceinline unsigned int hkSimdFloat32::isNotEqualZero() const {
    return _mm_ucomineq_ss(m_real, _mm_setzero_ps());
}

__forceinline unsigned int hkSimdFloat32::isOk() const {
    return _mm_movemask_ps(_mm_cmpord_ps(m_real, m_real));
}

__forceinline void hkSimdFloat32::setSelect(const hkVector4fComparison &comp, const hkSimdFloat32 &trueValue, const hkSimdFloat32 &falseValue) {
    m_real = _mm_or_ps(_mm_and_ps(comp.m_mask, trueValue.m_real), _mm_andnot_ps(comp.m_mask, falseValue.m_real));
}

__forceinline void hkSimdFloat32::zeroIfFalse(const hkVector4fComparison &comp) {
    m_real = _mm_and_ps(comp.m_mask, m_real);
}

__forceinline void hkSimdFloat32::zeroIfTrue(const hkVector4fComparison &comp) {
    m_real = _mm_andnot_ps(comp.m_mask, m_real);
}

__forceinline void hkSimdFloat32::setMin(const hkSimdFloat32 &a, const hkSimdFloat32 &b) {
    m_real = _mm_min_ps(a.m_real, b.m_real);
}

__forceinline void hkSimdFloat32::setMax(const hkSimdFloat32 &a, const hkSimdFloat32 &b) {
    m_real = _mm_max_ps(a.m_real, b.m_real);
}

__forceinline void hkSimdFloat32::setAbs(const hkSimdFloat32 &a) {
    m_real = hkMath::quadFabs(a.m_real);
}

__forceinline void hkSimdFloat32::setFloor(const hkSimdFloat32 &a) {
    m_real = hkMath::quadFloor(a.m_real);
}

__forceinline void hkSimdFloat32::setFlipSign(const hkSimdFloat32 &a, const hkSimdFloat32 &b) {
    const __m128 sign = _mm_castsi128_ps(_mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(b.m_real), 31), 31));
    m_real = _mm_xor_ps(a.m_real, sign);
}

__forceinline void hkSimdFloat32::setFlipSign(const hkSimdFloat32 &a, const hkVector4fComparison &b) {
    const __m128 sign = _mm_castsi128_ps(_mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(b.m_mask), 31), 31));
    m_real = _mm_xor_ps(a.m_real, sign);
}

namespace hkSimdReal_AdvancedInterface {

// Debug builds keep the division away from the zeros that isZero marks.
template <hkMathAccuracyMode A>
__forceinline void avoidDivideByZeroInDebug(const __m128 &isZero, __m128 &v) {
}

template <hkMathAccuracyMode A, hkMathDivByZeroMode D>
struct unrollf_setReciprocal;

template <hkMathAccuracyMode A>
struct unrollf_setReciprocal<A, HK_DIV_IGNORE> {
    static __forceinline void apply(__m128 &self, const hkSimdFloat32 &a) {
        switch (A) {
        case HK_ACC_FULL:
            self = _mm_div_ps(g_vectorfConstants[HK_QUADREAL_1], a.m_real);
            break;
        case HK_ACC_23_BIT:
            self = hkMath::quadReciprocal(a.m_real);
            break;
        default:
            self = _mm_rcp_ps(a.m_real);
            break;
        }
    }
};

template <hkMathAccuracyMode A>
struct unrollf_setReciprocal<A, HK_DIV_SET_ZERO> {
    static __forceinline void apply(__m128 &self, const hkSimdFloat32 &a) {
        const __m128 equalsZero = _mm_cmpeq_ps(a.m_real, _mm_setzero_ps());
        hkSimdFloat32 safeA = a;
        avoidDivideByZeroInDebug<A>(equalsZero, safeA.m_real);
        __m128 e;
        unrollf_setReciprocal<A, HK_DIV_IGNORE>::apply(e, safeA);
        self = _mm_andnot_ps(equalsZero, e);
    }
};

template <hkMathAccuracyMode A>
struct unrollf_setReciprocal<A, HK_DIV_SET_HIGH> {
    static __forceinline void apply(__m128 &self, const hkSimdFloat32 &a) {
        const __m128 equalsZero = _mm_cmpeq_ps(a.m_real, _mm_setzero_ps());
        hkSimdFloat32 safeA = a;
        avoidDivideByZeroInDebug<A>(equalsZero, safeA.m_real);
        __m128 e;
        unrollf_setReciprocal<A, HK_DIV_IGNORE>::apply(e, safeA);
        const __m128 sign = _mm_castsi128_ps(_mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(a.m_real), 31), 31));
        const __m128 huge = _mm_xor_ps(_mm_set_ps1(1.8446726e+19f), sign);
        self = _mm_or_ps(_mm_and_ps(huge, equalsZero), _mm_andnot_ps(equalsZero, e));
    }
};

template <hkMathAccuracyMode A>
struct unrollf_setReciprocal<A, HK_DIV_SET_MAX> {
    static __forceinline void apply(__m128 &self, const hkSimdFloat32 &a) {
        const __m128 equalsZero = _mm_cmpeq_ps(a.m_real, _mm_setzero_ps());
        hkSimdFloat32 safeA = a;
        avoidDivideByZeroInDebug<A>(equalsZero, safeA.m_real);
        __m128 e;
        unrollf_setReciprocal<A, HK_DIV_IGNORE>::apply(e, safeA);
        const __m128 sign = _mm_castsi128_ps(_mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(a.m_real), 31), 31));
        const __m128 huge = _mm_xor_ps(_mm_set_ps1(3.40282e+38f), sign);
        self = _mm_or_ps(_mm_and_ps(huge, equalsZero), _mm_andnot_ps(equalsZero, e));
    }
};

// What is nearly 1 becomes 1.
template <hkMathAccuracyMode A>
struct unrollf_setReciprocal<A, HK_DIV_SET_ZERO_AND_ONE> {
    static __forceinline void apply(__m128 &self, const hkSimdFloat32 &a) {
        unrollf_setReciprocal<A, HK_DIV_SET_ZERO>::apply(self, a);
        const __m128 one = g_vectorfConstants[HK_QUADREAL_1];
        const __m128 isOne = _mm_cmple_ps(hkMath::quadFabs(_mm_sub_ps(self, one)), g_vectorfConstants[HK_QUADREAL_EPS]);
        self = _mm_or_ps(_mm_andnot_ps(isOne, self), _mm_and_ps(isOne, one));
    }
};

template <hkMathAccuracyMode A, hkMathDivByZeroMode D>
struct unrollf_setDiv;

template <hkMathAccuracyMode A>
struct unrollf_setDiv<A, HK_DIV_IGNORE> {
    static __forceinline void apply(__m128 &self, const hkSimdFloat32 &a, const hkSimdFloat32 &b) {
        switch (A) {
        case HK_ACC_FULL:
            self = _mm_div_ps(a.m_real, b.m_real);
            break;
        case HK_ACC_23_BIT:
            self = _mm_mul_ps(a.m_real, hkMath::quadReciprocal(b.m_real));
            break;
        default:
            self = _mm_mul_ps(a.m_real, _mm_rcp_ps(b.m_real));
            break;
        }
    }
};

template <hkMathAccuracyMode A>
struct unrollf_setDiv<A, HK_DIV_SET_ZERO> {
    static __forceinline void apply(__m128 &self, const hkSimdFloat32 &a, const hkSimdFloat32 &b) {
        const __m128 equalsZero = _mm_cmpeq_ps(b.m_real, _mm_setzero_ps());
        hkSimdFloat32 safeB = b;
        avoidDivideByZeroInDebug<A>(equalsZero, safeB.m_real);
        __m128 e;
        unrollf_setDiv<A, HK_DIV_IGNORE>::apply(e, a, safeB);
        self = _mm_andnot_ps(equalsZero, e);
    }
};

template <hkMathAccuracyMode A>
struct unrollf_setDiv<A, HK_DIV_SET_HIGH> {
    static __forceinline void apply(__m128 &self, const hkSimdFloat32 &a, const hkSimdFloat32 &b) {
        const __m128 equalsZero = _mm_cmpeq_ps(b.m_real, _mm_setzero_ps());
        hkSimdFloat32 safeB = b;
        avoidDivideByZeroInDebug<A>(equalsZero, safeB.m_real);
        __m128 e;
        unrollf_setDiv<A, HK_DIV_IGNORE>::apply(e, a, safeB);
        const __m128 sign = _mm_castsi128_ps(_mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(a.m_real), 31), 31));
        const __m128 huge = _mm_xor_ps(_mm_set_ps1(1.8446726e+19f), sign);
        self = _mm_or_ps(_mm_and_ps(huge, equalsZero), _mm_andnot_ps(equalsZero, e));
    }
};

template <hkMathAccuracyMode A>
struct unrollf_setDiv<A, HK_DIV_SET_MAX> {
    static __forceinline void apply(__m128 &self, const hkSimdFloat32 &a, const hkSimdFloat32 &b) {
        const __m128 equalsZero = _mm_cmpeq_ps(b.m_real, _mm_setzero_ps());
        hkSimdFloat32 safeB = b;
        avoidDivideByZeroInDebug<A>(equalsZero, safeB.m_real);
        __m128 e;
        unrollf_setDiv<A, HK_DIV_IGNORE>::apply(e, a, safeB);
        const __m128 sign = _mm_castsi128_ps(_mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(a.m_real), 31), 31));
        const __m128 huge = _mm_xor_ps(_mm_set_ps1(3.40282e+38f), sign);
        self = _mm_or_ps(_mm_and_ps(huge, equalsZero), _mm_andnot_ps(equalsZero, e));
    }
};

template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
struct unrollf_sqrt;

template <hkMathAccuracyMode A>
struct unrollf_sqrt<A, HK_SQRT_IGNORE> {
    static __forceinline __m128 apply(const hkSimdFloat32 &self) {
        switch (A) {
        case HK_ACC_FULL:
            return _mm_sqrt_ps(self.m_real);
        case HK_ACC_23_BIT:
            return _mm_mul_ps(self.m_real, hkMath::quadReciprocalSquareRoot(self.m_real));
        default:
            return _mm_mul_ps(self.m_real, _mm_rsqrt_ps(self.m_real));
        }
    }
};

template <hkMathAccuracyMode A>
struct unrollf_sqrt<A, HK_SQRT_SET_ZERO> {
    static __forceinline __m128 apply(const hkSimdFloat32 &self) {
        const __m128 equalsZero = _mm_cmple_ps(self.m_real, _mm_setzero_ps());
        const __m128 e = unrollf_sqrt<A, HK_SQRT_IGNORE>::apply(self);
        return _mm_andnot_ps(equalsZero, e);
    }
};

template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
struct unrollf_sqrtInverse;

template <hkMathAccuracyMode A>
struct unrollf_sqrtInverse<A, HK_SQRT_IGNORE> {
    static __forceinline __m128 apply(const hkSimdFloat32 &self) {
        switch (A) {
        case HK_ACC_FULL:
            return _mm_div_ps(g_vectorfConstants[HK_QUADREAL_1], _mm_sqrt_ps(self.m_real));
        case HK_ACC_23_BIT:
            return hkMath::quadReciprocalSquareRoot(self.m_real);
        default:
            return _mm_rsqrt_ps(self.m_real);
        }
    }
};

template <hkMathAccuracyMode A>
struct unrollf_sqrtInverse<A, HK_SQRT_SET_ZERO> {
    static __forceinline __m128 apply(const hkSimdFloat32 &self) {
        const __m128 equalsZero = _mm_cmple_ps(self.m_real, _mm_setzero_ps());
        hkSimdFloat32 safe = self;
        avoidDivideByZeroInDebug<A>(equalsZero, safe.m_real);
        const __m128 e = unrollf_sqrtInverse<A, HK_SQRT_IGNORE>::apply(safe);
        return _mm_andnot_ps(equalsZero, e);
    }
};

// One number is read and written the same way whatever its alignment.
template <hkMathIoMode A>
struct unrollf_load {
    static __forceinline void apply(__m128 &self, const float *__restrict p) { self = _mm_load_ps1(p); }
};

template <hkMathIoMode A>
struct unrollf_loadH {
    static __forceinline void apply(__m128 &self, const hkHalf *__restrict p) {
        const __m128 h = _mm_castsi128_ps(_mm_cvtsi32_si128(p->getStorage() << 16));
        self = _mm_shuffle_ps(h, h, 0);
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
__forceinline void hkSimdFloat32::setReciprocal(const hkSimdFloat32 &a) {
    hkSimdReal_AdvancedInterface::unrollf_setReciprocal<A, D>::apply(m_real, a);
}

__forceinline void hkSimdFloat32::setReciprocal(const hkSimdFloat32 &a) {
    hkSimdReal_AdvancedInterface::unrollf_setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>::apply(m_real, a);
}

template <hkMathAccuracyMode A, hkMathDivByZeroMode D>
__forceinline void hkSimdFloat32::setDiv(const hkSimdFloat32 &a, const hkSimdFloat32 &b) {
    hkSimdReal_AdvancedInterface::unrollf_setDiv<A, D>::apply(m_real, a, b);
}

__forceinline void hkSimdFloat32::setDiv(const hkSimdFloat32 &a, const hkSimdFloat32 &b) {
    hkSimdReal_AdvancedInterface::unrollf_setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>::apply(m_real, a, b);
}

template <hkMathAccuracyMode A, hkMathDivByZeroMode D>
__forceinline void hkSimdFloat32::div(const hkSimdFloat32 &a) {
    setDiv<A, D>(*this, a);
}

__forceinline void hkSimdFloat32::div(const hkSimdFloat32 &a) {
    setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(*this, a);
}

__forceinline const hkSimdFloat32 hkSimdFloat32::operator/(const hkSimdFloat32 &a) const {
    hkSimdFloat32 d;
    d.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(*this, a);
    return d;
}

template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
__forceinline const hkSimdFloat32 hkSimdFloat32::sqrt() const {
    return hkSimdFloat32::convert((hkSimdReal_AdvancedInterface::unrollf_sqrt<A, S>::apply(*this)));
}

__forceinline const hkSimdFloat32 hkSimdFloat32::sqrt() const {
    return hkSimdFloat32::convert((hkSimdReal_AdvancedInterface::unrollf_sqrt<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>::apply(*this)));
}

template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
__forceinline const hkSimdFloat32 hkSimdFloat32::sqrtInverse() const {
    return hkSimdFloat32::convert((hkSimdReal_AdvancedInterface::unrollf_sqrtInverse<A, S>::apply(*this)));
}

__forceinline const hkSimdFloat32 hkSimdFloat32::sqrtInverse() const {
    return hkSimdFloat32::convert((hkSimdReal_AdvancedInterface::unrollf_sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>::apply(*this)));
}

template <int N, hkMathIoMode A>
__forceinline void hkSimdFloat32::load(const float *p) {
    hkSimdReal_AdvancedInterface::unrollf_load<A>::apply(m_real, p);
}

template <int N>
__forceinline void hkSimdFloat32::load(const float *p) {
    hkSimdReal_AdvancedInterface::unrollf_load<HK_IO_SIMD_ALIGNED>::apply(m_real, p);
}

template <int N, hkMathIoMode A>
__forceinline void hkSimdFloat32::store(float *p) const {
    hkSimdReal_AdvancedInterface::unrollf_store<A>::apply(m_real, p);
}

template <int N>
__forceinline void hkSimdFloat32::store(float *p) const {
    hkSimdReal_AdvancedInterface::unrollf_store<HK_IO_SIMD_ALIGNED>::apply(m_real, p);
}

template <int N>
__forceinline void hkSimdFloat32::load(const hkHalf *p) {
    hkSimdReal_AdvancedInterface::unrollf_loadH<HK_IO_SIMD_ALIGNED>::apply(m_real, p);
}

template <int N>
__forceinline void hkSimdFloat32::store(hkHalf *p) const {
    hkSimdReal_AdvancedInterface::unrollf_storeH<HK_IO_SIMD_ALIGNED, HK_ROUND_DEFAULT>::apply(m_real, p);
}
