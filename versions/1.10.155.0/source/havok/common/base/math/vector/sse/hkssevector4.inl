#pragma once

// The columns of a 3x3 matrix become its rows.
#define HK_TRANSPOSE3f(c0, c1, c2)                                                   \
    {                                                                                \
        const __m128 _tmp = _mm_unpacklo_ps((c0).m_quad, (c1).m_quad);               \
        const __m128 _ctmp = _mm_unpackhi_ps((c0).m_quad, (c1).m_quad);              \
        (c0).m_quad = _mm_movelh_ps(_tmp, (c2).m_quad);                              \
        (c1).m_quad = _mm_shuffle_ps(_mm_movehl_ps((c0).m_quad, _tmp), (c2).m_quad, _MM_SHUFFLE(3, 1, 1, 0)); \
        (c2).m_quad = _mm_shuffle_ps(_ctmp, (c2).m_quad, _MM_SHUFFLE(3, 2, 1, 0));   \
    }

#define HK_TRANSPOSE4f(c0, c1, c2, c3) _MM_TRANSPOSE4_PS((c0).m_quad, (c1).m_quad, (c2).m_quad, (c3).m_quad)

namespace hkVector4_AdvancedInterface {

// All components get the result for the first N.
template <int N>
__forceinline __m128 horizontalAdd(const __m128 &v);

template <>
__forceinline __m128 horizontalAdd<1>(const __m128 &v) {
    return _mm_shuffle_ps(v, v, 0);
}

template <>
__forceinline __m128 horizontalAdd<2>(const __m128 &v) {
    return _mm_add_ps(_mm_shuffle_ps(v, v, 0x55), _mm_shuffle_ps(v, v, 0));
}

template <>
__forceinline __m128 horizontalAdd<3>(const __m128 &v) {
    const __m128 xy = _mm_add_ps(_mm_shuffle_ps(v, v, 0x55), _mm_shuffle_ps(v, v, 0));
    return _mm_add_ps(xy, _mm_shuffle_ps(v, v, 0xaa));
}

template <>
__forceinline __m128 horizontalAdd<4>(const __m128 &v) {
    const __m128 pairs = _mm_add_ps(_mm_shuffle_ps(v, v, 0x4e), v);
    return _mm_add_ps(_mm_shuffle_ps(pairs, pairs, 0xb1), pairs);
}

// All components get the result for the first N.
template <int N>
__forceinline __m128 horizontalMul(const __m128 &v);

template <>
__forceinline __m128 horizontalMul<1>(const __m128 &v) {
    return _mm_shuffle_ps(v, v, 0);
}

template <>
__forceinline __m128 horizontalMul<2>(const __m128 &v) {
    return _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), _mm_shuffle_ps(v, v, 0));
}

template <>
__forceinline __m128 horizontalMul<3>(const __m128 &v) {
    const __m128 xy = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), _mm_shuffle_ps(v, v, 0));
    return _mm_mul_ps(xy, _mm_shuffle_ps(v, v, 0xaa));
}

template <>
__forceinline __m128 horizontalMul<4>(const __m128 &v) {
    const __m128 pairs = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x4e), v);
    return _mm_mul_ps(_mm_shuffle_ps(pairs, pairs, 0xb1), pairs);
}

// All components get the result for the first N.
template <int N>
__forceinline __m128 horizontalMin(const __m128 &v);

template <>
__forceinline __m128 horizontalMin<1>(const __m128 &v) {
    return _mm_shuffle_ps(v, v, 0);
}

template <>
__forceinline __m128 horizontalMin<2>(const __m128 &v) {
    return _mm_min_ps(_mm_shuffle_ps(v, v, 0x55), _mm_shuffle_ps(v, v, 0));
}

template <>
__forceinline __m128 horizontalMin<3>(const __m128 &v) {
    const __m128 xy = _mm_min_ps(_mm_shuffle_ps(v, v, 0x55), _mm_shuffle_ps(v, v, 0));
    return _mm_min_ps(_mm_shuffle_ps(v, v, 0xaa), xy);
}

template <>
__forceinline __m128 horizontalMin<4>(const __m128 &v) {
    const __m128 pairs = _mm_min_ps(_mm_shuffle_ps(v, v, 0x4e), v);
    const __m128 all = _mm_min_ps(pairs, _mm_shuffle_ps(pairs, pairs, 0xb1));
    return _mm_shuffle_ps(all, all, 0);
}

// All components get the result for the first N.
template <int N>
__forceinline __m128 horizontalMax(const __m128 &v);

template <>
__forceinline __m128 horizontalMax<1>(const __m128 &v) {
    return _mm_shuffle_ps(v, v, 0);
}

template <>
__forceinline __m128 horizontalMax<2>(const __m128 &v) {
    return _mm_max_ps(_mm_shuffle_ps(v, v, 0x55), _mm_shuffle_ps(v, v, 0));
}

template <>
__forceinline __m128 horizontalMax<3>(const __m128 &v) {
    const __m128 xy = _mm_max_ps(_mm_shuffle_ps(v, v, 0x55), _mm_shuffle_ps(v, v, 0));
    return _mm_max_ps(_mm_shuffle_ps(v, v, 0xaa), xy);
}

template <>
__forceinline __m128 horizontalMax<4>(const __m128 &v) {
    const __m128 pairs = _mm_max_ps(_mm_shuffle_ps(v, v, 0x4e), v);
    const __m128 all = _mm_max_ps(pairs, _mm_shuffle_ps(pairs, pairs, 0xb1));
    return _mm_shuffle_ps(all, all, 0);
}

__forceinline __m128 horizontalOr(const __m128 &v) {
    const __m128 pairs = _mm_or_ps(_mm_shuffle_ps(v, v, 0x4e), v);
    return _mm_or_ps(_mm_shuffle_ps(pairs, pairs, 0xb1), pairs);
}

// Debug builds keep the division away from the zeros that isZero marks.
template <hkMathAccuracyMode A>
__forceinline void avoidDivideByZeroInDebug(const __m128 &isZero, __m128 &v) {
}

template <hkMathAccuracyMode A, hkMathDivByZeroMode D>
struct unrollf_setReciprocal;

template <hkMathAccuracyMode A>
struct unrollf_setReciprocal<A, HK_DIV_IGNORE> {
    static __forceinline void apply(__m128 &self, const hkVector4f &a) {
        switch (A) {
        case HK_ACC_FULL:
            self = _mm_div_ps(g_vectorfConstants[HK_QUADREAL_1], a.m_quad);
            break;
        case HK_ACC_23_BIT:
            self = hkMath::quadReciprocal(a.m_quad);
            break;
        default:
            self = _mm_rcp_ps(a.m_quad);
            break;
        }
    }
};

template <hkMathAccuracyMode A>
struct unrollf_setReciprocal<A, HK_DIV_SET_ZERO> {
    static __forceinline void apply(__m128 &self, const hkVector4f &a) {
        const __m128 equalsZero = _mm_cmpeq_ps(a.m_quad, _mm_setzero_ps());
        hkVector4f safeA = a;
        avoidDivideByZeroInDebug<A>(equalsZero, safeA.m_quad);
        __m128 e;
        unrollf_setReciprocal<A, HK_DIV_IGNORE>::apply(e, safeA);
        self = _mm_andnot_ps(equalsZero, e);
    }
};

template <hkMathAccuracyMode A>
struct unrollf_setReciprocal<A, HK_DIV_SET_HIGH> {
    static __forceinline void apply(__m128 &self, const hkVector4f &a) {
        const __m128 equalsZero = _mm_cmpeq_ps(a.m_quad, _mm_setzero_ps());
        hkVector4f safeA = a;
        avoidDivideByZeroInDebug<A>(equalsZero, safeA.m_quad);
        __m128 e;
        unrollf_setReciprocal<A, HK_DIV_IGNORE>::apply(e, safeA);
        const __m128 sign = _mm_castsi128_ps(_mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(a.m_quad), 31), 31));
        const __m128 huge = _mm_xor_ps(_mm_set_ps1(1.8446726e+19f), sign);
        self = _mm_or_ps(_mm_and_ps(huge, equalsZero), _mm_andnot_ps(equalsZero, e));
    }
};

template <hkMathAccuracyMode A>
struct unrollf_setReciprocal<A, HK_DIV_SET_MAX> {
    static __forceinline void apply(__m128 &self, const hkVector4f &a) {
        const __m128 equalsZero = _mm_cmpeq_ps(a.m_quad, _mm_setzero_ps());
        hkVector4f aNonZero;
        aNonZero.m_quad = a.m_quad;
        avoidDivideByZeroInDebug<A>(equalsZero, aNonZero.m_quad);
        __m128 e;
        unrollf_setReciprocal<A, HK_DIV_IGNORE>::apply(e, aNonZero);
        const __m128 sign = _mm_castsi128_ps(_mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(a.m_quad), 31), 31));
        const __m128 huge = _mm_xor_ps(_mm_set_ps1(3.40282e+38f), sign);
        self = _mm_or_ps(_mm_and_ps(huge, equalsZero), _mm_andnot_ps(equalsZero, e));
    }
};

// What is nearly 1 becomes 1.
template <hkMathAccuracyMode A>
struct unrollf_setReciprocal<A, HK_DIV_SET_ZERO_AND_ONE> {
    static __forceinline void apply(__m128 &self, const hkVector4f &a) {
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
    static __forceinline void apply(__m128 &self, const hkVector4f &a, const hkVector4f &b) {
        switch (A) {
        case HK_ACC_FULL:
            self = _mm_div_ps(a.m_quad, b.m_quad);
            break;
        case HK_ACC_23_BIT:
            self = _mm_mul_ps(a.m_quad, hkMath::quadReciprocal(b.m_quad));
            break;
        default:
            self = _mm_mul_ps(a.m_quad, _mm_rcp_ps(b.m_quad));
            break;
        }
    }
};

template <hkMathAccuracyMode A>
struct unrollf_setDiv<A, HK_DIV_SET_ZERO> {
    static __forceinline void apply(__m128 &self, const hkVector4f &a, const hkVector4f &b) {
        const __m128 equalsZero = _mm_cmpeq_ps(b.m_quad, _mm_setzero_ps());
        hkVector4f safeB = b;
        avoidDivideByZeroInDebug<A>(equalsZero, safeB.m_quad);
        __m128 e;
        unrollf_setDiv<A, HK_DIV_IGNORE>::apply(e, a, safeB);
        self = _mm_andnot_ps(equalsZero, e);
    }
};

template <hkMathAccuracyMode A>
struct unrollf_setDiv<A, HK_DIV_SET_HIGH> {
    static __forceinline void apply(__m128 &self, const hkVector4f &a, const hkVector4f &b) {
        const __m128 equalsZero = _mm_cmpeq_ps(b.m_quad, _mm_setzero_ps());
        hkVector4f safeB = b;
        avoidDivideByZeroInDebug<A>(equalsZero, safeB.m_quad);
        __m128 e;
        unrollf_setDiv<A, HK_DIV_IGNORE>::apply(e, a, safeB);
        const __m128 sign = _mm_castsi128_ps(_mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(a.m_quad), 31), 31));
        const __m128 huge = _mm_xor_ps(_mm_set_ps1(1.8446726e+19f), sign);
        self = _mm_or_ps(_mm_and_ps(huge, equalsZero), _mm_andnot_ps(equalsZero, e));
    }
};

template <hkMathAccuracyMode A>
struct unrollf_setDiv<A, HK_DIV_SET_MAX> {
    static __forceinline void apply(__m128 &self, const hkVector4f &a, const hkVector4f &b) {
        const __m128 equalsZero = _mm_cmpeq_ps(b.m_quad, _mm_setzero_ps());
        hkVector4f safeB = b;
        avoidDivideByZeroInDebug<A>(equalsZero, safeB.m_quad);
        __m128 e;
        unrollf_setDiv<A, HK_DIV_IGNORE>::apply(e, a, safeB);
        const __m128 sign = _mm_castsi128_ps(_mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(a.m_quad), 31), 31));
        const __m128 huge = _mm_xor_ps(_mm_set_ps1(3.40282e+38f), sign);
        self = _mm_or_ps(_mm_and_ps(huge, equalsZero), _mm_andnot_ps(equalsZero, e));
    }
};

template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
struct unrollf_setSqrt;

template <hkMathAccuracyMode A>
struct unrollf_setSqrt<A, HK_SQRT_IGNORE> {
    static __forceinline void apply(__m128 &self, const hkVector4f &a) {
        switch (A) {
        case HK_ACC_FULL:
            self = _mm_sqrt_ps(a.m_quad);
            break;
        case HK_ACC_23_BIT:
            self = _mm_mul_ps(a.m_quad, hkMath::quadReciprocalSquareRoot(a.m_quad));
            break;
        default:
            self = _mm_mul_ps(a.m_quad, _mm_rsqrt_ps(a.m_quad));
            break;
        }
    }
};

template <hkMathAccuracyMode A>
struct unrollf_setSqrt<A, HK_SQRT_SET_ZERO> {
    static __forceinline void apply(__m128 &self, const hkVector4f &a) {
        const __m128 equalsZero = _mm_cmple_ps(a.m_quad, _mm_setzero_ps());
        __m128 e;
        unrollf_setSqrt<A, HK_SQRT_IGNORE>::apply(e, a);
        self = _mm_andnot_ps(equalsZero, e);
    }
};

template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
struct unrollf_setSqrtInverse;

template <hkMathAccuracyMode A>
struct unrollf_setSqrtInverse<A, HK_SQRT_IGNORE> {
    static __forceinline void apply(__m128 &self, const hkVector4f &a) {
        switch (A) {
        case HK_ACC_FULL:
            self = _mm_div_ps(g_vectorfConstants[HK_QUADREAL_1], _mm_sqrt_ps(a.m_quad));
            break;
        case HK_ACC_23_BIT:
            self = hkMath::quadReciprocalSquareRoot(a.m_quad);
            break;
        default:
            self = _mm_rsqrt_ps(a.m_quad);
            break;
        }
    }
};

template <hkMathAccuracyMode A>
struct unrollf_setSqrtInverse<A, HK_SQRT_SET_ZERO> {
    static __forceinline void apply(__m128 &self, const hkVector4f &a) {
        const __m128 equalsZero = _mm_cmple_ps(a.m_quad, _mm_setzero_ps());
        hkVector4f safe = a;
        avoidDivideByZeroInDebug<A>(equalsZero, safe.m_quad);
        __m128 e;
        unrollf_setSqrtInverse<A, HK_SQRT_IGNORE>::apply(e, safe);
        self = _mm_andnot_ps(equalsZero, e);
    }
};

// N numbers, the components behind them are undefined.
template <int N, hkMathIoMode A>
struct unrollf_load {
    static __forceinline void apply(__m128 &self, const float *__restrict p) {
        if (N == 1) {
            self = _mm_load_ss(p);
        } else if (N == 2) {
            self = _mm_castpd_ps(_mm_load_sd(reinterpret_cast<const double *>(p)));
        } else if (N == 3) {
            self = _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd(reinterpret_cast<const double *>(p))), _mm_load_ss(p + 2));
        } else if (A < HK_IO_SIMD_ALIGNED) {
            self = _mm_loadu_ps(p);
        } else {
            self = _mm_load_ps(p);
        }
    }
};

template <int N, hkMathIoMode A>
struct unrollf_store {
    static __forceinline void apply(const __m128 &self, float *__restrict p) {
        if (N == 1) {
            _mm_store_ss(p, self);
        } else if (N == 2) {
            _mm_store_sd(reinterpret_cast<double *>(p), _mm_castps_pd(self));
        } else if (N == 3) {
            _mm_store_sd(reinterpret_cast<double *>(p), _mm_castps_pd(self));
            _mm_store_ss(p + 2, _mm_movehl_ps(self, self));
        } else if (A < HK_IO_SIMD_ALIGNED) {
            _mm_storeu_ps(p, self);
        } else {
            _mm_store_ps(p, self);
        }
    }
};

template <int N, hkMathIoMode A>
struct unrollf_load_D {
    static __forceinline void apply(__m128 &self, const double *__restrict p) {
        if (N == 1) {
            self = _mm_cvtpd_ps(_mm_load_sd(p));
            return;
        }
        const __m128 xy = _mm_cvtpd_ps(A < HK_IO_SIMD_ALIGNED ? _mm_loadu_pd(p) : _mm_load_pd(p));
        if (N == 2) {
            self = xy;
        } else if (N == 3) {
            self = _mm_movelh_ps(xy, _mm_cvtpd_ps(_mm_load_sd(p + 2)));
        } else {
            self = _mm_movelh_ps(xy, _mm_cvtpd_ps(A < HK_IO_SIMD_ALIGNED ? _mm_loadu_pd(p + 2) : _mm_load_pd(p + 2)));
        }
    }
};

template <int N, hkMathIoMode A>
struct unrollf_store_D {
    static __forceinline void apply(const __m128 &self, double *__restrict p) {
        const __m128d xy = _mm_cvtps_pd(self);
        const __m128d zw = _mm_cvtps_pd(_mm_movehl_ps(self, self));
        if (N == 1) {
            _mm_store_sd(p, xy);
        } else if (A < HK_IO_SIMD_ALIGNED) {
            _mm_storeu_pd(p, xy);
            if (N == 4) {
                _mm_storeu_pd(p + 2, zw);
            }
        } else {
            _mm_store_pd(p, xy);
            if (N == 4) {
                _mm_store_pd(p + 2, zw);
            }
        }
        if (N == 3) {
            _mm_store_sd(p + 2, zw);
        }
    }
};

template <int N, hkMathIoMode A>
struct unrollf_loadH;

template <hkMathIoMode A>
struct unrollf_loadH<1, A> {
    static __forceinline void apply(__m128 &self, const hkHalf *__restrict p) {
        self = _mm_castsi128_ps(_mm_cvtsi32_si128(p->getStorage() << 16));
    }
};

template <hkMathIoMode A>
struct unrollf_loadH<2, A> {
    static __forceinline void apply(__m128 &self, const hkHalf *__restrict p) {
        const __m128i h = _mm_castps_si128(_mm_load_ss(reinterpret_cast<const float *>(p)));
        self = _mm_castsi128_ps(_mm_unpacklo_epi16(_mm_setzero_si128(), h));
    }
};

template <hkMathIoMode A>
struct unrollf_loadH<3, A> {
    static __forceinline void apply(__m128 &self, const hkHalf *__restrict p) {
        __m128 xy;
        __m128 z;
        unrollf_loadH<2, A>::apply(xy, p);
        unrollf_loadH<1, A>::apply(z, p + 2);
        self = _mm_movelh_ps(xy, z);
    }
};

template <hkMathIoMode A>
struct unrollf_loadH<4, A> {
    static __forceinline void apply(__m128 &self, const hkHalf *__restrict p) {
        const __m128i h = _mm_castpd_si128(_mm_load_sd(reinterpret_cast<const double *>(p)));
        self = _mm_castsi128_ps(_mm_unpacklo_epi16(_mm_setzero_si128(), h));
    }
};

template <int N, hkMathIoMode A, hkMathRoundingMode R>
struct unrollf_storeH;

template <hkMathIoMode A>
struct unrollf_storeH<3, A, HK_ROUND_DEFAULT> {
    static __forceinline void apply(const __m128 &self, hkHalf *__restrict p) {
        const __m128i s = _mm_srai_epi32(_mm_castps_si128(self), 16);
        union {
            double d;
            short h[4];
        } u;
        _mm_store_sd(&u.d, _mm_castsi128_pd(_mm_packs_epi32(s, s)));
        p[0].setStorage(u.h[0]);
        p[1].setStorage(u.h[1]);
        p[2].setStorage(u.h[2]);
    }
};

template <hkMathIoMode A>
struct unrollf_storeH<4, A, HK_ROUND_DEFAULT> {
    static __forceinline void apply(const __m128 &self, hkHalf *__restrict p) {
        const __m128i s = _mm_srai_epi32(_mm_castps_si128(self), 16);
        _mm_store_sd(reinterpret_cast<double *>(p), _mm_castsi128_pd(_mm_packs_epi32(s, s)));
    }
};

// Half of the last bit that stays is added before the rest is cut off.
template <hkMathIoMode A>
struct unrollf_storeH<4, A, HK_ROUND_NEAREST> {
    static __forceinline void apply(const __m128 &self, hkHalf *__restrict p) {
        const __m128 rounded = _mm_mul_ps(g_vectorfConstants[HK_QUADREAL_PACK_HALF], self);
        const __m128i s = _mm_srai_epi32(_mm_castps_si128(rounded), 16);
        _mm_store_sd(reinterpret_cast<double *>(p), _mm_castsi128_pd(_mm_packs_epi32(s, s)));
    }
};

}  // namespace hkVector4_AdvancedInterface

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
__forceinline hkVector4f::hkVector4f(float a, float b, float c, float d) {
    m_quad = _mm_setr_ps(a, b, c, d);
}

__forceinline hkVector4f::hkVector4f(const __m128 &q) {
    m_quad = q;
}

__forceinline hkVector4f::hkVector4f(const hkVector4f &v) {
    m_quad = v.m_quad;
}
#endif

__forceinline void hkVector4f::set(float a, float b, float c, float d) {
    m_quad = _mm_setr_ps(a, b, c, d);
}

__forceinline void hkVector4f::set(const hkSimdFloat32 &a, const hkSimdFloat32 &b, const hkSimdFloat32 &c, const hkSimdFloat32 &d) {
    m_quad = _mm_movelh_ps(_mm_unpacklo_ps(a.m_real, b.m_real), _mm_unpacklo_ps(c.m_real, d.m_real));
}

__forceinline void hkVector4f::setAll(const float &a) {
    m_quad = _mm_load_ps1(&a);
}

__forceinline void hkVector4f::setAll(const hkSimdFloat32 &a) {
    m_quad = a.m_real;
}

__forceinline void hkVector4f::setZero() {
    m_quad = _mm_setzero_ps();
}

template <int vectorConstant>
__forceinline void hkVector4f::setConstant() {
    m_quad = g_vectorfConstants[vectorConstant];
}

template <>
__forceinline void hkVector4f::setConstant<HK_QUADREAL_0>() {
    m_quad = _mm_setzero_ps();
}

template <>
__forceinline void hkVector4f::zeroComponent<0>() {
    m_quad = _mm_move_ss(m_quad, _mm_setzero_ps());
}

template <>
__forceinline void hkVector4f::zeroComponent<1>() {
    m_quad = _mm_shuffle_ps(_mm_unpacklo_ps(m_quad, _mm_setzero_ps()), m_quad, _MM_SHUFFLE(3, 2, 1, 0));
}

template <>
__forceinline void hkVector4f::zeroComponent<2>() {
    m_quad = _mm_shuffle_ps(m_quad, _mm_unpackhi_ps(m_quad, _mm_setzero_ps()), _MM_SHUFFLE(2, 3, 1, 0));
}

template <>
__forceinline void hkVector4f::zeroComponent<3>() {
    m_quad = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(m_quad), 4), 4));
}

__forceinline void hkVector4f::zeroComponent(const int i) {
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

__forceinline void hkVector4f::setAdd(const hkVector4f &a, const hkVector4f &b) {
    m_quad = _mm_add_ps(a.m_quad, b.m_quad);
}

__forceinline void hkVector4f::setAdd(const hkVector4f &a, const hkSimdFloat32 &b) {
    m_quad = _mm_add_ps(a.m_quad, b.m_real);
}

__forceinline void hkVector4f::setSub(const hkVector4f &a, const hkVector4f &b) {
    m_quad = _mm_sub_ps(a.m_quad, b.m_quad);
}

__forceinline void hkVector4f::setSub(const hkVector4f &a, const hkSimdFloat32 &b) {
    m_quad = _mm_sub_ps(a.m_quad, b.m_real);
}

__forceinline void hkVector4f::setMul(const hkVector4f &a, const hkVector4f &b) {
    m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
}

__forceinline void hkVector4f::setMul(const hkVector4f &a, const hkSimdFloat32 &b) {
    m_quad = _mm_mul_ps(a.m_quad, b.m_real);
}

__forceinline void hkVector4f::setSubMul(const hkVector4f &a, const hkVector4f &x, const hkSimdFloat32 &y) {
    m_quad = _mm_sub_ps(a.m_quad, _mm_mul_ps(x.m_quad, y.m_real));
}

__forceinline void hkVector4f::setSubMul(const hkVector4f &a, const hkVector4f &x, const hkVector4f &y) {
    m_quad = _mm_sub_ps(a.m_quad, _mm_mul_ps(x.m_quad, y.m_quad));
}

__forceinline void hkVector4f::setAddMul(const hkVector4f &a, const hkVector4f &x, const hkSimdFloat32 &y) {
    m_quad = _mm_add_ps(a.m_quad, _mm_mul_ps(x.m_quad, y.m_real));
}

__forceinline void hkVector4f::setAddMul(const hkVector4f &a, const hkVector4f &x, const hkVector4f &y) {
    m_quad = _mm_add_ps(a.m_quad, _mm_mul_ps(x.m_quad, y.m_quad));
}

__forceinline void hkVector4f::setCross(const hkVector4f &v0, const hkVector4f &v1) {
    const __m128 a = _mm_mul_ps(v0.m_quad, _mm_shuffle_ps(v1.m_quad, v1.m_quad, _MM_SHUFFLE(3, 0, 2, 1)));
    const __m128 b = _mm_mul_ps(v1.m_quad, _mm_shuffle_ps(v0.m_quad, v0.m_quad, _MM_SHUFFLE(3, 0, 2, 1)));
    const __m128 d = _mm_sub_ps(a, b);
    m_quad = _mm_shuffle_ps(d, d, _MM_SHUFFLE(3, 0, 2, 1));
}

__forceinline const hkVector4fComparison hkVector4f::equal(const hkVector4f &a) const {
    return hkVector4fComparison::convert(_mm_cmpeq_ps(a.m_quad, m_quad));
}

__forceinline const hkVector4fComparison hkVector4f::notEqual(const hkVector4f &a) const {
    return hkVector4fComparison::convert(_mm_cmpneq_ps(a.m_quad, m_quad));
}

__forceinline const hkVector4fComparison hkVector4f::less(const hkVector4f &a) const {
    return hkVector4fComparison::convert(_mm_cmplt_ps(m_quad, a.m_quad));
}

__forceinline const hkVector4fComparison hkVector4f::lessEqual(const hkVector4f &a) const {
    return hkVector4fComparison::convert(_mm_cmple_ps(m_quad, a.m_quad));
}

__forceinline const hkVector4fComparison hkVector4f::greater(const hkVector4f &a) const {
    return hkVector4fComparison::convert(_mm_cmpgt_ps(m_quad, a.m_quad));
}

__forceinline const hkVector4fComparison hkVector4f::greaterEqual(const hkVector4f &a) const {
    return hkVector4fComparison::convert(_mm_cmpge_ps(m_quad, a.m_quad));
}

__forceinline const hkVector4fComparison hkVector4f::equalZero() const {
    return hkVector4fComparison::convert(_mm_cmpeq_ps(m_quad, _mm_setzero_ps()));
}

__forceinline const hkVector4fComparison hkVector4f::notEqualZero() const {
    return hkVector4fComparison::convert(_mm_cmpneq_ps(m_quad, _mm_setzero_ps()));
}

__forceinline const hkVector4fComparison hkVector4f::lessZero() const {
    return hkVector4fComparison::convert(_mm_cmplt_ps(m_quad, _mm_setzero_ps()));
}

__forceinline const hkVector4fComparison hkVector4f::lessEqualZero() const {
    return hkVector4fComparison::convert(_mm_cmple_ps(m_quad, _mm_setzero_ps()));
}

__forceinline const hkVector4fComparison hkVector4f::greaterZero() const {
    return hkVector4fComparison::convert(_mm_cmpgt_ps(m_quad, _mm_setzero_ps()));
}

__forceinline const hkVector4fComparison hkVector4f::greaterEqualZero() const {
    return hkVector4fComparison::convert(_mm_cmpge_ps(m_quad, _mm_setzero_ps()));
}

__forceinline const hkVector4fComparison hkVector4f::signBitSet() const {
    return hkVector4fComparison::convert(_mm_castsi128_ps(_mm_srai_epi32(_mm_castps_si128(m_quad), 31)));
}

__forceinline const hkVector4fComparison hkVector4f::signBitClear() const {
    return hkVector4fComparison::convert(_mm_castsi128_ps(_mm_cmpeq_epi32(_mm_srai_epi32(_mm_castps_si128(m_quad), 31), _mm_setzero_si128())));
}

__forceinline void hkVector4f::setSelect(const hkVector4fComparison &comp, const hkVector4f &trueValue, const hkVector4f &falseValue) {
    m_quad = _mm_or_ps(_mm_and_ps(comp.m_mask, trueValue.m_quad), _mm_andnot_ps(comp.m_mask, falseValue.m_quad));
}

__forceinline void hkVector4f::zeroIfFalse(const hkVector4fComparison &comp) {
    m_quad = _mm_and_ps(comp.m_mask, m_quad);
}

__forceinline void hkVector4f::zeroIfTrue(const hkVector4fComparison &comp) {
    m_quad = _mm_andnot_ps(comp.m_mask, m_quad);
}

template <int M>
__forceinline void hkVector4f::setSelect(const hkVector4f &trueValue, const hkVector4f &falseValue) {
    hkVector4fComparison comp;
    comp.set<M>();
    setSelect(comp, trueValue, falseValue);
}

template <>
__forceinline void hkVector4f::setSelect<1>(const hkVector4f &trueValue, const hkVector4f &falseValue) {
    m_quad = _mm_move_ss(falseValue.m_quad, trueValue.m_quad);
}

template <>
__forceinline void hkVector4f::setSelect<3>(const hkVector4f &trueValue, const hkVector4f &falseValue) {
    m_quad = _mm_shuffle_ps(trueValue.m_quad, falseValue.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
}

template <>
__forceinline void hkVector4f::setSelect<7>(const hkVector4f &trueValue, const hkVector4f &falseValue) {
    m_quad = _mm_shuffle_ps(trueValue.m_quad, _mm_unpackhi_ps(trueValue.m_quad, falseValue.m_quad), _MM_SHUFFLE(3, 0, 1, 0));
}

template <>
__forceinline void hkVector4f::setSelect<12>(const hkVector4f &trueValue, const hkVector4f &falseValue) {
    m_quad = _mm_shuffle_ps(falseValue.m_quad, trueValue.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
}

template <>
__forceinline void hkVector4f::setSelect<0>(const hkVector4f &trueValue, const hkVector4f &falseValue) {
    m_quad = falseValue.m_quad;
}

template <>
__forceinline void hkVector4f::setSelect<15>(const hkVector4f &trueValue, const hkVector4f &falseValue) {
    m_quad = trueValue.m_quad;
}

__forceinline void hkVector4f::setAbs(const hkVector4f &v) {
    m_quad = hkMath::quadFabs(v.m_quad);
}

__forceinline void hkVector4f::setMin(const hkVector4f &a, const hkVector4f &b) {
    m_quad = _mm_min_ps(a.m_quad, b.m_quad);
}

__forceinline void hkVector4f::setMax(const hkVector4f &a, const hkVector4f &b) {
    m_quad = _mm_max_ps(a.m_quad, b.m_quad);
}

template <int N>
__forceinline const hkSimdFloat32 hkVector4f::dot(const hkVector4f &a) const {
    return hkSimdFloat32::convert(hkVector4_AdvancedInterface::horizontalAdd<N>(_mm_mul_ps(a.m_quad, m_quad)));
}

__forceinline const hkSimdFloat32 hkVector4f::dot4xyz1(const hkVector4f &a) const {
    const __m128 m = _mm_mul_ps(a.m_quad, m_quad);
    return hkSimdFloat32::convert(hkVector4_AdvancedInterface::horizontalAdd<4>(_mm_shuffle_ps(m, _mm_unpackhi_ps(m, m_quad), _MM_SHUFFLE(3, 0, 1, 0))));
}

template <int N>
__forceinline const hkSimdFloat32 hkVector4f::horizontalAdd() const {
    return hkSimdFloat32::convert(hkVector4_AdvancedInterface::horizontalAdd<N>(m_quad));
}

template <int N>
__forceinline const hkSimdFloat32 hkVector4f::horizontalMul() const {
    return hkSimdFloat32::convert(hkVector4_AdvancedInterface::horizontalMul<N>(m_quad));
}

template <int N>
__forceinline const hkSimdFloat32 hkVector4f::horizontalMax() const {
    return hkSimdFloat32::convert(hkVector4_AdvancedInterface::horizontalMax<N>(m_quad));
}

template <int N>
__forceinline const hkSimdFloat32 hkVector4f::horizontalMin() const {
    return hkSimdFloat32::convert(hkVector4_AdvancedInterface::horizontalMin<N>(m_quad));
}

__forceinline const float & hkVector4f::operator()(int a) const {
    return reinterpret_cast<const float *>(&m_quad)[a];
}

__forceinline float & hkVector4f::operator()(int a) {
    return reinterpret_cast<float *>(&m_quad)[a];
}

__forceinline void hkVector4f::setXYZ_W(const hkVector4f &xyz, const hkSimdFloat32 &w) {
    m_quad = _mm_shuffle_ps(xyz.m_quad, _mm_unpackhi_ps(xyz.m_quad, w.m_real), _MM_SHUFFLE(3, 0, 1, 0));
}

__forceinline void hkVector4f::setW(const hkSimdFloat32 &w) {
    m_quad = _mm_shuffle_ps(m_quad, _mm_unpackhi_ps(m_quad, w.m_real), _MM_SHUFFLE(3, 0, 1, 0));
}

__forceinline void hkVector4f::setXYZ_W(const hkVector4f &xyz, const hkVector4f &w) {
    m_quad = _mm_shuffle_ps(xyz.m_quad, _mm_unpackhi_ps(xyz.m_quad, w.m_quad), _MM_SHUFFLE(3, 0, 1, 0));
}

__forceinline void hkVector4f::setW(const hkVector4f &w) {
    m_quad = _mm_shuffle_ps(m_quad, _mm_unpackhi_ps(m_quad, w.m_quad), _MM_SHUFFLE(3, 0, 1, 0));
}

__forceinline void hkVector4f::setXYZ(const hkVector4f &xyz) {
    m_quad = _mm_shuffle_ps(xyz.m_quad, _mm_unpackhi_ps(xyz.m_quad, m_quad), _MM_SHUFFLE(3, 0, 1, 0));
}

__forceinline void hkVector4f::setXYZ(const hkSimdFloat32 &xyz) {
    m_quad = _mm_shuffle_ps(xyz.m_real, _mm_unpackhi_ps(xyz.m_real, m_quad), _MM_SHUFFLE(3, 0, 1, 0));
}

__forceinline void hkVector4f::setXYZ(float xyz) {
    const __m128 a = _mm_set_ps1(xyz);
    m_quad = _mm_shuffle_ps(a, _mm_unpackhi_ps(a, m_quad), _MM_SHUFFLE(3, 0, 1, 0));
}

__forceinline void hkVector4f::addXYZ(const hkVector4f &xyz) {
    m_quad = _mm_add_ps(m_quad, xyz.m_quad);
}

__forceinline void hkVector4f::subXYZ(const hkVector4f &xyz) {
    m_quad = _mm_sub_ps(m_quad, xyz.m_quad);
}

__forceinline void hkVector4f::setXYZ_0(const hkVector4f &xyz) {
    m_quad = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(xyz.m_quad), 4), 4));
}

template <int I>
__forceinline const hkSimdFloat32 hkVector4f::getComponent() const {
    return hkSimdFloat32::convert(_mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(I, I, I, I)));
}

__forceinline const hkSimdFloat32 hkVector4f::getComponent(const int i) const {
    hkVector4fComparison cmp;
    cmp.set(hkVector4fComparison::getMaskForComponent(i));
    const __m128 selected = _mm_and_ps(m_quad, cmp.m_mask);
    const __m128 zwxy = _mm_shuffle_ps(selected, selected, _MM_SHUFFLE(1, 0, 3, 2));
    const __m128 selected2 = _mm_or_ps(selected, zwxy);
    const __m128 yxwz = _mm_shuffle_ps(selected2, selected2, _MM_SHUFFLE(2, 3, 0, 1));
    return hkSimdFloat32::convert(_mm_or_ps(selected2, yxwz));
}

template <>
__forceinline void hkVector4f::setComponent<0>(const hkSimdFloat32 &val) {
    m_quad = _mm_move_ss(m_quad, val.m_real);
}

template <>
__forceinline void hkVector4f::setComponent<1>(const hkSimdFloat32 &val) {
    m_quad = _mm_shuffle_ps(_mm_unpacklo_ps(m_quad, val.m_real), m_quad, _MM_SHUFFLE(3, 2, 1, 0));
}

template <>
__forceinline void hkVector4f::setComponent<2>(const hkSimdFloat32 &val) {
    m_quad = _mm_shuffle_ps(m_quad, _mm_unpackhi_ps(m_quad, val.m_real), _MM_SHUFFLE(2, 3, 1, 0));
}

template <>
__forceinline void hkVector4f::setComponent<3>(const hkSimdFloat32 &val) {
    m_quad = _mm_shuffle_ps(m_quad, _mm_unpackhi_ps(m_quad, val.m_real), _MM_SHUFFLE(3, 0, 1, 0));
}

__forceinline void hkVector4f::setComponent(const int i, const hkSimdFloat32 &val) {
    hkVector4fComparison mask;
    mask.set(hkVector4fComparison::getMaskForComponent(i));
    m_quad = _mm_or_ps(_mm_and_ps(mask.m_mask, val.m_real), _mm_andnot_ps(mask.m_mask, m_quad));
}

template <int N>
__forceinline unsigned int hkVector4f::isOk() const {
    return hkVector4fComparison::convert(_mm_cmpord_ps(m_quad, m_quad)).allAreSet<(1 << N) - 1>();
}

template <hkVectorPermutation::Permutation P>
__forceinline void hkVector4f::setPermutation(const hkVector4f &v) {
    m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(P & 3, (P >> 4) & 3, (P >> 8) & 3, (P >> 12) & 3));
}

template <>
__forceinline void hkVector4f::setPermutation<hkVectorPermutation::XXYY>(const hkVector4f &v) {
    m_quad = _mm_unpacklo_ps(v.m_quad, v.m_quad);
}

template <>
__forceinline void hkVector4f::setPermutation<hkVectorPermutation::XYXY>(const hkVector4f &v) {
    m_quad = _mm_movelh_ps(v.m_quad, v.m_quad);
}

template <>
__forceinline void hkVector4f::setPermutation<hkVectorPermutation::ZWZW>(const hkVector4f &v) {
    m_quad = _mm_movehl_ps(v.m_quad, v.m_quad);
}

__forceinline void hkVector4f::setFlipSign(const hkVector4f &v, const hkVector4fComparison &sSign) {
    const __m128 sign = _mm_castsi128_ps(_mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(sSign.m_mask), 31), 31));
    m_quad = _mm_xor_ps(v.m_quad, sign);
}

__forceinline void hkVector4f::setFlipSign(const hkVector4f &v, const hkVector4f &sSign) {
    const __m128 sign = _mm_castsi128_ps(_mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(sSign.m_quad), 31), 31));
    m_quad = _mm_xor_ps(v.m_quad, sign);
}

__forceinline void hkVector4f::setFlipSign(const hkVector4f &v, const hkSimdFloat32 &sSign) {
    const __m128 sign = _mm_castsi128_ps(_mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(sSign.m_real), 31), 31));
    m_quad = _mm_xor_ps(v.m_quad, sign);
}

template <>
__forceinline void hkVector4f::setNeg<1>(const hkVector4f &v) {
    const __m128i sign = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
    m_quad = _mm_xor_ps(v.m_quad, _mm_castsi128_ps(sign));
}

template <>
__forceinline void hkVector4f::setNeg<2>(const hkVector4f &v) {
    const __m128i sign = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
    m_quad = _mm_xor_ps(v.m_quad, _mm_castsi128_ps(_mm_shuffle_epi32(sign, _MM_SHUFFLE(1, 1, 0, 0))));
}

template <>
__forceinline void hkVector4f::setNeg<3>(const hkVector4f &v) {
    const __m128i sign = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
    m_quad = _mm_xor_ps(v.m_quad, _mm_castsi128_ps(_mm_shuffle_epi32(sign, _MM_SHUFFLE(1, 0, 0, 0))));
}

template <>
__forceinline void hkVector4f::setNeg<4>(const hkVector4f &v) {
    const __m128i sign = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
    m_quad = _mm_xor_ps(v.m_quad, _mm_castsi128_ps(_mm_shuffle_epi32(sign, _MM_SHUFFLE(0, 0, 0, 0))));
}

__forceinline void hkVector4f::reduceToHalfPrecision() {
    m_quad = _mm_and_ps(m_quad, _mm_castsi128_ps(_mm_set1_epi32(0xffff0000)));
}

__forceinline void hkVector4f::setClampedZeroOne(const hkVector4f &a) {
    const __m128 one = g_vectorfConstants[HK_QUADREAL_1];
    const __m128 isLess = _mm_cmplt_ps(a.m_quad, one);
    m_quad = _mm_max_ps(_mm_setzero_ps(), _mm_or_ps(_mm_and_ps(a.m_quad, isLess), _mm_andnot_ps(isLess, one)));
}

template <hkMathAccuracyMode A, hkMathDivByZeroMode D>
__forceinline void hkVector4f::setReciprocal(const hkVector4f &a) {
    hkVector4_AdvancedInterface::unrollf_setReciprocal<A, D>::apply(m_quad, a);
}

__forceinline void hkVector4f::setReciprocal(const hkVector4f &a) {
    hkVector4_AdvancedInterface::unrollf_setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>::apply(m_quad, a);
}

template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
__forceinline void hkVector4f::setSqrt(const hkVector4f &a) {
    hkVector4_AdvancedInterface::unrollf_setSqrt<A, S>::apply(m_quad, a);
}

__forceinline void hkVector4f::setSqrt(const hkVector4f &a) {
    hkVector4_AdvancedInterface::unrollf_setSqrt<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>::apply(m_quad, a);
}

template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
__forceinline void hkVector4f::setSqrtInverse(const hkVector4f &a) {
    hkVector4_AdvancedInterface::unrollf_setSqrtInverse<A, S>::apply(m_quad, a);
}

__forceinline void hkVector4f::setSqrtInverse(const hkVector4f &a) {
    hkVector4_AdvancedInterface::unrollf_setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>::apply(m_quad, a);
}

template <hkMathAccuracyMode A, hkMathDivByZeroMode D>
__forceinline void hkVector4f::setDiv(const hkVector4f &a, const hkVector4f &b) {
    hkVector4_AdvancedInterface::unrollf_setDiv<A, D>::apply(m_quad, a, b);
}

__forceinline void hkVector4f::setDiv(const hkVector4f &a, const hkVector4f &b) {
    hkVector4_AdvancedInterface::unrollf_setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>::apply(m_quad, a, b);
}

template <hkMathAccuracyMode A, hkMathDivByZeroMode D>
__forceinline void hkVector4f::div(const hkVector4f &a) {
    setDiv<A, D>(*this, a);
}

__forceinline void hkVector4f::div(const hkVector4f &a) {
    setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(*this, a);
}

template <int N, hkMathIoMode A>
__forceinline void hkVector4f::load(const float *p) {
    hkVector4_AdvancedInterface::unrollf_load<N, A>::apply(m_quad, p);
}

template <int N>
__forceinline void hkVector4f::load(const float *p) {
    hkVector4_AdvancedInterface::unrollf_load<N, HK_IO_SIMD_ALIGNED>::apply(m_quad, p);
}

template <int N, hkMathIoMode A>
__forceinline void hkVector4f::load(const double *p) {
    hkVector4_AdvancedInterface::unrollf_load_D<N, A>::apply(m_quad, p);
}

template <int N>
__forceinline void hkVector4f::load(const double *p) {
    hkVector4_AdvancedInterface::unrollf_load_D<N, HK_IO_SIMD_ALIGNED>::apply(m_quad, p);
}

template <int N, hkMathIoMode A>
__forceinline void hkVector4f::store(double *p) const {
    hkVector4_AdvancedInterface::unrollf_store_D<N, A>::apply(m_quad, p);
}

template <int N>
__forceinline void hkVector4f::store(double *p) const {
    hkVector4_AdvancedInterface::unrollf_store_D<N, HK_IO_SIMD_ALIGNED>::apply(m_quad, p);
}

template <int N, hkMathIoMode A>
__forceinline void hkVector4f::load(const hkHalf *p) {
    hkVector4_AdvancedInterface::unrollf_loadH<N, A>::apply(m_quad, p);
}

template <int N>
__forceinline void hkVector4f::load(const hkHalf *p) {
    hkVector4_AdvancedInterface::unrollf_loadH<N, HK_IO_SIMD_ALIGNED>::apply(m_quad, p);
}

template <int N, hkMathIoMode A>
__forceinline void hkVector4f::store(float *p) const {
    hkVector4_AdvancedInterface::unrollf_store<N, A>::apply(m_quad, p);
}

template <int N>
__forceinline void hkVector4f::store(float *p) const {
    hkVector4_AdvancedInterface::unrollf_store<N, HK_IO_SIMD_ALIGNED>::apply(m_quad, p);
}

template <int N, hkMathIoMode A>
__forceinline void hkVector4f::store(hkHalf *p) const {
    hkVector4_AdvancedInterface::unrollf_storeH<N, A, HK_ROUND_DEFAULT>::apply(m_quad, p);
}

template <int N>
__forceinline void hkVector4f::store(hkHalf *p) const {
    hkVector4_AdvancedInterface::unrollf_storeH<N, HK_IO_SIMD_ALIGNED, HK_ROUND_DEFAULT>::apply(m_quad, p);
}

template <int N, hkMathIoMode A, hkMathRoundingMode R>
__forceinline void hkVector4f::store(hkHalf *p) const {
    hkVector4_AdvancedInterface::unrollf_storeH<N, A, R>::apply(m_quad, p);
}
