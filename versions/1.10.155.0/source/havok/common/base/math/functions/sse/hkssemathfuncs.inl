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

#define HK_SSE_CONSTANT(NAME) (*reinterpret_cast<const __m128 *>(NAME))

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
    const __m128d d = _mm_load_sd(&r);
    return _mm_cvtsd_f64(_mm_sqrt_sd(d, d));
}

static __forceinline float sqrtInverse(const float r) {
    return _mm_cvtss_f32(_mm_div_ss(HK_SSE_CONSTANT(hkSse_floatOne), _mm_sqrt_ss(_mm_load_ss(&r))));
}

static __forceinline double sqrtInverse(const double r) {
    const __m128d d = _mm_load_sd(&r);
    return _mm_cvtsd_f64(_mm_div_sd(*reinterpret_cast<const __m128d *>(hkSse_doubleOne), _mm_sqrt_sd(d, d)));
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

static __forceinline int hkFloatToInt(const float r) {
    return _mm_cvtt_ss2si(_mm_load_ss(&r));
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
static __forceinline float max2(float x, float y) {
    return _mm_cvtss_f32(_mm_max_ss(_mm_load_ss(&x), _mm_load_ss(&y)));
}

template <class T1, class T2>
static __forceinline T1 min2(T1 x, T2 y) {
    return x < static_cast<T1>(y) ? x : static_cast<T1>(y);
}

template <>
static __forceinline float min2(float x, float y) {
    return _mm_cvtss_f32(_mm_min_ss(_mm_load_ss(&x), _mm_load_ss(&y)));
}

template <class T1, class T2, class T3>
static __forceinline T1 clamp(T1 x, T2 mi, T3 ma) {
    return x < static_cast<T1>(mi) ? static_cast<T1>(mi) : (x > static_cast<T1>(ma) ? static_cast<T1>(ma) : x);
}

template <>
static __forceinline float clamp(float x, float mi, float ma) {
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_load_ss(&x), _mm_load_ss(&mi)), _mm_load_ss(&ma)));
}

// Adding and subtracting 2^23 leaves the nearest integer. What is larger than that has no fraction.
static __forceinline __m128 quadFloor(const __m128 &v) {
    const __m128 twoTo23 = _mm_set_ps1(8388608.0f);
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

static __forceinline float cos(const float r) {
    return _mm_cvtss_f32(quadCos(_mm_load_ss(&r)));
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

// The number of zeros below the lowest bit.
template <class T>
__forceinline int countTrailingZeros(T x);

template <>
__forceinline int countTrailingZeros<unsigned int>(unsigned int x) {
    return countBitsSet((x & (0 - x)) - 1);
}

}  // namespace hkMath
