#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x141699620
// hkMath::quadReciprocal   hkssemathfuncs.inl:74
namespace f4m_141699630 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_141699630

// @f4 0x141699640
// hkMath::quadReciprocalSquareRoot   hkssemathfuncs.inl:104
namespace f4m_141699650 {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace f4m_141699650

// @f4 0x141699670
// hkMath::sqrt   hkssemathfuncs.inl:220
namespace f4m_141699680 {
// Reasoned: the square root of a float.
float hkMath_sqrt(float value)
{
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_load_ss(&value)));
}
}   // namespace f4m_141699680

// @f4 0x141699690
// hkMath::quadFabs   hkssemathfuncs.inl:691
namespace f4m_1416996a0 {
// src: reasoned; clears the sign bit of each lane (a vector absolute value). Name unknown.
__m128 hkMath_quadFabs(const __m128i* value)
{
    return _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(*value, 1), 1));
}
}   // namespace f4m_1416996a0

// @f4 0x1416996b0
// hkMath::quadFloor   hkssemathfuncs.inl:948
namespace f4m_1416996c0 {
extern "C" __m128 two23_f;

extern "C" __m128 hkMath_quadFloor(__m128* self)
{
    __m128 xmm3 = two23_f;
    __m128 xmm4 = *self;
    __m128 xmm2 = _mm_sub_ps(xmm4, xmm3);
    __m128i xmm0i = _mm_slli_epi32(_mm_castps_si128(xmm4), 1);
    xmm0i = _mm_srli_epi32(xmm0i, 1);
    xmm2 = _mm_add_ps(xmm2, xmm3);
    xmm2 = _mm_add_ps(xmm2, xmm3);
    xmm2 = _mm_sub_ps(xmm2, xmm3);
    __m128 xmm0 = _mm_castsi128_ps(xmm0i);
    xmm3 = _mm_cmplt_ps(xmm3, xmm0);
    xmm0 = xmm4;
    xmm4 = _mm_and_ps(xmm4, xmm3);
    xmm0 = _mm_cmplt_ps(xmm0, xmm2);
    __m128 xmm1 = _mm_cvtepi32_ps(_mm_castps_si128(xmm0));
    xmm0 = xmm3;
    xmm1 = _mm_add_ps(xmm1, xmm2);
    xmm0 = _mm_andnot_ps(xmm0, xmm1);
    xmm0 = _mm_or_ps(xmm0, xmm4);
    return xmm0;
}
}   // namespace f4m_1416996c0

// @f4 0x141699700
// hkMath::quadSinApproximation   hkssemathfuncs.inl:1116
namespace f4m_141699710 {
// Vector constants used by the sine approximation: pi, 2*pi, 4/pi, -4/pi^2 and 0.225,
// four floats each.  src: reasoned name
extern "C" const __m128 hkMath_hkSse_pi;
extern "C" const __m128 hkMath_hkSse_twoPi;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 C_f;
extern "C" const __m128 P_f;

// Fast sine of four angles at once: the angle range is folded into [-pi, pi) and the
// remaining arc is approximated with the cubic y*(0.775 + 0.225*|y|).
// src: reasoned name
__m128 hkMath_quadSinApproximation(const float* angles)
{
    __m128 x = _mm_load_ps(angles);

    __m128 high = _mm_cmpnlt_ps(x, hkMath_hkSse_pi);
    x = _mm_sub_ps(x, _mm_and_ps(high, hkMath_hkSse_twoPi));

    __m128 y = _mm_mul_ps(hkMath_hkSse_fourOverPi, x);

    __m128 absX = _mm_castsi128_ps(
        _mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(x), 1), 1));
    __m128 q = _mm_mul_ps(_mm_mul_ps(absX, x), C_f);
    q = _mm_add_ps(q, y);

    __m128 absQ = _mm_castsi128_ps(
        _mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(q), 1), 1));
    __m128 r = _mm_sub_ps(_mm_mul_ps(absQ, q), q);
    r = _mm_mul_ps(r, P_f);
    return _mm_add_ps(r, q);
}
}   // namespace f4m_141699710

// @f4 0x141699770
// hkMath::quadSin   hkssemathfuncs.inl:1199
namespace f4m_141699780 {
extern __m128 hkMath_hkSse_signMask;
extern __m128 hkMath_hkSse_fourOverPi;
extern __m128 hkMath_hkSse_DP1;
extern __m128 hkMath_hkSse_DP2;
extern __m128 hkMath_hkSse_DP3;
extern __m128i hkMath_hkSse_intOne;
extern __m128 hkMath_hkSse_cosCoeff0;
extern __m128 hkMath_hkSse_cosCoeff1;
extern __m128 hkMath_hkSse_cosCoeff2;
extern __m128 hkMath_hkSse_floatHalf;
extern __m128 hkMath_hkSse_floatOne;
extern __m128 hkMath_hkSse_sinCoeff0;
extern __m128 hkMath_hkSse_sinCoeff1;
extern __m128 hkMath_hkSse_sinCoeff2;

// Four-lane math routine driven by constant tables.
__m128 hkMath_quadSin(const __m128* input)
{
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, *input);
    __m128 signBit = _mm_and_ps(hkMath_hkSse_signMask, *input);

    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);
    __m128i quadrant = _mm_cvttps_epi32(y);
    quadrant = _mm_add_epi32(quadrant, one);
    quadrant = _mm_andnot_si128(one, quadrant);
    y = _mm_cvtepi32_ps(quadrant);
    __m128i swap = _mm_and_si128(quadrant, four);
    swap = _mm_slli_epi32(swap, 29);
    signBit = _mm_xor_ps(signBit, _mm_castsi128_ps(swap));

    __m128 reduce1 = hkMath_hkSse_DP1;
    __m128 reduce2 = hkMath_hkSse_DP2;
    __m128 reduce3 = hkMath_hkSse_DP3;
    reduce1 = _mm_mul_ps(y, reduce1);
    reduce2 = _mm_mul_ps(y, reduce2);
    reduce3 = _mm_mul_ps(y, reduce3);
    x = _mm_add_ps(x, reduce1);
    x = _mm_add_ps(x, reduce2);
    x = _mm_add_ps(x, reduce3);

    y = hkMath_hkSse_cosCoeff0;
    __m128 z = _mm_mul_ps(x, x);
    y = _mm_mul_ps(y, z);
    y = _mm_add_ps(y, hkMath_hkSse_cosCoeff1);
    y = _mm_mul_ps(y, z);
    y = _mm_add_ps(y, hkMath_hkSse_cosCoeff2);
    y = _mm_mul_ps(y, z);
    y = _mm_mul_ps(y, z);
    __m128 half = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
    y = _mm_sub_ps(y, half);
    y = _mm_add_ps(y, hkMath_hkSse_floatOne);

    __m128 y2 = hkMath_hkSse_sinCoeff0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    quadrant = _mm_and_si128(quadrant, two);
    quadrant = _mm_cmpeq_epi32(quadrant, _mm_setzero_si128());
    __m128 polyMask = _mm_castsi128_ps(quadrant);
    y2 = _mm_and_ps(polyMask, y2);
    y = _mm_andnot_ps(polyMask, y);
    y = _mm_or_ps(y, y2);

    y = _mm_min_ps(y, hkMath_hkSse_floatOne);
    y = _mm_xor_ps(y, signBit);
    return y;
}
}   // namespace f4m_141699780

// @f4 0x1416998c0
// hkMath::quadCos   hkssemathfuncs.inl:1415
namespace f4m_1416998d0 {
extern __m128 hkMath_hkSse_signMask;
extern __m128 hkMath_hkSse_fourOverPi;
extern __m128 hkMath_hkSse_DP1;
extern __m128 hkMath_hkSse_DP2;
extern __m128 hkMath_hkSse_DP3;
extern __m128i hkMath_hkSse_intOne;
extern __declspec(align(16)) float hkMath_hkSse_cosCoeff0[4];
extern __m128 hkMath_hkSse_cosCoeff1;
extern __m128 hkMath_hkSse_cosCoeff2;
extern __declspec(align(16)) float hkMath_hkSse_floatHalf[4];
extern __m128 hkMath_hkSse_floatOne;
extern __declspec(align(16)) float hkMath_hkSse_sinCoeff0[4];
extern __m128 hkMath_hkSse_sinCoeff1;
extern __m128 hkMath_hkSse_sinCoeff2;

// Four-lane polynomial approximation with range reduction and quadrant select.
__m128 hkMath_quadCos(__m128 value)
{
    __m128 magnitude = _mm_andnot_ps(hkMath_hkSse_signMask, value);
    __m128i two = _mm_add_epi32(hkMath_hkSse_intOne, hkMath_hkSse_intOne);
    __m128i count = _mm_cvttps_epi32(_mm_mul_ps(hkMath_hkSse_fourOverPi, magnitude));
    count = _mm_add_epi32(count, hkMath_hkSse_intOne);
    count = _mm_andnot_si128(hkMath_hkSse_intOne, count);
    __m128 countF = _mm_cvtepi32_ps(count);
    __m128i shifted = _mm_sub_epi32(count, two);
    __m128i quadrant = _mm_and_si128(shifted, two);
    __m128i four = _mm_add_epi32(two, two);
    __m128i sign = _mm_slli_epi32(_mm_andnot_si128(shifted, four), 29);
    __m128 stepB = _mm_mul_ps(hkMath_hkSse_DP2, countF);
    __m128 stepC = _mm_mul_ps(hkMath_hkSse_DP3, countF);
    __m128 stepA = _mm_mul_ps(hkMath_hkSse_DP1, countF);
    __m128 reduced = _mm_add_ps(stepA, magnitude);
    reduced = _mm_add_ps(reduced, stepB);
    reduced = _mm_add_ps(reduced, stepC);
    __m128 select = _mm_castsi128_ps(_mm_cmpeq_epi32(quadrant, _mm_setzero_si128()));
    __m128 square = _mm_mul_ps(reduced, reduced);
    __m128 damping = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_floatHalf), square);
    __m128 evenPart = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_cosCoeff0), square);
    evenPart = _mm_add_ps(evenPart, hkMath_hkSse_cosCoeff1);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_add_ps(evenPart, hkMath_hkSse_cosCoeff2);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_sub_ps(evenPart, damping);
    evenPart = _mm_add_ps(evenPart, hkMath_hkSse_floatOne);
    __m128 oddPart = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_sinCoeff0), square);
    oddPart = _mm_add_ps(oddPart, hkMath_hkSse_sinCoeff1);
    oddPart = _mm_mul_ps(oddPart, square);
    oddPart = _mm_add_ps(oddPart, hkMath_hkSse_sinCoeff2);
    oddPart = _mm_mul_ps(oddPart, square);
    oddPart = _mm_mul_ps(oddPart, reduced);
    oddPart = _mm_add_ps(oddPart, reduced);
    __m128 result = _mm_or_ps(_mm_and_ps(oddPart, select), _mm_andnot_ps(select, evenPart));
    result = _mm_min_ps(result, hkMath_hkSse_floatOne);
    return _mm_xor_ps(result, _mm_castsi128_ps(sign));
}
}   // namespace f4m_1416998d0

// @f4 0x1416999f0
// hkMath::quadSinCos   hkssemathfuncs.inl:1721
namespace f4m_141699a00 {
extern "C" const __m128 hkMath_hkSse_sinCoeff0;
extern "C" const __m128 hkMath_hkSse_sinCoeff1;
extern "C" const __m128 hkMath_hkSse_sinCoeff2;
extern "C" const __m128 hkMath_hkSse_cosCoeff0;
extern "C" const __m128 hkMath_hkSse_cosCoeff1;
extern "C" const __m128 hkMath_hkSse_cosCoeff2;
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 hkMath_hkSse_DP1;
extern "C" const __m128 hkMath_hkSse_DP2;
extern "C" const __m128 hkMath_hkSse_DP3;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128i hkMath_hkSse_intOne;

namespace hkMath {

// src: PC_PDB_2019 0x141699a00
void quadSinCos_141699a00(__m128 inX, __m128& s, __m128& c) {
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 sign_bit_sin = _mm_and_ps(inX, hkMath_hkSse_signMask);

    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    __m128i emm4 = emm2;

    __m128i poly_i = _mm_and_si128(emm2, two);

    __m128i swap_sign_sin = _mm_and_si128(emm2, four);
    swap_sign_sin = _mm_slli_epi32(swap_sign_sin, 29);

    emm4 = _mm_sub_epi32(emm4, two);
    emm4 = _mm_andnot_si128(emm4, four);
    emm4 = _mm_slli_epi32(emm4, 29);

    sign_bit_sin = _mm_xor_ps(_mm_castsi128_ps(swap_sign_sin), sign_bit_sin);
    __m128 sign_bit_cos = _mm_castsi128_ps(emm4);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(xmm1, x);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = hkMath_hkSse_cosCoeff0;
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff1);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff2);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = hkMath_hkSse_floatHalf;
    tmp = _mm_mul_ps(tmp, z);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, hkMath_hkSse_floatOne);

    __m128 y2 = hkMath_hkSse_sinCoeff0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    poly_i = _mm_cmpeq_epi32(poly_i, _mm_setzero_si128());
    __m128 poly_mask = _mm_castsi128_ps(poly_i);
    __m128 ysin2 = _mm_and_ps(poly_mask, y2);
    __m128 ysin1 = _mm_andnot_ps(poly_mask, y1);
    y2 = _mm_sub_ps(y2, ysin2);
    y1 = _mm_sub_ps(y1, ysin1);

    __m128 yc = _mm_add_ps(y2, y1);
    __m128 ys = _mm_add_ps(ysin1, ysin2);

    yc = _mm_min_ps(yc, hkMath_hkSse_floatOne);
    ys = _mm_min_ps(ys, hkMath_hkSse_floatOne);

    s = _mm_xor_ps(sign_bit_sin, ys);
    c = _mm_xor_ps(sign_bit_cos, yc);
}

}  // namespace hkMath
}   // namespace f4m_141699a00

// @f4 0x141699b70
// hkMath::quadAsin   hkssemathfuncs.inl:1831
namespace f4m_141699b80 {
// Four-lane constants of the vector arcsine.  src: reasoned name
extern "C" __m128 hkMath_hkSse_signMask;  // -0.0
extern "C" __m128 hkMath_hkSse_piOver2;  // pi/2
extern "C" __m128 hkMath_hkSse_floatOne;  // 1.0
extern "C" __m128 hkMath_hkSse_floatHalf;  // 0.5
extern "C" __m128 linearLimit_f;  // 1e-4
extern "C" __m128 coeff4_f;
extern "C" __m128 coeff3_f;
extern "C" __m128 coeff2_f;
extern "C" __m128 coeff1_f;
extern "C" __m128 coeff0_f;

// Approximates asin for four floats at once.  src: reasoned name
__m128 hkMath_quadAsin(__m128* in)
{
    __m128 negzero = hkMath_hkSse_signMask;
    __m128 x = *(const __m128*)in;
    __m128 one = hkMath_hkSse_floatOne;
    __m128 half = hkMath_hkSse_floatHalf;

    __m128 ax = _mm_andnot_ps(negzero, x);
    __m128 sign = _mm_and_ps(x, negzero);

    ax = _mm_min_ps(one, ax);
    __m128 t = _mm_sub_ps(one, ax);
    __m128 tiny = _mm_cmplt_ps(ax, linearLimit_f);
    t = _mm_mul_ps(t, half);
    __m128 sq = _mm_sqrt_ps(t);
    __m128 large = _mm_cmplt_ps(half, ax);

    __m128 y = _mm_or_ps(_mm_and_ps(large, sq), _mm_andnot_ps(large, ax));
    __m128 z = _mm_or_ps(_mm_and_ps(large, t), _mm_andnot_ps(large, _mm_mul_ps(ax, ax)));

    __m128 p = _mm_mul_ps(coeff4_f, z);
    p = _mm_add_ps(p, coeff3_f);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff2_f);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff1_f);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff0_f);
    p = _mm_mul_ps(p, z);
    p = _mm_mul_ps(p, y);
    p = _mm_add_ps(p, y);

    __m128 r = _mm_or_ps(_mm_and_ps(large, _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(p, p))),
                         _mm_andnot_ps(large, p));

    r = _mm_or_ps(_mm_andnot_ps(tiny, r), _mm_and_ps(tiny, ax));

    return _mm_xor_ps(r, sign);
}
}   // namespace f4m_141699b80

// @f4 0x141699c70
// hkMath::quadAcos   hkssemathfuncs.inl:2043
namespace f4m_141699c80 {
extern const __m128 hkMath_hkSse_floatOne;
extern const __m128 hkMath_hkSse_signMask;
extern const __m128 coeff4_f;
extern const __m128 hkMath_hkSse_floatHalf;
extern const __m128 linearLimit_f;
extern const __m128 hkMath_hkSse_piOver2;
extern const __m128 coeff3_f;
extern const __m128 coeff2_f;
extern const __m128 coeff1_f;
extern const __m128 coeff0_f;

// Four-wide polynomial approximation with a half-angle reduction above one half.
__m128 hkMath_quadAcos(__m128 value)
{
    __m128 magnitude = _mm_min_ps(hkMath_hkSse_floatOne, _mm_andnot_ps(hkMath_hkSse_signMask, value));
    __m128 sign = _mm_and_ps(value, hkMath_hkSse_signMask);
    __m128 reduced = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatOne, magnitude), hkMath_hkSse_floatHalf);
    __m128 isSmall = _mm_cmplt_ps(magnitude, linearLimit_f);
    __m128 isLarge = _mm_cmplt_ps(hkMath_hkSse_floatHalf, magnitude);
    __m128 root = _mm_sqrt_ps(reduced);
    __m128 x = _mm_or_ps(_mm_and_ps(root, isLarge), _mm_andnot_ps(isLarge, magnitude));
    __m128 y = _mm_or_ps(_mm_andnot_ps(isLarge, _mm_mul_ps(magnitude, magnitude)), _mm_and_ps(isLarge, reduced));
    __m128 poly = _mm_mul_ps(coeff4_f, y);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff3_f), y);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff2_f), y);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff1_f), y);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff0_f), y);
    __m128 result = _mm_add_ps(_mm_mul_ps(poly, x), x);
    __m128 folded = _mm_or_ps(_mm_and_ps(_mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(result, result)), isLarge), _mm_andnot_ps(isLarge, result));
    __m128 selected = _mm_or_ps(_mm_andnot_ps(isSmall, folded), _mm_and_ps(isSmall, magnitude));
    return _mm_sub_ps(hkMath_hkSse_piOver2, _mm_xor_ps(selected, sign));
}
}   // namespace f4m_141699c80

// @f4 0x141699e00
// hkMath::sin   hkssemathfuncs.inl:2110
namespace f4m_141699e10 {
extern "C" const __m128 hkMath_hkSse_sinCoeff0;
extern "C" const __m128 hkMath_hkSse_sinCoeff1;
extern "C" const __m128 hkMath_hkSse_sinCoeff2;
extern "C" const __m128 hkMath_hkSse_cosCoeff0;
extern "C" const __m128 hkMath_hkSse_cosCoeff1;
extern "C" const __m128 hkMath_hkSse_cosCoeff2;
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 hkMath_hkSse_DP1;
extern "C" const __m128 hkMath_hkSse_DP2;
extern "C" const __m128 hkMath_hkSse_DP3;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128i hkMath_hkSse_intOne;

namespace hkMath {

__forceinline __m128 quadSinInl_141699e10(const __m128& inX) {
    __m128 sign_bit = _mm_and_ps(hkMath_hkSse_signMask, inX);
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    __m128i emm0 = _mm_and_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 swap_sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);
    sign_bit = _mm_xor_ps(swap_sign_bit, sign_bit);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = hkMath_hkSse_cosCoeff0;
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff1);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff2);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, hkMath_hkSse_floatOne);

    __m128 y2 = hkMath_hkSse_sinCoeff0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    xmm3 = poly_mask;
    y2 = _mm_and_ps(xmm3, y2);
    y1 = _mm_andnot_ps(xmm3, y1);
    y1 = _mm_or_ps(y2, y1);

    y1 = _mm_min_ps(y1, hkMath_hkSse_floatOne);
    y1 = _mm_xor_ps(y1, sign_bit);
    return y1;
}

// src: PC_PDB_2019 0x141699e10
float sin_141699e10(float r) {
    __m128 rr = _mm_load_ss(&r);
    return _mm_cvtss_f32(hkMath::quadSinInl_141699e10(rr));
}

}  // namespace hkMath
}   // namespace f4m_141699e10

// @f4 0x141699f50
// hkMath::cos   hkssemathfuncs.inl:2124
namespace f4m_141699f60 {
struct VectorConstant_141699f60
{
    union
    {
        float f[4];
        __m128 v;
    };
    operator __m128() const { return v; }
};

extern const VectorConstant_141699f60 hkMath_hkSse_signMask;  // sign mask (-0.0f)
extern const VectorConstant_141699f60 hkMath_hkSse_fourOverPi;  // 4 / pi
extern const VectorConstant_141699f60 hkMath_hkSse_DP1;  // -pi/4 extended-precision part 1
extern const VectorConstant_141699f60 hkMath_hkSse_DP2;  // -pi/4 extended-precision part 2
extern const VectorConstant_141699f60 hkMath_hkSse_DP3;  // -pi/4 extended-precision part 3
extern const VectorConstant_141699f60 hkMath_hkSse_floatOne;  // 1.0f
extern const VectorConstant_141699f60 hkMath_hkSse_floatHalf;  // 0.5f
extern const VectorConstant_141699f60 hkMath_hkSse_cosCoeff0;  // cosine coefficient 0
extern const VectorConstant_141699f60 hkMath_hkSse_cosCoeff1;  // cosine coefficient 1
extern const VectorConstant_141699f60 hkMath_hkSse_cosCoeff2;  // cosine coefficient 2
extern const VectorConstant_141699f60 hkMath_hkSse_sinCoeff0;  // sine coefficient 0
extern const VectorConstant_141699f60 hkMath_hkSse_sinCoeff1;  // sine coefficient 1
extern const VectorConstant_141699f60 hkMath_hkSse_sinCoeff2;  // sine coefficient 2
extern const __m128i hkMath_hkSse_intOne; // integer 1

// Cosine of a scalar (Cephes-style polynomial), returned in the low lane.
__m128 hkMath_cos(float angle)
{
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, _mm_load_ss(&angle));
    __m128 y = _mm_mul_ps(hkMath_hkSse_fourOverPi, x);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i j = _mm_add_epi32(_mm_cvttps_epi32(y), one);
    j = _mm_andnot_si128(one, j);
    y = _mm_cvtepi32_ps(j);
    j = _mm_sub_epi32(j, two);

    __m128i polyMask = _mm_and_si128(j, two);
    __m128i four = _mm_add_epi32(two, two);
    __m128i sign = _mm_slli_epi32(_mm_andnot_si128(j, four), 29);
    polyMask = _mm_cmpeq_epi32(polyMask, _mm_setzero_si128());

    x = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(hkMath_hkSse_DP1, y), x), _mm_mul_ps(hkMath_hkSse_DP2, y)),
                   _mm_mul_ps(hkMath_hkSse_DP3, y));

    __m128 z = _mm_mul_ps(x, x);
    __m128 halfZ = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
    __m128 cosPoly = _mm_mul_ps(z, hkMath_hkSse_cosCoeff0);
    cosPoly = _mm_add_ps(cosPoly, hkMath_hkSse_cosCoeff1);
    cosPoly = _mm_mul_ps(cosPoly, z);
    cosPoly = _mm_add_ps(cosPoly, hkMath_hkSse_cosCoeff2);
    cosPoly = _mm_mul_ps(cosPoly, z);
    cosPoly = _mm_mul_ps(cosPoly, z);
    cosPoly = _mm_sub_ps(cosPoly, halfZ);
    cosPoly = _mm_add_ps(cosPoly, hkMath_hkSse_floatOne);

    __m128 sinPoly = _mm_mul_ps(z, hkMath_hkSse_sinCoeff0);
    sinPoly = _mm_add_ps(sinPoly, hkMath_hkSse_sinCoeff1);
    sinPoly = _mm_mul_ps(sinPoly, z);
    sinPoly = _mm_add_ps(sinPoly, hkMath_hkSse_sinCoeff2);
    sinPoly = _mm_mul_ps(sinPoly, z);
    sinPoly = _mm_mul_ps(sinPoly, x);
    sinPoly = _mm_add_ps(sinPoly, x);

    __m128 mask = _mm_castsi128_ps(polyMask);
    __m128 result = _mm_or_ps(_mm_and_ps(sinPoly, mask), _mm_andnot_ps(mask, cosPoly));
    result = _mm_min_ps(result, hkMath_hkSse_floatOne);
    return _mm_xor_ps(result, _mm_castsi128_ps(sign));
}
}   // namespace f4m_141699f60

// @f4 0x14169a090
// hkQuaternionf::setAxisAngle   hkquaternionf.cpp:26
namespace f4m_14169a0a0 {
struct hkVector4f
{
    __m128 quad;
};

struct hkSimdFloat32
{
    __m128 real;
};

struct hkQuaternionf
{
    hkVector4f vec;

    void hkQuaternionf_setAxisAngle(const hkVector4f& axis, const hkSimdFloat32& angle);
    void hkQuaternionf_setAxisAngle_2(const hkVector4f& axis, float angle);
};

// Sets the rotation from an axis and a scalar angle by splatting the angle into all four lanes.
void hkQuaternionf::hkQuaternionf_setAxisAngle_2(const hkVector4f& axis, float angle)
{
    hkSimdFloat32 splat;
    splat.real = _mm_load_ss(&angle);
    splat.real = _mm_shuffle_ps(splat.real, splat.real, 0);
    hkQuaternionf_setAxisAngle(axis, splat);
}
}   // namespace f4m_14169a0a0

// @f4 0x14169a260
// hkQuaternionf::setAxisAngle_Approximate   hkquaternionf.cpp:31
namespace f4m_14169a270 {
// src: PC_PDB_2019 0x14169a270 (declaration types; members are read and written at byte offsets)

extern __m128 hkMath_hkSse_pi;
extern __m128 hkMath_hkSse_twoPi;
extern __m128 hkMath_hkSse_fourOverPi;
extern __m128 C_f;
extern __m128 P_f;
extern __m128 offset_f;
extern __m128 DAT_143828570;

void hkQuaternionf_setAxisAngle_Approximate(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    *(__m128*)(self) = _mm_shuffle_ps(_mm_mul_ps(_mm_shuffle_ps(_mm_add_ps(_mm_mul_ps(_mm_sub_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), C_f), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi)), hkMath_hkSse_fourOverPi))), 1), 1)), _mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), C_f), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi)), hkMath_hkSse_fourOverPi))), _mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), C_f), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi)), hkMath_hkSse_fourOverPi))), P_f), _mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), C_f), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi)), hkMath_hkSse_fourOverPi))), _mm_add_ps(_mm_mul_ps(_mm_sub_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), C_f), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi)), hkMath_hkSse_fourOverPi))), 1), 1)), _mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), C_f), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi)), hkMath_hkSse_fourOverPi))), _mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), C_f), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi)), hkMath_hkSse_fourOverPi))), P_f), _mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), C_f), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi)), hkMath_hkSse_fourOverPi))), 0x0), *(__m128*)(a1)), _mm_unpackhi_ps(_mm_mul_ps(_mm_shuffle_ps(_mm_add_ps(_mm_mul_ps(_mm_sub_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), C_f), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi)), hkMath_hkSse_fourOverPi))), 1), 1)), _mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), C_f), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi)), hkMath_hkSse_fourOverPi))), _mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), C_f), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi)), hkMath_hkSse_fourOverPi))), P_f), _mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), C_f), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi)), hkMath_hkSse_fourOverPi))), _mm_add_ps(_mm_mul_ps(_mm_sub_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), C_f), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi)), hkMath_hkSse_fourOverPi))), 1), 1)), _mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), C_f), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi)), hkMath_hkSse_fourOverPi))), _mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), C_f), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi)), hkMath_hkSse_fourOverPi))), P_f), _mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), C_f), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi)), hkMath_hkSse_fourOverPi))), 0x0), *(__m128*)(a1)), _mm_shuffle_ps(_mm_add_ps(_mm_mul_ps(_mm_sub_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), C_f), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi)), hkMath_hkSse_fourOverPi))), 1), 1)), _mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), C_f), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi)), hkMath_hkSse_fourOverPi))), _mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), C_f), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi)), hkMath_hkSse_fourOverPi))), P_f), _mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), C_f), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi)), hkMath_hkSse_fourOverPi))), _mm_add_ps(_mm_mul_ps(_mm_sub_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), C_f), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi)), hkMath_hkSse_fourOverPi))), 1), 1)), _mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), C_f), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi)), hkMath_hkSse_fourOverPi))), _mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), C_f), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi)), hkMath_hkSse_fourOverPi))), P_f), _mm_add_ps(_mm_mul_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), 1), 1)), _mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi))), C_f), _mm_mul_ps(_mm_sub_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), _mm_and_ps(_mm_cmpnlt_ps(_mm_add_ps(_mm_mul_ps(*(__m128*)(a2), DAT_143828570), offset_f), hkMath_hkSse_pi), hkMath_hkSse_twoPi)), hkMath_hkSse_fourOverPi))), 0x55)), 0xc4);
}
}   // namespace f4m_14169a270

// @f4 0x14169a2f0
// hkQuaternionf::setFromEulerAngles   hkquaternionf.cpp:86
namespace f4m_14169a300 {
// src: PC_PDB_2019 0x14169a300
struct hkQuaternionf
{
    __m128 m_vec;

    void setFromEulerAngles(float roll, float pitch, float yaw);
};

void hkQuaternionf_setFromEulerAngles(hkQuaternionf* self, const __m128* rollVec, const __m128* pitchVec, const __m128* yawVec);

// src: PC_PDB_2019 0x14169a300
void hkQuaternionf::setFromEulerAngles(float roll, float pitch, float yaw)
{
    __m128 yawVec = _mm_shuffle_ps(_mm_load_ss(&yaw), _mm_load_ss(&yaw), 0);
    __m128 pitchVec = _mm_shuffle_ps(_mm_load_ss(&pitch), _mm_load_ss(&pitch), 0);
    __m128 rollVec = _mm_shuffle_ps(_mm_load_ss(&roll), _mm_load_ss(&roll), 0);
    hkQuaternionf_setFromEulerAngles(this, &rollVec, &pitchVec, &yawVec);
}
}   // namespace f4m_14169a300

// @f4 0x14169aa70
// hkQuaternionf::set   hkquaternionf.cpp:138
namespace f4m_14169aa80 {
struct hkVector4f {
    float x;
    float y;
    float z;
    float w;
};

// src: Havok 2014.1.0 SDK
struct hkRotationf {
    hkVector4f column0;
    hkVector4f column1;
    hkVector4f column2;

    float operator()(int row, int col) const
    {
        return (&column0.x)[col * 4 + row];
    }
};

__declspec(align(16)) struct hkQuaternionf {
    float x;
    float y;
    float z;
    float w;
};

// src: Havok 2014.1.0 SDK (hkMath::sqrt)
static float hkSqrt(const float r)
{
    const __m128 s = _mm_sqrt_ss(_mm_load_ss(&r));
    return _mm_cvtss_f32(s);
}

// Sets the quaternion from an orthonormal rotation matrix.
// src: Havok 2014.1.0 SDK (hkQuaternion_setFromRotationFpu)
void hkQuaternionf_set(hkQuaternionf* quaternion, const hkRotationf* r)
{
    const float trace = (*r)(0, 0) + (*r)(1, 1) + (*r)(2, 2);
    const float half = 0.5f;

    __declspec(align(16)) float v[4];
    if (trace > 0.0f) {
        float s = hkSqrt(trace + 1.0f);
        float t = half / s;
        v[0] = ((*r)(2, 1) - (*r)(1, 2)) * t;
        v[1] = ((*r)(0, 2) - (*r)(2, 0)) * t;
        v[2] = ((*r)(1, 0) - (*r)(0, 1)) * t;
        v[3] = half * s;
    } else {
        const int next[] = {1, 2, 0};
        int i = 0;

        if ((*r)(1, 1) > (*r)(0, 0))
            i = 1;
        if ((*r)(2, 2) > (*r)(i, i))
            i = 2;

        int j = next[i];
        int k = next[j];

        float s = hkSqrt((*r)(i, i) - ((*r)(j, j) + (*r)(k, k)) + 1.0f);
        float t = half / s;

        v[i] = half * s;
        v[3] = ((*r)(k, j) - (*r)(j, k)) * t;
        v[j] = ((*r)(j, i) + (*r)(i, j)) * t;
        v[k] = ((*r)(k, i) + (*r)(i, k)) * t;
    }

    _mm_store_ps(&quaternion->x, _mm_load_ps(v));
}
}   // namespace f4m_14169aa80

// @f4 0x14169ba50
// hkQuaternionf::isOk   hkquaternionf.cpp:129
namespace f4m_14169ba60 {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;

// (1, 1, 1, 1).
extern const __m128 DAT_143828480;

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkQuaternionf
{
public:
    hkBool32 isOk(float epsilon) const;

    hkVector4f m_vec;
};

// True when the quaternion has no NaN and its squared length is within epsilon of 1.
// src: PC_PDB_2019 0x14169ba60
hkBool32 hkQuaternionf::isOk(float epsilon) const
{
    __m128 eps = _mm_load_ss(&epsilon);
    eps = _mm_shuffle_ps(eps, eps, 0);
    const __m128 v = m_vec.m_quad;
    const __m128 x2 = _mm_mul_ps(v, v);
    const __m128 sum1 = _mm_add_ps(_mm_shuffle_ps(x2, x2, _MM_SHUFFLE(1, 0, 3, 2)), x2);
    const __m128 lengthSquared = _mm_add_ps(_mm_shuffle_ps(sum1, sum1, _MM_SHUFFLE(2, 3, 0, 1)), sum1);
    __m128 diff = _mm_sub_ps(lengthSquared, DAT_143828480);
    diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
    return (_mm_movemask_ps(_mm_cmpord_ps(v, v)) == 0xf) && _mm_ucomilt_ss(diff, eps);
}
}   // namespace f4m_14169ba60

// @f4 0x14169bab0
// hkQuaternionf::setFlippedRotation   hkquaternionf.cpp:143
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14169bac0 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// src: PC_PDB_2019 0x14169bac0
void setQuaternionfFlippedRotation(hkQuaternionf& rotation, hkVector4fParameter axis)
{
    hkVector4f perpendicular;
    hkVector4fUtil::calculatePerpendicularVector(axis, perpendicular);
    perpendicular.normalize<3>();
    rotation.m_vec.setXYZ_0(perpendicular);
}
}   // namespace f4m_14169bac0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14169bd40
// hkVector4UtilImpl<float>::aCos   hkssevector4util.inl:106
namespace f4m_14169bd50 {
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_piOver2 hkMath_hkSse_piOver2

typedef hkSimdFloat32 (*PF_)(hkSimdFloat32 const &);
PF_ volatile keep_fn = &hkVector4UtilImpl<float>::aCos;
}   // namespace f4m_14169bd50

// @f4 0x14169bf90
// hkVector4UtilImpl<float>::sinCos   hkssevector4util.inl:61
namespace f4m_14169bfa0 {
extern "C" const __m128 hkMath_hkSse_sinCoeff0;
extern "C" const __m128 hkMath_hkSse_sinCoeff1;
extern "C" const __m128 hkMath_hkSse_sinCoeff2;
extern "C" const __m128 hkMath_hkSse_cosCoeff0;
extern "C" const __m128 hkMath_hkSse_cosCoeff1;
extern "C" const __m128 hkMath_hkSse_cosCoeff2;
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 hkMath_hkSse_DP1;
extern "C" const __m128 hkMath_hkSse_DP2;
extern "C" const __m128 hkMath_hkSse_DP3;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128i hkMath_hkSse_intOne;

namespace hkMath {

// src: PC_PDB_2019 0x14169bfa0
void quadSinCos_14169bfa0(__m128 inX, __m128& s, __m128& c) {
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 sign_bit_sin = _mm_and_ps(inX, hkMath_hkSse_signMask);

    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    __m128i emm4 = emm2;

    __m128i poly_i = _mm_and_si128(emm2, two);

    __m128i swap_sign_sin = _mm_and_si128(emm2, four);
    swap_sign_sin = _mm_slli_epi32(swap_sign_sin, 29);

    emm4 = _mm_sub_epi32(emm4, two);
    emm4 = _mm_andnot_si128(emm4, four);
    emm4 = _mm_slli_epi32(emm4, 29);

    sign_bit_sin = _mm_xor_ps(_mm_castsi128_ps(swap_sign_sin), sign_bit_sin);
    __m128 sign_bit_cos = _mm_castsi128_ps(emm4);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(xmm1, x);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = hkMath_hkSse_cosCoeff0;
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff1);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff2);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = hkMath_hkSse_floatHalf;
    tmp = _mm_mul_ps(tmp, z);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, hkMath_hkSse_floatOne);

    __m128 y2 = hkMath_hkSse_sinCoeff0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    poly_i = _mm_cmpeq_epi32(poly_i, _mm_setzero_si128());
    __m128 poly_mask = _mm_castsi128_ps(poly_i);
    __m128 ysin2 = _mm_and_ps(poly_mask, y2);
    __m128 ysin1 = _mm_andnot_ps(poly_mask, y1);
    y2 = _mm_sub_ps(y2, ysin2);
    y1 = _mm_sub_ps(y1, ysin1);

    __m128 yc = _mm_add_ps(y2, y1);
    __m128 ys = _mm_add_ps(ysin1, ysin2);

    yc = _mm_min_ps(yc, hkMath_hkSse_floatOne);
    ys = _mm_min_ps(ys, hkMath_hkSse_floatOne);

    s = _mm_xor_ps(sign_bit_sin, ys);
    c = _mm_xor_ps(sign_bit_cos, yc);
}

}  // namespace hkMath
}   // namespace f4m_14169bfa0
