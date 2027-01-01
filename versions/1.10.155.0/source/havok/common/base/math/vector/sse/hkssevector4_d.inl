#pragma once
#include <emmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"

// The columns of a matrix become its rows.
#define HK_TRANSPOSE3d(c0, c1, c2)                      \
    {                                                   \
        const __m128d _zero = _mm_setzero_pd();         \
        const __m128d _xy0 = (c0).m_quad.xy;            \
        const __m128d _zw0 = (c0).m_quad.zw;            \
        const __m128d _xy1 = (c1).m_quad.xy;            \
        const __m128d _zw1 = (c1).m_quad.zw;            \
        const __m128d _xy2 = (c2).m_quad.xy;            \
        const __m128d _zw2 = (c2).m_quad.zw;            \
        (c0).m_quad.xy = _mm_unpacklo_pd(_xy0, _xy1);   \
        (c0).m_quad.zw = _mm_unpacklo_pd(_xy2, _zero);  \
        (c1).m_quad.xy = _mm_unpackhi_pd(_xy0, _xy1);   \
        (c1).m_quad.zw = _mm_unpackhi_pd(_xy2, _zero);  \
        (c2).m_quad.xy = _mm_unpacklo_pd(_zw0, _zw1);   \
        (c2).m_quad.zw = _mm_unpacklo_pd(_zw2, _zero);  \
    }

#define HK_TRANSPOSE4d(c0, c1, c2, c3)                 \
    {                                                  \
        const __m128d _xy0 = (c0).m_quad.xy;           \
        const __m128d _zw0 = (c0).m_quad.zw;           \
        const __m128d _xy1 = (c1).m_quad.xy;           \
        const __m128d _zw1 = (c1).m_quad.zw;           \
        const __m128d _xy2 = (c2).m_quad.xy;           \
        const __m128d _zw2 = (c2).m_quad.zw;           \
        const __m128d _xy3 = (c3).m_quad.xy;           \
        const __m128d _zw3 = (c3).m_quad.zw;           \
        (c0).m_quad.xy = _mm_unpacklo_pd(_xy0, _xy1);  \
        (c0).m_quad.zw = _mm_unpacklo_pd(_xy2, _xy3);  \
        (c1).m_quad.xy = _mm_unpackhi_pd(_xy0, _xy1);  \
        (c1).m_quad.zw = _mm_unpackhi_pd(_xy2, _xy3);  \
        (c2).m_quad.xy = _mm_unpacklo_pd(_zw0, _zw1);  \
        (c2).m_quad.zw = _mm_unpacklo_pd(_zw2, _zw3);  \
        (c3).m_quad.xy = _mm_unpackhi_pd(_zw0, _zw1);  \
        (c3).m_quad.zw = _mm_unpackhi_pd(_zw2, _zw3);  \
    }

namespace hkVector4_AdvancedInterface {

// The components I and J of a vector, from the halves that have them.
template <int I, int J>
__forceinline __m128d selectTwo(const __m128d i, const __m128d j) {
    if ((I & 1) == 0 && (J & 1) == 1) {
        return I / 2 == J / 2 ? i : _mm_move_sd(j, i);
    }
    if ((I & 1) == 1 && (J & 1) == 0) {
        return _mm_shuffle_pd(i, j, 1);
    }
    return (I & 1) ? _mm_unpackhi_pd(i, j) : _mm_unpacklo_pd(i, j);
}

// All four components as floats, and back.
__forceinline __m128 toFloats(const hkQuadDouble64 &v) {
    return _mm_shuffle_ps(_mm_cvtpd_ps(v.xy), _mm_cvtpd_ps(v.zw), _MM_SHUFFLE(1, 0, 1, 0));
}

__forceinline __m128d highToDoubles(const __m128 &f) {
    return _mm_cvtps_pd(_mm_shuffle_ps(f, f, _MM_SHUFFLE(1, 0, 3, 2)));
}

template <hkMathAccuracyMode A>
struct unrolld_setReciprocalFunc {
    static __forceinline void apply(__m128 &self, const __m128 &a) { self = A == HK_ACC_23_BIT ? hkMath::quadReciprocal(a) : _mm_rcp_ps(a); }
};

template <hkMathAccuracyMode A>
struct unrolld_setSqrtInverseFunc {
    static __forceinline void apply(__m128 &self, const __m128 &a) {
        self = A == HK_ACC_23_BIT ? hkMath::quadReciprocalSquareRoot(a) : _mm_rsqrt_ps(a);
    }
};

template <hkMathAccuracyMode A, hkMathDivByZeroMode D>
struct unrolld_setReciprocal;

template <hkMathAccuracyMode A>
struct unrolld_setReciprocal<A, HK_DIV_IGNORE> {
    static __forceinline void apply(hkQuadDouble64 &self, const hkVector4d &a) {
        if (A == HK_ACC_FULL) {
            self.xy = _mm_div_pd(g_vectordConstants[HK_QUADREAL_1].xy, a.m_quad.xy);
            self.zw = _mm_div_pd(g_vectordConstants[HK_QUADREAL_1].zw, a.m_quad.zw);
        } else {
            __m128 r;
            unrolld_setReciprocalFunc<A>::apply(r, toFloats(a.m_quad));
            const __m128d rXY = _mm_cvtps_pd(r);
            const __m128d rZW = highToDoubles(r);
            self.xy = rXY;
            self.zw = rZW;
        }
    }
};

template <hkMathAccuracyMode A>
struct unrolld_setReciprocal<A, HK_DIV_SET_ZERO> {
    static __forceinline void apply(hkQuadDouble64 &self, const hkVector4d &a) {
        const __m128d isZeroXY = _mm_cmpeq_pd(a.m_quad.xy, _mm_setzero_pd());
        const __m128d isZeroZW = _mm_cmpeq_pd(a.m_quad.zw, _mm_setzero_pd());
        unrolld_setReciprocal<A, HK_DIV_IGNORE>::apply(self, a);
        self.xy = _mm_andnot_pd(isZeroXY, self.xy);
        self.zw = _mm_andnot_pd(isZeroZW, self.zw);
    }
};

template <hkMathAccuracyMode A, hkMathDivByZeroMode D>
struct unrolld_setDiv;

template <hkMathAccuracyMode A>
struct unrolld_setDiv<A, HK_DIV_IGNORE> {
    static __forceinline void apply(hkQuadDouble64 &self, const hkVector4d &a, const hkVector4d &b) {
        if (A == HK_ACC_FULL) {
            self.xy = _mm_div_pd(a.m_quad.xy, b.m_quad.xy);
            self.zw = _mm_div_pd(a.m_quad.zw, b.m_quad.zw);
        } else {
            __m128 r;
            unrolld_setReciprocalFunc<A>::apply(r, toFloats(b.m_quad));
            const __m128d rXY = _mm_cvtps_pd(r);
            const __m128d rZW = highToDoubles(r);
            self.xy = _mm_mul_pd(a.m_quad.xy, rXY);
            self.zw = _mm_mul_pd(a.m_quad.zw, rZW);
        }
    }
};

template <hkMathAccuracyMode A>
struct unrolld_setDiv<A, HK_DIV_SET_ZERO> {
    static __forceinline void apply(hkQuadDouble64 &self, const hkVector4d &a, const hkVector4d &b) {
        const __m128d isZeroXY = _mm_cmpeq_pd(b.m_quad.xy, _mm_setzero_pd());
        const __m128d isZeroZW = _mm_cmpeq_pd(b.m_quad.zw, _mm_setzero_pd());
        unrolld_setDiv<A, HK_DIV_IGNORE>::apply(self, a, b);
        self.xy = _mm_andnot_pd(isZeroXY, self.xy);
        self.zw = _mm_andnot_pd(isZeroZW, self.zw);
    }
};

template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
struct unrolld_setSqrt {
    static __forceinline void apply(hkQuadDouble64 &self, const hkVector4d &a) {
        const __m128d isNegativeXY = _mm_cmple_pd(a.m_quad.xy, _mm_setzero_pd());
        const __m128d isNegativeZW = _mm_cmple_pd(a.m_quad.zw, _mm_setzero_pd());
        if (A == HK_ACC_FULL) {
            self.xy = _mm_sqrt_pd(a.m_quad.xy);
            self.zw = _mm_sqrt_pd(a.m_quad.zw);
        } else {
            const __m128 f = toFloats(a.m_quad);
            __m128 r;
            unrolld_setSqrtInverseFunc<A>::apply(r, f);
            r = _mm_mul_ps(f, r);
            self.xy = _mm_cvtps_pd(r);
            self.zw = highToDoubles(r);
        }
        if (S == HK_SQRT_SET_ZERO) {
            self.xy = _mm_andnot_pd(isNegativeXY, self.xy);
            self.zw = _mm_andnot_pd(isNegativeZW, self.zw);
        }
    }
};

template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
struct unrolld_setSqrtInverse {
    static __forceinline void apply(hkQuadDouble64 &self, const hkVector4d &a) {
        const __m128d isNegativeXY = _mm_cmple_pd(a.m_quad.xy, _mm_setzero_pd());
        const __m128d isNegativeZW = _mm_cmple_pd(a.m_quad.zw, _mm_setzero_pd());
        if (A == HK_ACC_FULL) {
            self.xy = _mm_div_pd(g_vectordConstants[HK_QUADREAL_1].xy, _mm_sqrt_pd(a.m_quad.xy));
            self.zw = _mm_div_pd(g_vectordConstants[HK_QUADREAL_1].zw, _mm_sqrt_pd(a.m_quad.zw));
        } else {
            const __m128 f = toFloats(a.m_quad);
            __m128 r;
            unrolld_setSqrtInverseFunc<A>::apply(r, f);
            self.xy = _mm_cvtps_pd(r);
            self.zw = highToDoubles(r);
        }
        if (S == HK_SQRT_SET_ZERO) {
            self.xy = _mm_andnot_pd(isNegativeXY, self.xy);
            self.zw = _mm_andnot_pd(isNegativeZW, self.zw);
        }
    }
};

// N numbers, the components behind them are undefined.
template <int N, hkMathIoMode A>
struct unrolld_load {
    static __forceinline void apply(hkQuadDouble64 &self, const float *__restrict p) {
        __m128 f;
        unrollf_load<N, A>::apply(f, p);
        self.xy = _mm_cvtps_pd(f);
        self.zw = highToDoubles(f);
    }
};

template <int N, hkMathIoMode A>
struct unrolld_load_D {
    static __forceinline void apply(hkQuadDouble64 &self, const double *__restrict p) {
        if (N == 1) {
            self.xy = _mm_load_sd(p);
            return;
        }
        self.xy = A < HK_IO_SIMD_ALIGNED ? _mm_loadu_pd(p) : _mm_load_pd(p);
        if (N == 3) {
            self.zw = _mm_load_sd(p + 2);
        } else if (N == 4) {
            self.zw = A < HK_IO_SIMD_ALIGNED ? _mm_loadu_pd(p + 2) : _mm_load_pd(p + 2);
        }
    }
};

template <int N, hkMathIoMode A>
struct unrolld_store {
    static __forceinline void apply(const hkQuadDouble64 &self, float *__restrict p) {
        unrollf_store<N, A>::apply(_mm_movelh_ps(_mm_cvtpd_ps(self.xy), _mm_cvtpd_ps(self.zw)), p);
    }
};

template <int N, hkMathIoMode A>
struct unrolld_store_D {
    static __forceinline void apply(const hkQuadDouble64 &self, double *__restrict p) {
        if (N == 1) {
            _mm_store_sd(p, self.xy);
        } else if (A < HK_IO_SIMD_ALIGNED) {
            _mm_storeu_pd(p, self.xy);
            if (N == 4) {
                _mm_storeu_pd(p + 2, self.zw);
            }
        } else {
            _mm_store_pd(p, self.xy);
            if (N == 4) {
                _mm_store_pd(p + 2, self.zw);
            }
        }
        if (N == 3) {
            _mm_store_sd(p + 2, self.zw);
        }
    }
};

}  // namespace hkVector4_AdvancedInterface

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
__forceinline hkVector4d::hkVector4d(double a, double b, double c, double d) {
    set(a, b, c, d);
}

__forceinline hkVector4d::hkVector4d(const hkVector4d &v) {
    m_quad = v.m_quad;
}
#endif

__forceinline void hkVector4d::set(double a, double b, double c, double d) {
    m_quad.xy = _mm_setr_pd(a, b);
    m_quad.zw = _mm_setr_pd(c, d);
}

__forceinline void hkVector4d::set(const hkSimdDouble64 &a, const hkSimdDouble64 &b, const hkSimdDouble64 &c, const hkSimdDouble64 &d) {
    m_quad.xy = _mm_unpacklo_pd(a.m_real, b.m_real);
    m_quad.zw = _mm_unpacklo_pd(c.m_real, d.m_real);
}

__forceinline void hkVector4d::setAll(const double &a) {
    m_quad.xy = _mm_load1_pd(&a);
    m_quad.zw = _mm_load1_pd(&a);
}

__forceinline void hkVector4d::setAll(const hkSimdDouble64 &a) {
    m_quad.xy = a.m_real;
    m_quad.zw = a.m_real;
}

__forceinline void hkVector4d::setZero() {
    const __m128d zero = _mm_setzero_pd();
    m_quad.xy = zero;
    m_quad.zw = zero;
}

template <int vectorConstant>
__forceinline void hkVector4d::setConstant() {
    m_quad = g_vectordConstants[vectorConstant];
}

template <>
__forceinline void hkVector4d::zeroComponent<0>() {
    m_quad.xy = _mm_move_sd(m_quad.xy, _mm_setzero_pd());
}

template <>
__forceinline void hkVector4d::zeroComponent<1>() {
    m_quad.xy = _mm_move_sd(_mm_setzero_pd(), m_quad.xy);
}

template <>
__forceinline void hkVector4d::zeroComponent<2>() {
    m_quad.zw = _mm_move_sd(m_quad.zw, _mm_setzero_pd());
}

template <>
__forceinline void hkVector4d::zeroComponent<3>() {
    m_quad.zw = _mm_move_sd(_mm_setzero_pd(), m_quad.zw);
}

__forceinline void hkVector4d::zeroComponent(const int i) {
    switch (i) {
    case 3:
        zeroComponent<3>();
        break;
    case 2:
        zeroComponent<2>();
        break;
    case 1:
        zeroComponent<1>();
        break;
    default:
        zeroComponent<0>();
        break;
    }
}

template <>
__forceinline const hkSimdDouble64 hkVector4d::getComponent<0>() const {
    return hkSimdDouble64::convert(_mm_unpacklo_pd(m_quad.xy, m_quad.xy));
}

template <>
__forceinline const hkSimdDouble64 hkVector4d::getComponent<1>() const {
    return hkSimdDouble64::convert(_mm_unpackhi_pd(m_quad.xy, m_quad.xy));
}

template <>
__forceinline const hkSimdDouble64 hkVector4d::getComponent<2>() const {
    return hkSimdDouble64::convert(_mm_unpacklo_pd(m_quad.zw, m_quad.zw));
}

template <>
__forceinline const hkSimdDouble64 hkVector4d::getComponent<3>() const {
    return hkSimdDouble64::convert(_mm_unpackhi_pd(m_quad.zw, m_quad.zw));
}

__forceinline const hkSimdDouble64 hkVector4d::getComponent(const int i) const {
    switch (i) {
    case 3:
        return getComponent<3>();
    case 2:
        return getComponent<2>();
    case 1:
        return getComponent<1>();
    default:
        return getComponent<0>();
    }
}

__forceinline void hkVector4d::setAdd(const hkVector4d &a, const hkVector4d &b) {
    m_quad.xy = _mm_add_pd(a.m_quad.xy, b.m_quad.xy);
    m_quad.zw = _mm_add_pd(a.m_quad.zw, b.m_quad.zw);
}

__forceinline void hkVector4d::setAdd(const hkVector4d &a, const hkSimdDouble64 &b) {
    m_quad.xy = _mm_add_pd(a.m_quad.xy, b.m_real);
    m_quad.zw = _mm_add_pd(a.m_quad.zw, b.m_real);
}

__forceinline void hkVector4d::setSub(const hkVector4d &a, const hkVector4d &b) {
    m_quad.xy = _mm_sub_pd(a.m_quad.xy, b.m_quad.xy);
    m_quad.zw = _mm_sub_pd(a.m_quad.zw, b.m_quad.zw);
}

__forceinline void hkVector4d::setSub(const hkVector4d &a, const hkSimdDouble64 &b) {
    m_quad.xy = _mm_sub_pd(a.m_quad.xy, b.m_real);
    m_quad.zw = _mm_sub_pd(a.m_quad.zw, b.m_real);
}

__forceinline void hkVector4d::setMul(const hkVector4d &a, const hkVector4d &b) {
    m_quad.xy = _mm_mul_pd(a.m_quad.xy, b.m_quad.xy);
    m_quad.zw = _mm_mul_pd(a.m_quad.zw, b.m_quad.zw);
}

__forceinline void hkVector4d::setMul(const hkVector4d &a, const hkSimdDouble64 &b) {
    m_quad.xy = _mm_mul_pd(a.m_quad.xy, b.m_real);
    m_quad.zw = _mm_mul_pd(a.m_quad.zw, b.m_real);
}

__forceinline void hkVector4d::setSubMul(const hkVector4d &a, const hkVector4d &x, const hkSimdDouble64 &y) {
    m_quad.xy = _mm_sub_pd(a.m_quad.xy, _mm_mul_pd(x.m_quad.xy, y.m_real));
    m_quad.zw = _mm_sub_pd(a.m_quad.zw, _mm_mul_pd(x.m_quad.zw, y.m_real));
}

__forceinline void hkVector4d::setSubMul(const hkVector4d &a, const hkVector4d &x, const hkVector4d &y) {
    m_quad.xy = _mm_sub_pd(a.m_quad.xy, _mm_mul_pd(x.m_quad.xy, y.m_quad.xy));
    m_quad.zw = _mm_sub_pd(a.m_quad.zw, _mm_mul_pd(x.m_quad.zw, y.m_quad.zw));
}

__forceinline void hkVector4d::setAddMul(const hkVector4d &a, const hkVector4d &x, const hkSimdDouble64 &y) {
    m_quad.xy = _mm_add_pd(a.m_quad.xy, _mm_mul_pd(x.m_quad.xy, y.m_real));
    m_quad.zw = _mm_add_pd(a.m_quad.zw, _mm_mul_pd(x.m_quad.zw, y.m_real));
}

__forceinline void hkVector4d::setAddMul(const hkVector4d &a, const hkVector4d &x, const hkVector4d &y) {
    m_quad.xy = _mm_add_pd(a.m_quad.xy, _mm_mul_pd(x.m_quad.xy, y.m_quad.xy));
    m_quad.zw = _mm_add_pd(a.m_quad.zw, _mm_mul_pd(x.m_quad.zw, y.m_quad.zw));
}

__forceinline void hkVector4d::setCross(const hkVector4d &v0, const hkVector4d &v1) {
    // z and x, then y and w
    const __m128d v1yz = _mm_shuffle_pd(v1.m_quad.xy, v1.m_quad.zw, 1);
    const __m128d v0yz = _mm_shuffle_pd(v0.m_quad.xy, v0.m_quad.zw, 1);
    const __m128d zx = _mm_sub_pd(_mm_mul_pd(v0.m_quad.xy, v1yz), _mm_mul_pd(v1.m_quad.xy, v0yz));
    const __m128d v1xw = _mm_shuffle_pd(v1.m_quad.xy, v1.m_quad.zw, 2);
    const __m128d v0xw = _mm_shuffle_pd(v0.m_quad.xy, v0.m_quad.zw, 2);
    const __m128d yw = _mm_sub_pd(_mm_mul_pd(v0.m_quad.zw, v1xw), _mm_mul_pd(v1.m_quad.zw, v0xw));
    m_quad.xy = _mm_shuffle_pd(zx, yw, 1);
    m_quad.zw = _mm_shuffle_pd(zx, yw, 2);
}

__forceinline const hkVector4dComparison hkVector4d::less(const hkVector4d &a) const {
    hkVector4dComparison comp;
    comp.m_mask.xy = _mm_cmplt_pd(m_quad.xy, a.m_quad.xy);
    comp.m_mask.zw = _mm_cmplt_pd(m_quad.zw, a.m_quad.zw);
    return comp;
}

__forceinline const hkVector4dComparison hkVector4d::lessEqual(const hkVector4d &a) const {
    hkVector4dComparison comp;
    comp.m_mask.xy = _mm_cmple_pd(m_quad.xy, a.m_quad.xy);
    comp.m_mask.zw = _mm_cmple_pd(m_quad.zw, a.m_quad.zw);
    return comp;
}

__forceinline const hkVector4dComparison hkVector4d::greater(const hkVector4d &a) const {
    hkVector4dComparison comp;
    comp.m_mask.xy = _mm_cmpgt_pd(m_quad.xy, a.m_quad.xy);
    comp.m_mask.zw = _mm_cmpgt_pd(m_quad.zw, a.m_quad.zw);
    return comp;
}

__forceinline const hkVector4dComparison hkVector4d::greaterEqual(const hkVector4d &a) const {
    hkVector4dComparison comp;
    comp.m_mask.xy = _mm_cmpge_pd(m_quad.xy, a.m_quad.xy);
    comp.m_mask.zw = _mm_cmpge_pd(m_quad.zw, a.m_quad.zw);
    return comp;
}

__forceinline const hkVector4dComparison hkVector4d::equal(const hkVector4d &a) const {
    hkVector4dComparison comp;
    comp.m_mask.xy = _mm_cmpeq_pd(a.m_quad.xy, m_quad.xy);
    comp.m_mask.zw = _mm_cmpeq_pd(a.m_quad.zw, m_quad.zw);
    return comp;
}

__forceinline const hkVector4dComparison hkVector4d::notEqual(const hkVector4d &a) const {
    hkVector4dComparison comp;
    comp.m_mask.xy = _mm_cmpneq_pd(a.m_quad.xy, m_quad.xy);
    comp.m_mask.zw = _mm_cmpneq_pd(a.m_quad.zw, m_quad.zw);
    return comp;
}

__forceinline const hkVector4dComparison hkVector4d::lessZero() const {
    const __m128d zero = _mm_setzero_pd();
    hkVector4dComparison comp;
    comp.m_mask.xy = _mm_cmplt_pd(m_quad.xy, zero);
    comp.m_mask.zw = _mm_cmplt_pd(m_quad.zw, zero);
    return comp;
}

__forceinline const hkVector4dComparison hkVector4d::lessEqualZero() const {
    const __m128d zero = _mm_setzero_pd();
    hkVector4dComparison comp;
    comp.m_mask.xy = _mm_cmple_pd(m_quad.xy, zero);
    comp.m_mask.zw = _mm_cmple_pd(m_quad.zw, zero);
    return comp;
}

__forceinline const hkVector4dComparison hkVector4d::greaterZero() const {
    const __m128d zero = _mm_setzero_pd();
    hkVector4dComparison comp;
    comp.m_mask.xy = _mm_cmpgt_pd(m_quad.xy, zero);
    comp.m_mask.zw = _mm_cmpgt_pd(m_quad.zw, zero);
    return comp;
}

__forceinline const hkVector4dComparison hkVector4d::greaterEqualZero() const {
    const __m128d zero = _mm_setzero_pd();
    hkVector4dComparison comp;
    comp.m_mask.xy = _mm_cmpge_pd(m_quad.xy, zero);
    comp.m_mask.zw = _mm_cmpge_pd(m_quad.zw, zero);
    return comp;
}

__forceinline const hkVector4dComparison hkVector4d::equalZero() const {
    const __m128d zero = _mm_setzero_pd();
    hkVector4dComparison comp;
    comp.m_mask.xy = _mm_cmpeq_pd(m_quad.xy, zero);
    comp.m_mask.zw = _mm_cmpeq_pd(m_quad.zw, zero);
    return comp;
}

__forceinline const hkVector4dComparison hkVector4d::notEqualZero() const {
    const __m128d zero = _mm_setzero_pd();
    hkVector4dComparison comp;
    comp.m_mask.xy = _mm_cmpneq_pd(m_quad.xy, zero);
    comp.m_mask.zw = _mm_cmpneq_pd(m_quad.zw, zero);
    return comp;
}

__forceinline const hkVector4dComparison hkVector4d::signBitSet() const {
    hkVector4dComparison comp;
    comp.m_mask.xy = _mm_castsi128_pd(_mm_srai_epi32(_mm_shuffle_epi32(_mm_castpd_si128(m_quad.xy), _MM_SHUFFLE(3, 3, 1, 1)), 31));
    comp.m_mask.zw = _mm_castsi128_pd(_mm_srai_epi32(_mm_shuffle_epi32(_mm_castpd_si128(m_quad.zw), _MM_SHUFFLE(3, 3, 1, 1)), 31));
    return comp;
}

__forceinline const hkVector4dComparison hkVector4d::signBitClear() const {
    hkVector4dComparison comp;
    comp.m_mask.xy = _mm_castsi128_pd(_mm_cmpeq_epi32(_mm_srai_epi32(_mm_shuffle_epi32(_mm_castpd_si128(m_quad.xy), _MM_SHUFFLE(3, 3, 1, 1)), 31), _mm_setzero_si128()));
    comp.m_mask.zw = _mm_castsi128_pd(_mm_cmpeq_epi32(_mm_srai_epi32(_mm_shuffle_epi32(_mm_castpd_si128(m_quad.zw), _MM_SHUFFLE(3, 3, 1, 1)), 31), _mm_setzero_si128()));
    return comp;
}

__forceinline void hkVector4d::setSelect(const hkVector4dComparison &comp, const hkVector4d &trueValue, const hkVector4d &falseValue) {
    m_quad.xy = _mm_or_pd(_mm_and_pd(comp.m_mask.xy, trueValue.m_quad.xy), _mm_andnot_pd(comp.m_mask.xy, falseValue.m_quad.xy));
    m_quad.zw = _mm_or_pd(_mm_and_pd(comp.m_mask.zw, trueValue.m_quad.zw), _mm_andnot_pd(comp.m_mask.zw, falseValue.m_quad.zw));
}

__forceinline void hkVector4d::zeroIfFalse(const hkVector4dComparison &comp) {
    m_quad.xy = _mm_and_pd(comp.m_mask.xy, m_quad.xy);
    m_quad.zw = _mm_and_pd(comp.m_mask.zw, m_quad.zw);
}

__forceinline void hkVector4d::zeroIfTrue(const hkVector4dComparison &comp) {
    m_quad.xy = _mm_andnot_pd(comp.m_mask.xy, m_quad.xy);
    m_quad.zw = _mm_andnot_pd(comp.m_mask.zw, m_quad.zw);
}

template <int M>
__forceinline void hkVector4d::setSelect(const hkVector4d &trueValue, const hkVector4d &falseValue) {
    hkVector4dComparison comp;
    comp.set<M>();
    setSelect(comp, trueValue, falseValue);
}

template <>
__forceinline void hkVector4d::setNeg<1>(const hkVector4d &v) {
    const __m128i sign = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 3);
    m_quad.xy = _mm_xor_pd(v.m_quad.xy, _mm_castsi128_pd(sign));
    m_quad.zw = v.m_quad.zw;
}

template <>
__forceinline void hkVector4d::setNeg<2>(const hkVector4d &v) {
    const __m128i sign = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 3);
    const __m128d signs = _mm_castsi128_pd(_mm_shuffle_epi32(sign, _MM_SHUFFLE(1, 0, 1, 0)));
    m_quad.xy = _mm_xor_pd(v.m_quad.xy, signs);
    m_quad.zw = v.m_quad.zw;
}

template <>
__forceinline void hkVector4d::setNeg<3>(const hkVector4d &v) {
    const __m128i sign = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 3);
    const __m128d signs = _mm_castsi128_pd(_mm_shuffle_epi32(sign, _MM_SHUFFLE(1, 0, 1, 0)));
    m_quad.xy = _mm_xor_pd(v.m_quad.xy, signs);
    m_quad.zw = _mm_xor_pd(v.m_quad.zw, _mm_castsi128_pd(sign));
}

template <>
__forceinline void hkVector4d::setNeg<4>(const hkVector4d &v) {
    const __m128i sign = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 3);
    const __m128d signs = _mm_castsi128_pd(_mm_shuffle_epi32(sign, _MM_SHUFFLE(1, 0, 1, 0)));
    m_quad.xy = _mm_xor_pd(v.m_quad.xy, signs);
    m_quad.zw = _mm_xor_pd(v.m_quad.zw, signs);
}

__forceinline void hkVector4d::setAbs(const hkVector4d &v) {
    m_quad.xy = hkMath::twoFabs(v.m_quad.xy);
    m_quad.zw = hkMath::twoFabs(v.m_quad.zw);
}

__forceinline void hkVector4d::setMin(const hkVector4d &a, const hkVector4d &b) {
    m_quad.xy = _mm_min_pd(a.m_quad.xy, b.m_quad.xy);
    m_quad.zw = _mm_min_pd(a.m_quad.zw, b.m_quad.zw);
}

__forceinline void hkVector4d::setMax(const hkVector4d &a, const hkVector4d &b) {
    m_quad.xy = _mm_max_pd(a.m_quad.xy, b.m_quad.xy);
    m_quad.zw = _mm_max_pd(a.m_quad.zw, b.m_quad.zw);
}

template <>
__forceinline const hkSimdDouble64 hkVector4d::dot<1>(const hkVector4d &a) const {
    const __m128d xy = _mm_mul_pd(m_quad.xy, a.m_quad.xy);
    return hkSimdDouble64::convert(_mm_unpacklo_pd(xy, xy));
}

template <>
__forceinline const hkSimdDouble64 hkVector4d::dot<2>(const hkVector4d &a) const {
    const __m128d xy = _mm_mul_pd(m_quad.xy, a.m_quad.xy);
    return hkSimdDouble64::convert(_mm_add_pd(_mm_unpacklo_pd(xy, xy), _mm_unpackhi_pd(xy, xy)));
}

template <>
__forceinline const hkSimdDouble64 hkVector4d::dot<3>(const hkVector4d &a) const {
    const __m128d xy = _mm_mul_pd(m_quad.xy, a.m_quad.xy);
    const __m128d zw = _mm_mul_pd(m_quad.zw, a.m_quad.zw);
    return hkSimdDouble64::convert(_mm_add_pd(_mm_add_pd(_mm_unpacklo_pd(xy, xy), _mm_unpackhi_pd(xy, xy)), _mm_unpacklo_pd(zw, zw)));
}

template <>
__forceinline const hkSimdDouble64 hkVector4d::dot<4>(const hkVector4d &a) const {
    const __m128d xy = _mm_mul_pd(m_quad.xy, a.m_quad.xy);
    const __m128d zw = _mm_mul_pd(m_quad.zw, a.m_quad.zw);
    const __m128d pairs = _mm_add_pd(xy, zw);
    return hkSimdDouble64::convert(_mm_add_pd(_mm_shuffle_pd(pairs, pairs, 1), pairs));
}

__forceinline const hkSimdDouble64 hkVector4d::dot4xyz1(const hkVector4d &a) const {
    return dot<3>(a) + getComponent<3>();
}

template <>
__forceinline const hkSimdDouble64 hkVector4d::horizontalAdd<1>() const {
    return getComponent<0>();
}

template <>
__forceinline const hkSimdDouble64 hkVector4d::horizontalAdd<2>() const {
    const __m128d xy = _mm_add_pd(_mm_shuffle_pd(m_quad.xy, m_quad.xy, 1), m_quad.xy);
    return hkSimdDouble64::convert(xy);
}

template <>
__forceinline const hkSimdDouble64 hkVector4d::horizontalAdd<3>() const {
    const __m128d xy = _mm_add_pd(_mm_shuffle_pd(m_quad.xy, m_quad.xy, 1), m_quad.xy);
    return hkSimdDouble64::convert(_mm_add_pd(xy, _mm_unpacklo_pd(m_quad.zw, m_quad.zw)));
}

template <>
__forceinline const hkSimdDouble64 hkVector4d::horizontalAdd<4>() const {
    const __m128d pairs = _mm_add_pd(m_quad.xy, m_quad.zw);
    const __m128d all = _mm_add_pd(_mm_shuffle_pd(pairs, pairs, 1), pairs);
    return hkSimdDouble64::convert(_mm_shuffle_pd(all, all, 0));
}

template <>
__forceinline const hkSimdDouble64 hkVector4d::horizontalMul<1>() const {
    return getComponent<0>();
}

template <>
__forceinline const hkSimdDouble64 hkVector4d::horizontalMul<2>() const {
    const __m128d xy = _mm_mul_pd(_mm_shuffle_pd(m_quad.xy, m_quad.xy, 1), m_quad.xy);
    return hkSimdDouble64::convert(xy);
}

template <>
__forceinline const hkSimdDouble64 hkVector4d::horizontalMul<3>() const {
    const __m128d xy = _mm_mul_pd(_mm_shuffle_pd(m_quad.xy, m_quad.xy, 1), m_quad.xy);
    return hkSimdDouble64::convert(_mm_mul_pd(xy, _mm_unpacklo_pd(m_quad.zw, m_quad.zw)));
}

template <>
__forceinline const hkSimdDouble64 hkVector4d::horizontalMul<4>() const {
    const __m128d pairs = _mm_mul_pd(m_quad.xy, m_quad.zw);
    const __m128d all = _mm_mul_pd(_mm_shuffle_pd(pairs, pairs, 1), pairs);
    return hkSimdDouble64::convert(_mm_shuffle_pd(all, all, 0));
}

template <>
__forceinline const hkSimdDouble64 hkVector4d::horizontalMin<1>() const {
    return getComponent<0>();
}

template <>
__forceinline const hkSimdDouble64 hkVector4d::horizontalMin<2>() const {
    const __m128d xy = _mm_min_pd(_mm_shuffle_pd(m_quad.xy, m_quad.xy, 1), m_quad.xy);
    return hkSimdDouble64::convert(xy);
}

template <>
__forceinline const hkSimdDouble64 hkVector4d::horizontalMin<3>() const {
    const __m128d xy = _mm_min_pd(_mm_shuffle_pd(m_quad.xy, m_quad.xy, 1), m_quad.xy);
    const __m128d xyz = _mm_min_pd(xy, m_quad.zw);
    return hkSimdDouble64::convert(_mm_shuffle_pd(xyz, xyz, 0));
}

template <>
__forceinline const hkSimdDouble64 hkVector4d::horizontalMin<4>() const {
    const __m128d pairs = _mm_min_pd(m_quad.xy, m_quad.zw);
    const __m128d all = _mm_min_pd(_mm_shuffle_pd(pairs, pairs, 1), pairs);
    return hkSimdDouble64::convert(_mm_shuffle_pd(all, all, 0));
}

template <>
__forceinline const hkSimdDouble64 hkVector4d::horizontalMax<1>() const {
    return getComponent<0>();
}

template <>
__forceinline const hkSimdDouble64 hkVector4d::horizontalMax<2>() const {
    const __m128d xy = _mm_max_pd(_mm_shuffle_pd(m_quad.xy, m_quad.xy, 1), m_quad.xy);
    return hkSimdDouble64::convert(xy);
}

template <>
__forceinline const hkSimdDouble64 hkVector4d::horizontalMax<3>() const {
    const __m128d xy = _mm_max_pd(_mm_shuffle_pd(m_quad.xy, m_quad.xy, 1), m_quad.xy);
    const __m128d xyz = _mm_max_pd(xy, m_quad.zw);
    return hkSimdDouble64::convert(_mm_shuffle_pd(xyz, xyz, 0));
}

template <>
__forceinline const hkSimdDouble64 hkVector4d::horizontalMax<4>() const {
    const __m128d pairs = _mm_max_pd(m_quad.xy, m_quad.zw);
    const __m128d all = _mm_max_pd(_mm_shuffle_pd(pairs, pairs, 1), pairs);
    return hkSimdDouble64::convert(_mm_shuffle_pd(all, all, 0));
}

__forceinline double &hkVector4d::operator()(int a) {
    return a < 2 ? reinterpret_cast<double *>(&m_quad.xy)[a] : reinterpret_cast<double *>(&m_quad.zw)[a - 2];
}

__forceinline const double &hkVector4d::operator()(int a) const {
    return a < 2 ? reinterpret_cast<const double *>(&m_quad.xy)[a] : reinterpret_cast<const double *>(&m_quad.zw)[a - 2];
}

__forceinline void hkVector4d::setXYZ_W(const hkVector4d &xyz, const hkVector4d &w) {
    m_quad.xy = xyz.m_quad.xy;
    m_quad.zw = _mm_move_sd(w.m_quad.zw, xyz.m_quad.zw);
}

__forceinline void hkVector4d::setXYZ_W(const hkVector4d &xyz, const hkSimdDouble64 &w) {
    m_quad.xy = xyz.m_quad.xy;
    m_quad.zw = _mm_move_sd(w.m_real, xyz.m_quad.zw);
}

__forceinline void hkVector4d::setW(const hkVector4d &w) {
    m_quad.zw = _mm_move_sd(w.m_quad.zw, m_quad.zw);
}

__forceinline void hkVector4d::setW(const hkSimdDouble64 &w) {
    m_quad.zw = _mm_move_sd(w.m_real, m_quad.zw);
}

__forceinline void hkVector4d::setXYZ(const hkVector4d &xyz) {
    m_quad.xy = xyz.m_quad.xy;
    m_quad.zw = _mm_move_sd(m_quad.zw, xyz.m_quad.zw);
}

__forceinline void hkVector4d::setXYZ(const hkSimdDouble64 &xyz) {
    m_quad.xy = xyz.m_real;
    m_quad.zw = _mm_move_sd(m_quad.zw, xyz.m_real);
}

__forceinline void hkVector4d::setXYZ(double xyz) {
    setXYZ(hkSimdDouble64::fromFloat(xyz));
}

__forceinline void hkVector4d::addXYZ(const hkVector4d &xyz) {
    m_quad.xy = _mm_add_pd(m_quad.xy, xyz.m_quad.xy);
    m_quad.zw = _mm_add_pd(m_quad.zw, xyz.m_quad.zw);
}

__forceinline void hkVector4d::subXYZ(const hkVector4d &xyz) {
    m_quad.xy = _mm_sub_pd(m_quad.xy, xyz.m_quad.xy);
    m_quad.zw = _mm_sub_pd(m_quad.zw, xyz.m_quad.zw);
}

__forceinline void hkVector4d::setXYZ_0(const hkVector4d &xyz) {
    m_quad.xy = xyz.m_quad.xy;
    m_quad.zw = _mm_move_sd(_mm_setzero_pd(), xyz.m_quad.zw);
}

template <>
__forceinline void hkVector4d::setComponent<0>(const hkSimdDouble64 &val) {
    m_quad.xy = _mm_move_sd(m_quad.xy, val.m_real);
}

template <>
__forceinline void hkVector4d::setComponent<1>(const hkSimdDouble64 &val) {
    m_quad.xy = _mm_move_sd(val.m_real, m_quad.xy);
}

template <>
__forceinline void hkVector4d::setComponent<2>(const hkSimdDouble64 &val) {
    m_quad.zw = _mm_move_sd(m_quad.zw, val.m_real);
}

template <>
__forceinline void hkVector4d::setComponent<3>(const hkSimdDouble64 &val) {
    m_quad.zw = _mm_move_sd(val.m_real, m_quad.zw);
}

__forceinline void hkVector4d::setComponent(const int i, const hkSimdDouble64 &val) {
    switch (i) {
    case 3:
        setComponent<3>(val);
        break;
    case 2:
        setComponent<2>(val);
        break;
    case 1:
        setComponent<1>(val);
        break;
    default:
        setComponent<0>(val);
        break;
    }
}

template <>
__forceinline unsigned int hkVector4d::isOk<1>() const {
    if (_mm_movemask_pd(_mm_cmpord_pd(m_quad.xy, m_quad.xy)) & 1) {
        return 1;
    }
    return 0;
}

template <>
__forceinline unsigned int hkVector4d::isOk<2>() const {
    if (_mm_movemask_pd(_mm_cmpord_pd(m_quad.xy, m_quad.xy)) == 3) {
        return 1;
    }
    return 0;
}

template <>
__forceinline unsigned int hkVector4d::isOk<3>() const {
    if (_mm_movemask_pd(_mm_cmpord_pd(m_quad.xy, m_quad.xy)) == 3 && (_mm_movemask_pd(_mm_cmpord_pd(m_quad.zw, m_quad.zw)) & 1)) {
        return 1;
    }
    return 0;
}

template <>
__forceinline unsigned int hkVector4d::isOk<4>() const {
    if (_mm_movemask_pd(_mm_cmpord_pd(m_quad.xy, m_quad.xy)) == 3 && _mm_movemask_pd(_mm_cmpord_pd(m_quad.zw, m_quad.zw)) == 3) {
        return 1;
    }
    return 0;
}

template <hkVectorPermutation::Permutation P>
__forceinline void hkVector4d::setPermutation(const hkVector4d &v) {
    using namespace hkVector4_AdvancedInterface;
    const __m128d xy = v.m_quad.xy;
    m_quad.xy = selectTwo<(P >> 12) & 3, (P >> 8) & 3>(((P >> 12) & 3) < 2 ? xy : v.m_quad.zw, ((P >> 8) & 3) < 2 ? xy : v.m_quad.zw);
    m_quad.zw = selectTwo<(P >> 4) & 3, P & 3>(((P >> 4) & 3) < 2 ? xy : v.m_quad.zw, (P & 3) < 2 ? xy : v.m_quad.zw);
}

__forceinline void hkVector4d::setFlipSign(const hkVector4d &v, const hkVector4dComparison &sSign) {
    const __m128d signXY = _mm_castsi128_pd(_mm_slli_epi64(_mm_srli_epi64(_mm_castpd_si128(sSign.m_mask.xy), 63), 63));
    const __m128d signZW = _mm_castsi128_pd(_mm_slli_epi64(_mm_srli_epi64(_mm_castpd_si128(sSign.m_mask.zw), 63), 63));
    m_quad.xy = _mm_xor_pd(v.m_quad.xy, signXY);
    m_quad.zw = _mm_xor_pd(v.m_quad.zw, signZW);
}

__forceinline void hkVector4d::setFlipSign(const hkVector4d &v, const hkVector4d &sSign) {
    const __m128d signXY = _mm_castsi128_pd(_mm_slli_epi64(_mm_srli_epi64(_mm_castpd_si128(sSign.m_quad.xy), 63), 63));
    const __m128d signZW = _mm_castsi128_pd(_mm_slli_epi64(_mm_srli_epi64(_mm_castpd_si128(sSign.m_quad.zw), 63), 63));
    m_quad.xy = _mm_xor_pd(v.m_quad.xy, signXY);
    m_quad.zw = _mm_xor_pd(v.m_quad.zw, signZW);
}

__forceinline void hkVector4d::setFlipSign(const hkVector4d &v, const hkSimdDouble64 &sSign) {
    const __m128d sign = _mm_castsi128_pd(_mm_slli_epi64(_mm_srli_epi64(_mm_castpd_si128(sSign.m_real), 63), 63));
    m_quad.xy = _mm_xor_pd(v.m_quad.xy, sign);
    m_quad.zw = _mm_xor_pd(v.m_quad.zw, sign);
}

template <hkMathAccuracyMode A, hkMathDivByZeroMode D>
__forceinline void hkVector4d::setReciprocal(const hkVector4d &a) {
    hkVector4_AdvancedInterface::unrolld_setReciprocal<A, D>::apply(m_quad, a);
}

__forceinline void hkVector4d::setReciprocal(const hkVector4d &a) {
    hkVector4_AdvancedInterface::unrolld_setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>::apply(m_quad, a);
}

template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
__forceinline void hkVector4d::setSqrt(const hkVector4d &a) {
    hkVector4_AdvancedInterface::unrolld_setSqrt<A, S>::apply(m_quad, a);
}

__forceinline void hkVector4d::setSqrt(const hkVector4d &a) {
    hkVector4_AdvancedInterface::unrolld_setSqrt<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>::apply(m_quad, a);
}

template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
__forceinline void hkVector4d::setSqrtInverse(const hkVector4d &a) {
    hkVector4_AdvancedInterface::unrolld_setSqrtInverse<A, S>::apply(m_quad, a);
}

__forceinline void hkVector4d::setSqrtInverse(const hkVector4d &a) {
    hkVector4_AdvancedInterface::unrolld_setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>::apply(m_quad, a);
}

template <hkMathAccuracyMode A, hkMathDivByZeroMode D>
__forceinline void hkVector4d::setDiv(const hkVector4d &a, const hkVector4d &b) {
    hkVector4_AdvancedInterface::unrolld_setDiv<A, D>::apply(m_quad, a, b);
}

__forceinline void hkVector4d::setDiv(const hkVector4d &a, const hkVector4d &b) {
    hkVector4_AdvancedInterface::unrolld_setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>::apply(m_quad, a, b);
}

template <hkMathAccuracyMode A, hkMathDivByZeroMode D>
__forceinline void hkVector4d::div(const hkVector4d &a) {
    setDiv<A, D>(*this, a);
}

__forceinline void hkVector4d::div(const hkVector4d &a) {
    setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(*this, a);
}

template <int N, hkMathIoMode A>
__forceinline void hkVector4d::load(const float *p) {
    hkVector4_AdvancedInterface::unrolld_load<N, A>::apply(m_quad, p);
}

template <int N>
__forceinline void hkVector4d::load(const float *p) {
    hkVector4_AdvancedInterface::unrolld_load<N, HK_IO_SIMD_ALIGNED>::apply(m_quad, p);
}

template <int N, hkMathIoMode A>
__forceinline void hkVector4d::store(float *p) const {
    hkVector4_AdvancedInterface::unrolld_store<N, A>::apply(m_quad, p);
}

template <int N>
__forceinline void hkVector4d::store(float *p) const {
    hkVector4_AdvancedInterface::unrolld_store<N, HK_IO_SIMD_ALIGNED>::apply(m_quad, p);
}

template <int N, hkMathIoMode A>
__forceinline void hkVector4d::load(const double *p) {
    hkVector4_AdvancedInterface::unrolld_load_D<N, A>::apply(m_quad, p);
}

template <int N>
__forceinline void hkVector4d::load(const double *p) {
    hkVector4_AdvancedInterface::unrolld_load_D<N, HK_IO_SIMD_ALIGNED>::apply(m_quad, p);
}

template <int N, hkMathIoMode A>
__forceinline void hkVector4d::store(double *p) const {
    hkVector4_AdvancedInterface::unrolld_store_D<N, A>::apply(m_quad, p);
}

template <int N>
__forceinline void hkVector4d::store(double *p) const {
    hkVector4_AdvancedInterface::unrolld_store_D<N, HK_IO_SIMD_ALIGNED>::apply(m_quad, p);
}
