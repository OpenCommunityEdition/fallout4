#pragma once
#include <emmintrin.h>

namespace hkMath {

extern const __declspec(align(16)) int hkSse_floatZero[4];
extern const __declspec(align(16)) int hkSse_floatHalf[4];
extern const __declspec(align(16)) int hkSse_floatOne[4];
extern const __declspec(align(16)) int hkSse_floatTwo[4];
extern const __declspec(align(16)) int hkSse_floatThree[4];
extern const __declspec(align(16)) int hkSse_signMask[4];
extern const __declspec(align(16)) int hkSse_intOne[4];
extern const __declspec(align(16)) int hkSse_fourOverPi[4];
extern const __declspec(align(16)) int hkSse_piOver2[4];
extern const __declspec(align(16)) int hkSse_pi[4];
extern const __declspec(align(16)) int hkSse_twoPi[4];
extern const __declspec(align(16)) int hkSse_DP1[4];
extern const __declspec(align(16)) int hkSse_DP2[4];
extern const __declspec(align(16)) int hkSse_DP3[4];
extern const __declspec(align(16)) int hkSse_sinCoeff0[4];
extern const __declspec(align(16)) int hkSse_sinCoeff1[4];
extern const __declspec(align(16)) int hkSse_sinCoeff2[4];
extern const __declspec(align(16)) int hkSse_cosCoeff0[4];
extern const __declspec(align(16)) int hkSse_cosCoeff1[4];
extern const __declspec(align(16)) int hkSse_cosCoeff2[4];
extern const __declspec(align(16)) __int64 hkSse_doubleOne[2];
extern const __declspec(align(16)) __int64 hkSse_doubleHalf[2];
extern const __declspec(align(16)) __int64 hkSse_D_signMask[2];
extern const __declspec(align(16)) __int64 hkSse_D_pi[2];
extern const __declspec(align(16)) __int64 hkSse_D_twoPi[2];
extern const __declspec(align(16)) __int64 hkSse_D_piOver2[2];
extern const __declspec(align(16)) __int64 hkSse_D_piOver4[2];
extern const __declspec(align(16)) __int64 hkSse_D_fourOverPi[2];
extern const __declspec(align(16)) __int64 hkSse_D_DP1[2];
extern const __declspec(align(16)) __int64 hkSse_D_DP2[2];
extern const __declspec(align(16)) __int64 hkSse_D_DP3[2];
extern const __declspec(align(16)) __int64 hkSse_D_sinCoeff0[2];
extern const __declspec(align(16)) __int64 hkSse_D_sinCoeff1[2];
extern const __declspec(align(16)) __int64 hkSse_D_sinCoeff2[2];
extern const __declspec(align(16)) __int64 hkSse_D_sinCoeff3[2];
extern const __declspec(align(16)) __int64 hkSse_D_sinCoeff4[2];
extern const __declspec(align(16)) __int64 hkSse_D_sinCoeff5[2];
extern const __declspec(align(16)) __int64 hkSse_D_cosCoeff0[2];
extern const __declspec(align(16)) __int64 hkSse_D_cosCoeff1[2];
extern const __declspec(align(16)) __int64 hkSse_D_cosCoeff2[2];
extern const __declspec(align(16)) __int64 hkSse_D_cosCoeff3[2];
extern const __declspec(align(16)) __int64 hkSse_D_cosCoeff4[2];
extern const __declspec(align(16)) __int64 hkSse_D_cosCoeff5[2];

#define HK_SSE_CONSTANT(NAME) (*reinterpret_cast<const __m128 *>(NAME))
#define HK_SSE_D_CONSTANT(NAME) (*reinterpret_cast<const __m128d *>(NAME))

// One step of Newton and Raphson behind the estimate of the processor.
static __forceinline __m128 quadReciprocal(const __m128 &r) {
    const __m128 rb = _mm_rcp_ps(r);
    const __m128 rbr = _mm_mul_ps(r, rb);
    const __m128 d = _mm_sub_ps(HK_SSE_CONSTANT(hkSse_floatTwo), rbr);
    return _mm_mul_ps(rb, d);
}

static __forceinline __m128 quadReciprocalSquareRoot(const __m128 &r) {
    const __m128 e = _mm_rsqrt_ps(r);
    const __m128 he = _mm_mul_ps(HK_SSE_CONSTANT(hkSse_floatHalf), e);
    const __m128 ree = _mm_mul_ps(_mm_mul_ps(r, e), e);
    return _mm_mul_ps(he, _mm_sub_ps(HK_SSE_CONSTANT(hkSse_floatThree), ree));
}

static __forceinline float sqrt(const float r) {
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_load_ss(&r)));
}

static __forceinline double sqrt(const double r) {
    return _mm_cvtsd_f64(_mm_sqrt_sd(_mm_setzero_pd(), _mm_load_sd(&r)));
}

static __forceinline float sqrtInverse(const float r) {
    return _mm_cvtss_f32(_mm_div_ss(HK_SSE_CONSTANT(hkSse_floatOne), _mm_sqrt_ss(_mm_load_ss(&r))));
}

static __forceinline double sqrtInverse(const double r) {
    return _mm_cvtsd_f64(_mm_div_sd(*reinterpret_cast<const __m128d *>(hkSse_doubleOne), _mm_sqrt_sd(_mm_setzero_pd(), _mm_load_sd(&r))));
}

static const __declspec(align(16)) float hkSse_atanCoeff0[4] = {2.86622578e-3f, 2.86622578e-3f, 2.86622578e-3f, 2.86622578e-3f};
static const __declspec(align(16)) float hkSse_atanCoeff1[4] = {-7.18684401e-3f, -7.18684401e-3f, -7.18684401e-3f, -7.18684401e-3f};
static const __declspec(align(16)) float hkSse_atanCoeff2[4] = {-3.83195186f, -3.83195186f, -3.83195186f, -3.83195186f};
static const __declspec(align(16)) float hkSse_atanCoeff3[4] = {5.50314808f, 5.50314808f, 5.50314808f, 5.50314808f};
static const __declspec(align(16)) float hkSse_atanCoeff4[4] = {-1.00488174f, -1.00488174f, -1.00488174f, -1.00488174f};
static const __declspec(align(16)) float hkSse_atanCoeff5[4] = {3.76840806f, 3.76840806f, 3.76840806f, 3.76840806f};
static const __declspec(align(16)) float hkSse_atanCoeff6[4] = {1.70417988f, 1.70417988f, 1.70417988f, 1.70417988f};
static const __declspec(align(16)) float hkSse_atanCoeff7[4] = {2.23650026f, 2.23650026f, 2.23650026f, 2.23650026f};

// The arc tangent of x, where |x| <= 1, plus offset.
static __forceinline __m128 quadAtanPolynomial(const __m128 &x, const __m128 &offset) {
    const __m128 sq = _mm_mul_ps(x, x);
    const __m128 p0 = _mm_add_ps(_mm_mul_ps(HK_SSE_CONSTANT(hkSse_atanCoeff0), sq), HK_SSE_CONSTANT(hkSse_atanCoeff1));
    const __m128 p1 = _mm_add_ps(_mm_mul_ps(_mm_add_ps(sq, HK_SSE_CONSTANT(hkSse_atanCoeff2)), sq), HK_SSE_CONSTANT(hkSse_atanCoeff3));
    const __m128 p2 = _mm_add_ps(_mm_mul_ps(_mm_add_ps(sq, HK_SSE_CONSTANT(hkSse_atanCoeff4)), sq), HK_SSE_CONSTANT(hkSse_atanCoeff5));
    const __m128 p3 = _mm_add_ps(_mm_mul_ps(_mm_add_ps(sq, HK_SSE_CONSTANT(hkSse_atanCoeff6)), sq), HK_SSE_CONSTANT(hkSse_atanCoeff7));
    const __m128 p = _mm_mul_ps(_mm_mul_ps(_mm_mul_ps(_mm_mul_ps(sq, x), p0), p3), _mm_mul_ps(p2, p1));
    return _mm_add_ps(p, _mm_add_ps(offset, x));
}

// For |x| > 1 it is pi / 2 minus the arc tangent of 1 / x.
static __forceinline __m128 quadAtan(const __m128 &x) {
    const __m128 signMask = HK_SSE_CONSTANT(hkSse_signMask);
    const __m128 isLarge = _mm_cmplt_ps(HK_SSE_CONSTANT(hkSse_floatOne), _mm_andnot_ps(signMask, x));
    const __m128 offset = _mm_and_ps(_mm_or_ps(_mm_and_ps(signMask, x), HK_SSE_CONSTANT(hkSse_piOver2)), isLarge);
    const __m128 minusInverse = _mm_xor_ps(quadReciprocal(x), signMask);
    return quadAtanPolynomial(_mm_or_ps(_mm_and_ps(minusInverse, isLarge), _mm_andnot_ps(isLarge, x)), offset);
}

static __forceinline __m128 quadAtan2(const __m128 &y, const __m128 &x) {
    const __m128 zero = _mm_setzero_ps();
    const __m128 signY = _mm_and_ps(y, HK_SSE_CONSTANT(hkSse_signMask));
    const __m128 yIsZero = _mm_cmpeq_ps(y, zero);
    const __m128 xIsZero = _mm_cmpeq_ps(zero, x);
    const __m128 atan = quadAtan(_mm_div_ps(y, x));
    // what the arc tangent of y / x lacks for a negative x, and the whole angle where x or y is 0
    const __m128 piOrZero = _mm_xor_ps(_mm_and_ps(_mm_cmplt_ps(x, zero), HK_SSE_CONSTANT(hkSse_pi)), signY);
    const __m128 halfPi = _mm_andnot_ps(yIsZero, _mm_xor_ps(HK_SSE_CONSTANT(hkSse_piOver2), signY));
    const __m128 base = _mm_or_ps(_mm_andnot_ps(xIsZero, piOrZero), _mm_and_ps(halfPi, xIsZero));
    return _mm_add_ps(base, _mm_andnot_ps(_mm_or_ps(yIsZero, xIsZero), atan));
}

static __forceinline void prefetch128(const void *p) {
    _mm_prefetch(static_cast<const char *>(p), _MM_HINT_NTA);
}

// The cache lines of SIZE bytes, four at most.
template <int SIZE>
static __forceinline void forcePrefetch(const void *p) {
    const char *q = static_cast<const char *>(p);
    _mm_prefetch(q, _MM_HINT_NTA);
    if (SIZE > 64) {
        _mm_prefetch(q + 64, _MM_HINT_NTA);
    }
    if (SIZE > 128) {
        _mm_prefetch(q + 128, _MM_HINT_NTA);
    }
    if (SIZE > 192) {
        _mm_prefetch(q + 192, _MM_HINT_NTA);
    }
}

// These do not round, they cut off.
static __forceinline int hkToIntFast(float r) {
    return _mm_cvttss_si32(_mm_load_ss(&r));
}

static __forceinline int hkFloatToInt(float r) {
    return _mm_cvttss_si32(_mm_load_ss(&r));
}

static __forceinline __m128 quadFabs(const __m128 &v) {
    return _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v), 1), 1));
}

static __forceinline __m128d twoFabs(const __m128d &v) {
    return _mm_castsi128_pd(_mm_srli_epi64(_mm_slli_epi64(_mm_castpd_si128(v), 1), 1));
}

static __forceinline float fabs(const float r) {
    return _mm_cvtss_f32(quadFabs(_mm_load_ss(&r)));
}

static __forceinline double fabs(const double r) {
    return _mm_cvtsd_f64(twoFabs(_mm_load_sd(&r)));
}

static __forceinline bool equal(float x, float y, float tolerance) {
    const __m128 d = quadFabs(_mm_sub_ss(_mm_load_ss(&x), _mm_load_ss(&y)));
    return _mm_ucomile_ss(d, _mm_load_ss(&tolerance)) != 0;
}

static __forceinline bool equal(float x, float y) {
    const __m128 d = quadFabs(_mm_sub_ss(_mm_load_ss(&x), _mm_load_ss(&y)));
    return _mm_ucomile_ss(d, _mm_set_ps1(1e-5f)) != 0;
}

template <class T1, class T2>
static __forceinline T1 max2(T1 x, T2 y) {
    return x > static_cast<T1>(y) ? x : static_cast<T1>(y);
}

template <>
__forceinline float max2(float x, float y) {
    return _mm_cvtss_f32(_mm_max_ss(_mm_load_ss(&x), _mm_load_ss(&y)));
}

template <class T1, class T2>
static __forceinline T1 min2(T1 x, T2 y) {
    return x < static_cast<T1>(y) ? x : static_cast<T1>(y);
}

template <>
__forceinline float min2(float x, float y) {
    return _mm_cvtss_f32(_mm_min_ss(_mm_load_ss(&x), _mm_load_ss(&y)));
}

template <class T1, class T2, class T3>
static __forceinline T1 clamp(T1 x, T2 mi, T3 ma) {
    return x < static_cast<T1>(mi) ? static_cast<T1>(mi) : (x > static_cast<T1>(ma) ? static_cast<T1>(ma) : x);
}

template <>
__forceinline float clamp(float x, float mi, float ma) {
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_load_ss(&x), _mm_load_ss(&mi)), _mm_load_ss(&ma)));
}

// Adding and subtracting 2^23 leaves the nearest integer. What is larger than that has no fraction.
static const __declspec(align(16)) float hkSse_twoTo23[4] = {8388608.0f, 8388608.0f, 8388608.0f, 8388608.0f};

static __forceinline __m128 quadFloor(const __m128 &v) {
    const __m128 twoTo23 = HK_SSE_CONSTANT(hkSse_twoTo23);
    const __m128 r = _mm_sub_ps(_mm_add_ps(_mm_add_ps(_mm_sub_ps(v, twoTo23), twoTo23), twoTo23), twoTo23);
    const __m128 largeMask = _mm_cmplt_ps(twoTo23, quadFabs(v));
    const __m128 g = _mm_cvtepi32_ps(_mm_castps_si128(_mm_cmplt_ps(v, r)));
    return _mm_or_ps(_mm_andnot_ps(largeMask, _mm_add_ps(r, g)), _mm_and_ps(v, largeMask));
}

static __forceinline float floor(const float r) {
    return _mm_cvtss_f32(quadFloor(_mm_load_ss(&r)));
}

static __forceinline float ceil(const float r) {
    return _mm_cvtss_f32(_mm_add_ps(quadFloor(_mm_load_ss(&r)), HK_SSE_CONSTANT(hkSse_floatOne)));
}

// The sine and cosine of x - j * pi / 4, each in the octants that it is for: the sine where swap is 0.
static __forceinline __m128 quadSinCosPolynomial(const __m128 &xIn, const __m128 &y, const __m128i &swap) {
    const __m128 xmm1 = _mm_mul_ps(y, HK_SSE_CONSTANT(hkSse_DP1));
    const __m128 xmm2 = _mm_mul_ps(y, HK_SSE_CONSTANT(hkSse_DP2));
    const __m128 xmm3 = _mm_mul_ps(y, HK_SSE_CONSTANT(hkSse_DP3));
    const __m128 x = _mm_add_ps(_mm_add_ps(_mm_add_ps(xmm1, xIn), xmm2), xmm3);
    const __m128 swapMask = _mm_castsi128_ps(_mm_cmpeq_epi32(swap, _mm_setzero_si128()));
    const __m128 z = _mm_mul_ps(x, x);

    __m128 c = _mm_add_ps(_mm_mul_ps(HK_SSE_CONSTANT(hkSse_cosCoeff0), z), HK_SSE_CONSTANT(hkSse_cosCoeff1));
    c = _mm_add_ps(_mm_mul_ps(c, z), HK_SSE_CONSTANT(hkSse_cosCoeff2));
    c = _mm_mul_ps(_mm_mul_ps(c, z), z);
    c = _mm_add_ps(_mm_sub_ps(c, _mm_mul_ps(HK_SSE_CONSTANT(hkSse_floatHalf), z)), HK_SSE_CONSTANT(hkSse_floatOne));

    __m128 s = _mm_add_ps(_mm_mul_ps(HK_SSE_CONSTANT(hkSse_sinCoeff0), z), HK_SSE_CONSTANT(hkSse_sinCoeff1));
    s = _mm_add_ps(_mm_mul_ps(s, z), HK_SSE_CONSTANT(hkSse_sinCoeff2));
    s = _mm_add_ps(_mm_mul_ps(_mm_mul_ps(s, z), x), x);

    const __m128 r = _mm_or_ps(_mm_and_ps(s, swapMask), _mm_andnot_ps(swapMask, c));
    return _mm_min_ps(r, HK_SSE_CONSTANT(hkSse_floatOne));
}

static __forceinline __m128 quadSin(const __m128 &r) {
    const __m128i one = *reinterpret_cast<const __m128i *>(hkSse_intOne);
    const __m128i two = _mm_add_epi32(one, one);
    const __m128 x = _mm_andnot_ps(HK_SSE_CONSTANT(hkSse_signMask), r);
    const __m128 sign = _mm_and_ps(r, HK_SSE_CONSTANT(hkSse_signMask));
    // the octant, made even
    const __m128i j = _mm_andnot_si128(one, _mm_add_epi32(_mm_cvttps_epi32(_mm_mul_ps(x, HK_SSE_CONSTANT(hkSse_fourOverPi))), one));
    const __m128 y = _mm_cvtepi32_ps(j);
    const __m128i swapSign = _mm_slli_epi32(_mm_and_si128(_mm_add_epi32(two, two), j), 29);
    const __m128 signBit = _mm_xor_ps(_mm_castsi128_ps(swapSign), sign);
    return _mm_xor_ps(quadSinCosPolynomial(x, y, _mm_and_si128(j, two)), signBit);
}

static __forceinline __m128 quadCos(const __m128 &r) {
    const __m128i one = *reinterpret_cast<const __m128i *>(hkSse_intOne);
    const __m128i two = _mm_add_epi32(one, one);
    const __m128 x = _mm_andnot_ps(HK_SSE_CONSTANT(hkSse_signMask), r);
    __m128i j = _mm_andnot_si128(one, _mm_add_epi32(_mm_cvttps_epi32(_mm_mul_ps(x, HK_SSE_CONSTANT(hkSse_fourOverPi))), one));
    const __m128 y = _mm_cvtepi32_ps(j);
    j = _mm_sub_epi32(j, two);
    const __m128i swapSign = _mm_slli_epi32(_mm_andnot_si128(j, _mm_add_epi32(two, two)), 29);
    return _mm_xor_ps(quadSinCosPolynomial(x, y, _mm_and_si128(j, two)), _mm_castsi128_ps(swapSign));
}

static __forceinline void quadSinCos(const __m128 &r, __m128 &s, __m128 &c) {
    const __m128i one = *reinterpret_cast<const __m128i *>(hkSse_intOne);
    const __m128i two = _mm_add_epi32(one, one);
    const __m128i four = _mm_add_epi32(two, two);
    __m128 x = _mm_andnot_ps(HK_SSE_CONSTANT(hkSse_signMask), r);
    const __m128 sign = _mm_and_ps(r, HK_SSE_CONSTANT(hkSse_signMask));
    const __m128i j = _mm_andnot_si128(one, _mm_add_epi32(_mm_cvttps_epi32(_mm_mul_ps(x, HK_SSE_CONSTANT(hkSse_fourOverPi))), one));
    const __m128 y = _mm_cvtepi32_ps(j);
    const __m128 xmm1 = _mm_mul_ps(y, HK_SSE_CONSTANT(hkSse_DP1));
    const __m128 xmm2 = _mm_mul_ps(y, HK_SSE_CONSTANT(hkSse_DP2));
    const __m128 xmm3 = _mm_mul_ps(y, HK_SSE_CONSTANT(hkSse_DP3));
    x = _mm_add_ps(_mm_add_ps(_mm_add_ps(xmm1, x), xmm2), xmm3);
    const __m128 swapMask = _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(j, two), _mm_setzero_si128()));
    const __m128 signSin = _mm_xor_ps(_mm_castsi128_ps(_mm_slli_epi32(_mm_and_si128(j, four), 29)), sign);
    const __m128 signCos = _mm_castsi128_ps(_mm_slli_epi32(_mm_andnot_si128(_mm_sub_epi32(j, two), four), 29));
    const __m128 z = _mm_mul_ps(x, x);

    __m128 pc = _mm_add_ps(_mm_mul_ps(HK_SSE_CONSTANT(hkSse_cosCoeff0), z), HK_SSE_CONSTANT(hkSse_cosCoeff1));
    pc = _mm_add_ps(_mm_mul_ps(pc, z), HK_SSE_CONSTANT(hkSse_cosCoeff2));
    pc = _mm_mul_ps(_mm_mul_ps(pc, z), z);
    pc = _mm_add_ps(_mm_sub_ps(pc, _mm_mul_ps(HK_SSE_CONSTANT(hkSse_floatHalf), z)), HK_SSE_CONSTANT(hkSse_floatOne));

    __m128 ps = _mm_add_ps(_mm_mul_ps(HK_SSE_CONSTANT(hkSse_sinCoeff0), z), HK_SSE_CONSTANT(hkSse_sinCoeff1));
    ps = _mm_add_ps(_mm_mul_ps(ps, z), HK_SSE_CONSTANT(hkSse_sinCoeff2));
    ps = _mm_add_ps(_mm_mul_ps(_mm_mul_ps(ps, z), x), x);

    const __m128 sinPart = _mm_and_ps(swapMask, ps);
    const __m128 cosPart = _mm_andnot_ps(swapMask, pc);
    const __m128 xmmSin = _mm_add_ps(cosPart, sinPart);
    const __m128 xmmCos = _mm_add_ps(_mm_sub_ps(ps, sinPart), _mm_sub_ps(pc, cosPart));
    s = _mm_xor_ps(signSin, _mm_min_ps(xmmSin, HK_SSE_CONSTANT(hkSse_floatOne)));
    c = _mm_xor_ps(signCos, _mm_min_ps(xmmCos, HK_SSE_CONSTANT(hkSse_floatOne)));
}

static const __declspec(align(16)) float hkSse_sinApproxB[4] = {-4.05284735e-1f, -4.05284735e-1f, -4.05284735e-1f, -4.05284735e-1f};
static const __declspec(align(16)) float hkSse_sinApproxP[4] = {2.25e-1f, 2.25e-1f, 2.25e-1f, 2.25e-1f};
static const __declspec(align(16)) float hkSse_sinCosOffset[4] = {0.0f, 1.57079633f, 0.0f, 1.57079633f};

// A parabola through the zeros and the extremes of the sine, and its square for the rest of the error. For -pi <= r.
static __forceinline __m128 quadSinApproximation(const __m128 &r) {
    const __m128 x = _mm_sub_ps(r, _mm_and_ps(_mm_cmpnlt_ps(r, HK_SSE_CONSTANT(hkSse_pi)), HK_SSE_CONSTANT(hkSse_twoPi)));
    const __m128 y = _mm_add_ps(_mm_mul_ps(_mm_mul_ps(quadFabs(x), x), HK_SSE_CONSTANT(hkSse_sinApproxB)), _mm_mul_ps(HK_SSE_CONSTANT(hkSse_fourOverPi), x));
    return _mm_add_ps(_mm_mul_ps(_mm_sub_ps(_mm_mul_ps(quadFabs(y), y), y), HK_SSE_CONSTANT(hkSse_sinApproxP)), y);
}

// The sine for x and z, the cosine for y and w.
static __forceinline __m128 quadSinCosApproximation(const __m128 &r) {
    return quadSinApproximation(_mm_add_ps(r, HK_SSE_CONSTANT(hkSse_sinCosOffset)));
}

static const __declspec(align(16)) double hkSse_D_sinApproxB[2] = {-4.0528473456935109e-1, -4.0528473456935109e-1};
static const __declspec(align(16)) double hkSse_D_sinApproxP[2] = {2.25e-1, 2.25e-1};
static const __declspec(align(16)) double hkSse_D_sinCosOffset[2] = {0.0, 1.5707963267948966};

static __forceinline __m128d twoSinApproximation(const __m128d &r) {
    const __m128d x = _mm_sub_pd(r, _mm_and_pd(_mm_cmpnlt_pd(r, HK_SSE_D_CONSTANT(hkSse_D_pi)), HK_SSE_D_CONSTANT(hkSse_D_twoPi)));
    const __m128d y = _mm_add_pd(_mm_mul_pd(_mm_mul_pd(twoFabs(x), x), HK_SSE_D_CONSTANT(hkSse_D_sinApproxB)), _mm_mul_pd(HK_SSE_D_CONSTANT(hkSse_D_fourOverPi), x));
    return _mm_add_pd(_mm_mul_pd(_mm_sub_pd(_mm_mul_pd(twoFabs(y), y), y), HK_SSE_D_CONSTANT(hkSse_D_sinApproxP)), y);
}

static __forceinline __m128d twoSinCosApproximation(const __m128d &r) {
    return twoSinApproximation(_mm_add_pd(r, HK_SSE_D_CONSTANT(hkSse_D_sinCosOffset)));
}

static __forceinline __m128d twoSin(const __m128d &r) {
    const __m128i one = *reinterpret_cast<const __m128i *>(hkSse_intOne);
    const __m128i two = _mm_add_epi32(one, one);
    const __m128i four = _mm_add_epi32(two, two);
    __m128d x = _mm_andnot_pd(HK_SSE_D_CONSTANT(hkSse_D_signMask), r);
    const __m128d sign = _mm_and_pd(r, HK_SSE_D_CONSTANT(hkSse_D_signMask));
    const __m128i j = _mm_andnot_si128(one, _mm_add_epi32(_mm_cvttpd_epi32(_mm_mul_pd(x, HK_SSE_D_CONSTANT(hkSse_D_fourOverPi))), one));
    const __m128d y = _mm_cvtepi32_pd(j);
    const __m128d xmm1 = _mm_mul_pd(y, HK_SSE_D_CONSTANT(hkSse_D_DP1));
    const __m128d xmm2 = _mm_mul_pd(y, HK_SSE_D_CONSTANT(hkSse_D_DP2));
    const __m128d xmm3 = _mm_mul_pd(y, HK_SSE_D_CONSTANT(hkSse_D_DP3));
    x = _mm_add_pd(_mm_add_pd(_mm_add_pd(xmm1, x), xmm2), xmm3);
    const __m128i swap = _mm_cmpeq_epi32(_mm_and_si128(j, two), _mm_setzero_si128());
    const __m128d swapMask = _mm_castsi128_pd(_mm_shuffle_epi32(swap, _MM_SHUFFLE(1, 1, 0, 0)));
    const __m128d z = _mm_mul_pd(x, x);

    __m128d pc = _mm_add_pd(_mm_mul_pd(HK_SSE_D_CONSTANT(hkSse_D_cosCoeff0), z), HK_SSE_D_CONSTANT(hkSse_D_cosCoeff1));
    pc = _mm_add_pd(_mm_mul_pd(pc, z), HK_SSE_D_CONSTANT(hkSse_D_cosCoeff2));
    pc = _mm_add_pd(_mm_mul_pd(pc, z), HK_SSE_D_CONSTANT(hkSse_D_cosCoeff3));
    pc = _mm_add_pd(_mm_mul_pd(pc, z), HK_SSE_D_CONSTANT(hkSse_D_cosCoeff4));
    pc = _mm_add_pd(_mm_mul_pd(pc, z), HK_SSE_D_CONSTANT(hkSse_D_cosCoeff5));
    pc = _mm_mul_pd(_mm_mul_pd(pc, z), z);
    pc = _mm_add_pd(_mm_sub_pd(pc, _mm_mul_pd(HK_SSE_D_CONSTANT(hkSse_doubleHalf), z)), HK_SSE_D_CONSTANT(hkSse_doubleOne));

    __m128d ps = _mm_add_pd(_mm_mul_pd(HK_SSE_D_CONSTANT(hkSse_D_sinCoeff0), z), HK_SSE_D_CONSTANT(hkSse_D_sinCoeff1));
    ps = _mm_add_pd(_mm_mul_pd(ps, z), HK_SSE_D_CONSTANT(hkSse_D_sinCoeff2));
    ps = _mm_add_pd(_mm_mul_pd(ps, z), HK_SSE_D_CONSTANT(hkSse_D_sinCoeff3));
    ps = _mm_add_pd(_mm_mul_pd(ps, z), HK_SSE_D_CONSTANT(hkSse_D_sinCoeff4));
    ps = _mm_add_pd(_mm_mul_pd(ps, z), HK_SSE_D_CONSTANT(hkSse_D_sinCoeff5));
    ps = _mm_add_pd(_mm_mul_pd(_mm_mul_pd(ps, z), x), x);

    const __m128d p = _mm_min_pd(_mm_or_pd(_mm_and_pd(ps, swapMask), _mm_andnot_pd(swapMask, pc)), HK_SSE_D_CONSTANT(hkSse_doubleOne));
    return _mm_xor_pd(_mm_xor_pd(_mm_castsi128_pd(_mm_shuffle_epi32(_mm_move_epi64(_mm_slli_epi32(_mm_and_si128(four, j), 29)), _MM_SHUFFLE(1, 3, 0, 2))), sign), p);
}

static __forceinline __m128d twoCos(const __m128d &r) {
    const __m128i one = *reinterpret_cast<const __m128i *>(hkSse_intOne);
    const __m128i two = _mm_add_epi32(one, one);
    const __m128i four = _mm_add_epi32(two, two);
    __m128d x = _mm_andnot_pd(HK_SSE_D_CONSTANT(hkSse_D_signMask), r);
    const __m128i j = _mm_andnot_si128(one, _mm_add_epi32(_mm_cvttpd_epi32(_mm_mul_pd(x, HK_SSE_D_CONSTANT(hkSse_D_fourOverPi))), one));
    const __m128d y = _mm_cvtepi32_pd(j);
    const __m128d xmm1 = _mm_mul_pd(y, HK_SSE_D_CONSTANT(hkSse_D_DP1));
    const __m128d xmm2 = _mm_mul_pd(y, HK_SSE_D_CONSTANT(hkSse_D_DP2));
    const __m128d xmm3 = _mm_mul_pd(y, HK_SSE_D_CONSTANT(hkSse_D_DP3));
    x = _mm_add_pd(_mm_add_pd(_mm_add_pd(xmm1, x), xmm2), xmm3);
    const __m128i swap = _mm_cmpeq_epi32(_mm_and_si128(j, two), _mm_setzero_si128());
    const __m128d swapMask = _mm_castsi128_pd(_mm_shuffle_epi32(swap, _MM_SHUFFLE(1, 1, 0, 0)));
    const __m128d z = _mm_mul_pd(x, x);

    __m128d pc = _mm_add_pd(_mm_mul_pd(HK_SSE_D_CONSTANT(hkSse_D_cosCoeff0), z), HK_SSE_D_CONSTANT(hkSse_D_cosCoeff1));
    pc = _mm_add_pd(_mm_mul_pd(pc, z), HK_SSE_D_CONSTANT(hkSse_D_cosCoeff2));
    pc = _mm_add_pd(_mm_mul_pd(pc, z), HK_SSE_D_CONSTANT(hkSse_D_cosCoeff3));
    pc = _mm_add_pd(_mm_mul_pd(pc, z), HK_SSE_D_CONSTANT(hkSse_D_cosCoeff4));
    pc = _mm_add_pd(_mm_mul_pd(pc, z), HK_SSE_D_CONSTANT(hkSse_D_cosCoeff5));
    pc = _mm_mul_pd(_mm_mul_pd(pc, z), z);
    pc = _mm_add_pd(_mm_sub_pd(pc, _mm_mul_pd(HK_SSE_D_CONSTANT(hkSse_doubleHalf), z)), HK_SSE_D_CONSTANT(hkSse_doubleOne));

    __m128d ps = _mm_add_pd(_mm_mul_pd(HK_SSE_D_CONSTANT(hkSse_D_sinCoeff0), z), HK_SSE_D_CONSTANT(hkSse_D_sinCoeff1));
    ps = _mm_add_pd(_mm_mul_pd(ps, z), HK_SSE_D_CONSTANT(hkSse_D_sinCoeff2));
    ps = _mm_add_pd(_mm_mul_pd(ps, z), HK_SSE_D_CONSTANT(hkSse_D_sinCoeff3));
    ps = _mm_add_pd(_mm_mul_pd(ps, z), HK_SSE_D_CONSTANT(hkSse_D_sinCoeff4));
    ps = _mm_add_pd(_mm_mul_pd(ps, z), HK_SSE_D_CONSTANT(hkSse_D_sinCoeff5));
    ps = _mm_add_pd(_mm_mul_pd(_mm_mul_pd(ps, z), x), x);

    const __m128d p = _mm_min_pd(_mm_or_pd(_mm_and_pd(ps, swapMask), _mm_andnot_pd(swapMask, pc)), HK_SSE_D_CONSTANT(hkSse_doubleOne));
    return _mm_xor_pd(_mm_castsi128_pd(_mm_shuffle_epi32(_mm_move_epi64(_mm_slli_epi32(_mm_andnot_si128(_mm_sub_epi32(j, two), four), 29)), _MM_SHUFFLE(1, 3, 0, 2))), p);
}

static __forceinline void twoSinCos(const __m128d &r, __m128d &s, __m128d &c) {
    const __m128i one = *reinterpret_cast<const __m128i *>(hkSse_intOne);
    const __m128i two = _mm_add_epi32(one, one);
    const __m128i four = _mm_add_epi32(two, two);
    __m128d x = _mm_andnot_pd(HK_SSE_D_CONSTANT(hkSse_D_signMask), r);
    const __m128d sign = _mm_and_pd(r, HK_SSE_D_CONSTANT(hkSse_D_signMask));
    const __m128i j = _mm_andnot_si128(one, _mm_add_epi32(_mm_cvttpd_epi32(_mm_mul_pd(x, HK_SSE_D_CONSTANT(hkSse_D_fourOverPi))), one));
    const __m128d y = _mm_cvtepi32_pd(j);
    const __m128d xmm1 = _mm_mul_pd(y, HK_SSE_D_CONSTANT(hkSse_D_DP1));
    const __m128d xmm2 = _mm_mul_pd(y, HK_SSE_D_CONSTANT(hkSse_D_DP2));
    const __m128d xmm3 = _mm_mul_pd(y, HK_SSE_D_CONSTANT(hkSse_D_DP3));
    x = _mm_add_pd(_mm_add_pd(_mm_add_pd(xmm1, x), xmm2), xmm3);
    const __m128i swap = _mm_cmpeq_epi32(_mm_and_si128(j, two), _mm_setzero_si128());
    const __m128d swapMask = _mm_castsi128_pd(_mm_shuffle_epi32(swap, _MM_SHUFFLE(1, 1, 0, 0)));
    const __m128d z = _mm_mul_pd(x, x);

    __m128d pc = _mm_add_pd(_mm_mul_pd(HK_SSE_D_CONSTANT(hkSse_D_cosCoeff0), z), HK_SSE_D_CONSTANT(hkSse_D_cosCoeff1));
    pc = _mm_add_pd(_mm_mul_pd(pc, z), HK_SSE_D_CONSTANT(hkSse_D_cosCoeff2));
    pc = _mm_add_pd(_mm_mul_pd(pc, z), HK_SSE_D_CONSTANT(hkSse_D_cosCoeff3));
    pc = _mm_add_pd(_mm_mul_pd(pc, z), HK_SSE_D_CONSTANT(hkSse_D_cosCoeff4));
    pc = _mm_add_pd(_mm_mul_pd(pc, z), HK_SSE_D_CONSTANT(hkSse_D_cosCoeff5));
    pc = _mm_mul_pd(_mm_mul_pd(pc, z), z);
    pc = _mm_add_pd(_mm_sub_pd(pc, _mm_mul_pd(HK_SSE_D_CONSTANT(hkSse_doubleHalf), z)), HK_SSE_D_CONSTANT(hkSse_doubleOne));

    __m128d ps = _mm_add_pd(_mm_mul_pd(HK_SSE_D_CONSTANT(hkSse_D_sinCoeff0), z), HK_SSE_D_CONSTANT(hkSse_D_sinCoeff1));
    ps = _mm_add_pd(_mm_mul_pd(ps, z), HK_SSE_D_CONSTANT(hkSse_D_sinCoeff2));
    ps = _mm_add_pd(_mm_mul_pd(ps, z), HK_SSE_D_CONSTANT(hkSse_D_sinCoeff3));
    ps = _mm_add_pd(_mm_mul_pd(ps, z), HK_SSE_D_CONSTANT(hkSse_D_sinCoeff4));
    ps = _mm_add_pd(_mm_mul_pd(ps, z), HK_SSE_D_CONSTANT(hkSse_D_sinCoeff5));
    ps = _mm_add_pd(_mm_mul_pd(_mm_mul_pd(ps, z), x), x);

    const __m128d sinPart = _mm_and_pd(swapMask, ps);
    const __m128d cosPart = _mm_andnot_pd(swapMask, pc);
    const __m128d xmmSin = _mm_add_pd(cosPart, sinPart);
    const __m128d xmmCos = _mm_add_pd(_mm_sub_pd(ps, sinPart), _mm_sub_pd(pc, cosPart));
    s = _mm_xor_pd(_mm_xor_pd(_mm_castsi128_pd(_mm_shuffle_epi32(_mm_move_epi64(_mm_slli_epi32(_mm_and_si128(four, j), 29)), _MM_SHUFFLE(1, 3, 0, 2))), sign), _mm_min_pd(xmmSin, HK_SSE_D_CONSTANT(hkSse_doubleOne)));
    c = _mm_xor_pd(_mm_castsi128_pd(_mm_shuffle_epi32(_mm_move_epi64(_mm_slli_epi32(_mm_andnot_si128(_mm_sub_epi32(j, two), four), 29)), _MM_SHUFFLE(1, 3, 0, 2))), _mm_min_pd(xmmCos, HK_SSE_D_CONSTANT(hkSse_doubleOne)));
}

static const __declspec(align(16)) double hkSse_D_asinTiny[2] = {1.0e-8, 1.0e-8};
static const __declspec(align(16)) double hkSse_D_asinLarge[2] = {6.25e-1, 6.25e-1};
static const __declspec(align(16)) double hkSse_D_asinMoreBits[2] = {6.123233995736766e-17, 6.123233995736766e-17};
static const __declspec(align(16)) double hkSse_D_asinR0[2] = {2.967721961301243e-3, 2.967721961301243e-3};
static const __declspec(align(16)) double hkSse_D_asinR1[2] = {-5.6342427800089634e-1, -5.6342427800089634e-1};
static const __declspec(align(16)) double hkSse_D_asinR2[2] = {6.9687108241047131, 6.9687108241047131};
static const __declspec(align(16)) double hkSse_D_asinR3[2] = {-2.556901049652825e1, -2.556901049652825e1};
static const __declspec(align(16)) double hkSse_D_asinR4[2] = {2.8536655482610616e1, 2.8536655482610616e1};
static const __declspec(align(16)) double hkSse_D_asinS0[2] = {-2.1947795316429207e1, -2.1947795316429207e1};
static const __declspec(align(16)) double hkSse_D_asinS1[2] = {1.4706563540268149e2, 1.4706563540268149e2};
static const __declspec(align(16)) double hkSse_D_asinS2[2] = {-3.8387709576036912e2, -3.8387709576036912e2};
static const __declspec(align(16)) double hkSse_D_asinS3[2] = {3.4243986579130785e2, 3.4243986579130785e2};
static const __declspec(align(16)) double hkSse_D_asinP0[2] = {4.2530113690044278e-3, 4.2530113690044278e-3};
static const __declspec(align(16)) double hkSse_D_asinP1[2] = {-6.0195980080141243e-1, -6.0195980080141243e-1};
static const __declspec(align(16)) double hkSse_D_asinP2[2] = {5.4446223905647111, 5.4446223905647111};
static const __declspec(align(16)) double hkSse_D_asinP3[2] = {-1.6262479672107002e1, -1.6262479672107002e1};
static const __declspec(align(16)) double hkSse_D_asinP4[2] = {1.9562619833175948e1, 1.9562619833175948e1};
static const __declspec(align(16)) double hkSse_D_asinP5[2] = {-8.1980898024848248, -8.1980898024848248};
static const __declspec(align(16)) double hkSse_D_asinQ0[2] = {-1.4740913729888538e1, -1.4740913729888538e1};
static const __declspec(align(16)) double hkSse_D_asinQ1[2] = {7.0496102808568423e1, 7.0496102808568423e1};
static const __declspec(align(16)) double hkSse_D_asinQ2[2] = {-1.4717912922327261e2, -1.4717912922327261e2};
static const __declspec(align(16)) double hkSse_D_asinQ3[2] = {1.3951056146574857e2, 1.3951056146574857e2};
static const __declspec(align(16)) double hkSse_D_asinQ4[2] = {-4.918853881490881e1, -4.918853881490881e1};

static __forceinline __m128d twoAsin(const __m128d &r) {
    const __m128d sign = _mm_and_pd(r, HK_SSE_D_CONSTANT(hkSse_D_signMask));
    const __m128d a = _mm_min_pd(HK_SSE_D_CONSTANT(hkSse_doubleOne), _mm_andnot_pd(HK_SSE_D_CONSTANT(hkSse_D_signMask), r));
    const __m128d isSmall = _mm_cmplt_pd(a, HK_SSE_D_CONSTANT(hkSse_D_asinTiny));
    const __m128d isLarge = _mm_cmplt_pd(HK_SSE_D_CONSTANT(hkSse_D_asinLarge), a);

    const __m128d zzLarge = _mm_sub_pd(HK_SSE_D_CONSTANT(hkSse_doubleOne), a);
    __m128d rp = _mm_add_pd(_mm_mul_pd(HK_SSE_D_CONSTANT(hkSse_D_asinR0), zzLarge), HK_SSE_D_CONSTANT(hkSse_D_asinR1));
    rp = _mm_add_pd(_mm_mul_pd(rp, zzLarge), HK_SSE_D_CONSTANT(hkSse_D_asinR2));
    rp = _mm_add_pd(_mm_mul_pd(rp, zzLarge), HK_SSE_D_CONSTANT(hkSse_D_asinR3));
    rp = _mm_add_pd(_mm_mul_pd(rp, zzLarge), HK_SSE_D_CONSTANT(hkSse_D_asinR4));
    __m128d sp = _mm_add_pd(HK_SSE_D_CONSTANT(hkSse_D_asinS0), zzLarge);
    sp = _mm_add_pd(_mm_mul_pd(sp, zzLarge), HK_SSE_D_CONSTANT(hkSse_D_asinS1));
    sp = _mm_add_pd(_mm_mul_pd(sp, zzLarge), HK_SSE_D_CONSTANT(hkSse_D_asinS2));
    sp = _mm_add_pd(_mm_mul_pd(sp, zzLarge), HK_SSE_D_CONSTANT(hkSse_D_asinS3));
    const __m128d pLarge = _mm_div_pd(_mm_mul_pd(rp, zzLarge), sp);
    const __m128d root = _mm_sqrt_pd(_mm_add_pd(zzLarge, zzLarge));
    const __m128d rest = _mm_sub_pd(_mm_mul_pd(pLarge, root), HK_SSE_D_CONSTANT(hkSse_D_asinMoreBits));
    const __m128d large = _mm_add_pd(_mm_sub_pd(_mm_sub_pd(HK_SSE_D_CONSTANT(hkSse_D_piOver4), root), rest), HK_SSE_D_CONSTANT(hkSse_D_piOver4));

    const __m128d zz = _mm_mul_pd(a, a);
    __m128d pp = _mm_add_pd(_mm_mul_pd(HK_SSE_D_CONSTANT(hkSse_D_asinP0), zz), HK_SSE_D_CONSTANT(hkSse_D_asinP1));
    pp = _mm_add_pd(_mm_mul_pd(pp, zz), HK_SSE_D_CONSTANT(hkSse_D_asinP2));
    pp = _mm_add_pd(_mm_mul_pd(pp, zz), HK_SSE_D_CONSTANT(hkSse_D_asinP3));
    pp = _mm_add_pd(_mm_mul_pd(pp, zz), HK_SSE_D_CONSTANT(hkSse_D_asinP4));
    pp = _mm_add_pd(_mm_mul_pd(pp, zz), HK_SSE_D_CONSTANT(hkSse_D_asinP5));
    __m128d qp = _mm_add_pd(HK_SSE_D_CONSTANT(hkSse_D_asinQ0), zz);
    qp = _mm_add_pd(_mm_mul_pd(qp, zz), HK_SSE_D_CONSTANT(hkSse_D_asinQ1));
    qp = _mm_add_pd(_mm_mul_pd(qp, zz), HK_SSE_D_CONSTANT(hkSse_D_asinQ2));
    qp = _mm_add_pd(_mm_mul_pd(qp, zz), HK_SSE_D_CONSTANT(hkSse_D_asinQ3));
    qp = _mm_add_pd(_mm_mul_pd(qp, zz), HK_SSE_D_CONSTANT(hkSse_D_asinQ4));
    const __m128d small = _mm_add_pd(_mm_mul_pd(_mm_div_pd(_mm_mul_pd(pp, zz), qp), a), a);

    __m128d p = _mm_or_pd(_mm_andnot_pd(isLarge, small), _mm_and_pd(large, isLarge));
    p = _mm_or_pd(_mm_andnot_pd(isSmall, p), _mm_and_pd(isSmall, a));
    return _mm_xor_pd(p, sign);
}

static __forceinline __m128d twoAcos(const __m128d &r) {
    return _mm_sub_pd(HK_SSE_D_CONSTANT(hkSse_D_piOver2), twoAsin(r));
}

static const __declspec(align(16)) float hkSse_asinTiny[4] = {1.0e-4f, 1.0e-4f, 1.0e-4f, 1.0e-4f};
static const __declspec(align(16)) float hkSse_asinCoeff0[4] = {4.2163199048e-2f, 4.2163199048e-2f, 4.2163199048e-2f, 4.2163199048e-2f};
static const __declspec(align(16)) float hkSse_asinCoeff1[4] = {2.4181311049e-2f, 2.4181311049e-2f, 2.4181311049e-2f, 2.4181311049e-2f};
static const __declspec(align(16)) float hkSse_asinCoeff2[4] = {4.5470025998e-2f, 4.5470025998e-2f, 4.5470025998e-2f, 4.5470025998e-2f};
static const __declspec(align(16)) float hkSse_asinCoeff3[4] = {7.4953002686e-2f, 7.4953002686e-2f, 7.4953002686e-2f, 7.4953002686e-2f};
static const __declspec(align(16)) float hkSse_asinCoeff4[4] = {1.6666752422e-1f, 1.6666752422e-1f, 1.6666752422e-1f, 1.6666752422e-1f};

static __forceinline __m128 quadAsin(const __m128 &r) {
    const __m128 sign = _mm_and_ps(r, HK_SSE_CONSTANT(hkSse_signMask));
    const __m128 x = _mm_min_ps(HK_SSE_CONSTANT(hkSse_floatOne), _mm_andnot_ps(HK_SSE_CONSTANT(hkSse_signMask), r));
    const __m128 isSmall = _mm_cmplt_ps(x, HK_SSE_CONSTANT(hkSse_asinTiny));

    const __m128 zLarge = _mm_mul_ps(_mm_sub_ps(HK_SSE_CONSTANT(hkSse_floatOne), x), HK_SSE_CONSTANT(hkSse_floatHalf));
    const __m128 xLarge = _mm_sqrt_ps(zLarge);
    const __m128 isLarge = _mm_cmplt_ps(HK_SSE_CONSTANT(hkSse_floatHalf), x);
    const __m128 y = _mm_or_ps(_mm_and_ps(xLarge, isLarge), _mm_andnot_ps(isLarge, x));
    const __m128 z = _mm_or_ps(_mm_andnot_ps(isLarge, _mm_mul_ps(x, x)), _mm_and_ps(isLarge, zLarge));

    __m128 p = _mm_add_ps(_mm_mul_ps(HK_SSE_CONSTANT(hkSse_asinCoeff0), z), HK_SSE_CONSTANT(hkSse_asinCoeff1));
    p = _mm_add_ps(_mm_mul_ps(p, z), HK_SSE_CONSTANT(hkSse_asinCoeff2));
    p = _mm_add_ps(_mm_mul_ps(p, z), HK_SSE_CONSTANT(hkSse_asinCoeff3));
    p = _mm_add_ps(_mm_mul_ps(p, z), HK_SSE_CONSTANT(hkSse_asinCoeff4));
    p = _mm_add_ps(_mm_mul_ps(_mm_mul_ps(p, z), y), y);

    const __m128 large = _mm_sub_ps(HK_SSE_CONSTANT(hkSse_piOver2), _mm_add_ps(p, p));
    p = _mm_or_ps(_mm_and_ps(large, isLarge), _mm_andnot_ps(isLarge, p));
    p = _mm_or_ps(_mm_andnot_ps(isSmall, p), _mm_and_ps(isSmall, x));
    return _mm_xor_ps(p, sign);
}

static __forceinline __m128 quadAcos(const __m128 &r) {
    return _mm_sub_ps(HK_SSE_CONSTANT(hkSse_piOver2), quadAsin(r));
}

static __forceinline float sin(const float r) {
    return _mm_cvtss_f32(quadSin(_mm_load_ss(&r)));
}

static __forceinline double sin(const double r) {
    return _mm_cvtsd_f64(twoSin(_mm_load_sd(&r)));
}

static __forceinline float cos(const float r) {
    return _mm_cvtss_f32(quadCos(_mm_load_ss(&r)));
}

static __forceinline double cos(const double r) {
    return _mm_cvtsd_f64(twoCos(_mm_load_sd(&r)));
}

static __forceinline float asin(const float r) {
    return _mm_cvtss_f32(quadAsin(_mm_load_ss(&r)));
}

static __forceinline float acos(const float r) {
    return _mm_cvtss_f32(quadAcos(_mm_load_ss(&r)));
}

static __forceinline int countBitsSet(unsigned int v) {
    const __m128i mask1 = _mm_set1_epi8(0x55);
    const __m128i mask2 = _mm_set1_epi8(0x33);
    const __m128i mask4 = _mm_set1_epi8(0x0f);
    const __m128i x = _mm_cvtsi32_si128(v);
    const __m128i n2 = _mm_add_epi8(_mm_and_si128(x, mask1), _mm_and_si128(_mm_srli_epi16(x, 1), mask1));
    const __m128i n4 = _mm_add_epi8(_mm_and_si128(n2, mask2), _mm_and_si128(_mm_srli_epi16(n2, 2), mask2));
    const __m128i n8 = _mm_and_si128(_mm_add_epi8(n4, _mm_srli_epi16(n4, 4)), mask4);
    const __m128i sum = _mm_sad_epu8(n8, _mm_setzero_si128());
    return _mm_cvtsi128_si32(_mm_add_epi32(sum, _mm_shuffle_epi32(sum, 0x4e)));
}

}  // namespace hkMath
