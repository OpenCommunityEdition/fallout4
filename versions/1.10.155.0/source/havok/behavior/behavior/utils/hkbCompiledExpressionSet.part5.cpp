#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <new>

// @f4 0x141a62460
// hkMath::quadSin   hkssemathfuncs.inl:1199
namespace f4m_141a62470 {
// src: PC_PDB_2019 0x14192d7a0
// Source: the shared hkPlanarPrelude.h in the f4check kit defines hkMath::hkMath_quadSin; this is
// that body with its hkSse_* tables replaced by the game's own data symbols.

extern "C" {
extern const __m128 hkMath_hkSse_sinCoeff0;   // hkSse_sinCoeff0
extern const __m128 hkMath_hkSse_sinCoeff1;   // hkSse_sinCoeff1
extern const __m128 hkMath_hkSse_sinCoeff2;   // hkSse_sinCoeff2
extern const __m128 hkMath_hkSse_cosCoeff0;   // hkSse_cosCoeff0
extern const __m128 hkMath_hkSse_cosCoeff1;   // hkSse_cosCoeff1
extern const __m128 hkMath_hkSse_cosCoeff2;   // hkSse_cosCoeff2
extern const __m128 hkMath_hkSse_signMask;   // hkSse_signMask
extern const __m128 hkMath_hkSse_fourOverPi;   // hkSse_fourOverPi
extern const __m128 hkMath_hkSse_DP1;   // hkSse_DP1
extern const __m128 hkMath_hkSse_DP2;   // hkSse_DP2
extern const __m128 hkMath_hkSse_DP3;   // hkSse_DP3
extern const __m128 hkMath_hkSse_floatOne;   // hkSse_floatOne
extern const __m128 hkMath_hkSse_floatHalf;   // hkSse_floatHalf
extern const __m128i hkMath_hkSse_intOne;  // hkSse_intOne
}

namespace hkMath {

__m128 hkMath_quadSin(const __m128& inX)
{
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 sign_bit = _mm_and_ps(hkMath_hkSse_signMask, inX);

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
    __m128 swap_sign_bit = _mm_castsi128_ps(emm0);
    sign_bit = _mm_xor_ps(sign_bit, swap_sign_bit);

    __m128 xmm1 = hkMath_hkSse_DP1;
    __m128 xmm2 = hkMath_hkSse_DP2;
    __m128 xmm3 = hkMath_hkSse_DP3;
    xmm1 = _mm_mul_ps(y, xmm1);
    xmm2 = _mm_mul_ps(y, xmm2);
    xmm3 = _mm_mul_ps(y, xmm3);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    y = hkMath_hkSse_cosCoeff0;
    __m128 z = _mm_mul_ps(x, x);

    y = _mm_mul_ps(y, z);
    y = _mm_add_ps(y, hkMath_hkSse_cosCoeff1);
    y = _mm_mul_ps(y, z);
    y = _mm_add_ps(y, hkMath_hkSse_cosCoeff2);
    y = _mm_mul_ps(y, z);
    y = _mm_mul_ps(y, z);
    __m128 tmp = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
    y = _mm_sub_ps(y, tmp);
    y = _mm_add_ps(y, hkMath_hkSse_floatOne);

    __m128 y2 = hkMath_hkSse_sinCoeff0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());
    __m128 poly_mask = _mm_castsi128_ps(emm2);
    y2 = _mm_and_ps(poly_mask, y2);
    y = _mm_andnot_ps(poly_mask, y);
    y = _mm_or_ps(y, y2);

    y = _mm_min_ps(y, hkMath_hkSse_floatOne);

    y = _mm_xor_ps(y, sign_bit);

    return y;
}
}  // namespace hkMath
}   // namespace f4m_141a62470

// @f4 0x141a625b0
// hkMath::quadCos   hkssemathfuncs.inl:1415
namespace f4m_141a625c0 {
extern "C" __declspec(align(16)) const float hkMath_hkSse_sinCoeff0[4];
extern "C" const __m128 hkMath_hkSse_sinCoeff1;
extern "C" const __m128 hkMath_hkSse_sinCoeff2;
extern "C" __declspec(align(16)) const float hkMath_hkSse_cosCoeff0[4];
extern "C" const __m128 hkMath_hkSse_cosCoeff1;
extern "C" const __m128 hkMath_hkSse_cosCoeff2;
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 hkMath_hkSse_DP1;
extern "C" const __m128 hkMath_hkSse_DP2;
extern "C" const __m128 hkMath_hkSse_DP3;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" __declspec(align(16)) const float hkMath_hkSse_floatHalf[4];
extern "C" const __m128i hkMath_hkSse_intOne;

namespace hkMath {

// src: PC_PDB_2019 0x141a625c0
__m128 quadCos_141a625c0(const __m128& inX) {
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    emm2 = _mm_sub_epi32(emm2, two);

    __m128i emm0 = _mm_andnot_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = _mm_load_ps(hkMath_hkSse_cosCoeff0);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff1);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff2);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_floatHalf), z);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, hkMath_hkSse_floatOne);

    __m128 y2 = _mm_load_ps(hkMath_hkSse_sinCoeff0);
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

}  // namespace hkMath
}   // namespace f4m_141a625c0

// @f4 0x141a626e0
// hkMath::quadAsin   hkssemathfuncs.inl:1831
namespace f4m_141a626f0 {
// src: hkMath_quadAsin (248 B, weak-key family 6068755f4a10a7ec, 5 open members; members differ only in the
// six polynomial constants, which sit in one 96-byte table per function).
//
// A four-lane evaluation: clamp the input against a shared limit, pick between the delta and the squared
// term with two comparison masks, evaluate a degree-six polynomial in Horner form, blend against sqrt, and
// put the sign lanes back.

extern "C"
{
    extern const __m128 hkMath_hkSse_signMask;   // sign mask
    extern const __m128 hkMath_hkSse_piOver2;   // offset added after the polynomial
    extern const __m128 hkMath_hkSse_floatOne;   // clamp limit
    extern const __m128 hkMath_hkSse_floatHalf;   // delta scale

    extern const __m128 linearLimit_f;   // c0, the first threshold
    extern const __m128 coeff4_f;   // c1
    extern const __m128 coeff3_f;   // c2
    extern const __m128 coeff2_f;   // c3
    extern const __m128 coeff1_f;   // c4
    extern const __m128 coeff0_f;   // c5
}

extern "C" __m128 hkMath_quadAsin(const __m128* apIn)
{
    const __m128 vSign = _mm_and_ps(*apIn, hkMath_hkSse_signMask);
    const __m128 vClamped = _mm_min_ps(hkMath_hkSse_floatOne, _mm_andnot_ps(hkMath_hkSse_signMask, *apIn));
    const __m128 vBelow = _mm_cmplt_ps(vClamped, linearLimit_f);
    const __m128 vDelta = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatOne, vClamped), hkMath_hkSse_floatHalf);
    const __m128 vOver = _mm_cmplt_ps(hkMath_hkSse_floatHalf, vClamped);
    const __m128 vRoot = _mm_or_ps(_mm_and_ps(_mm_sqrt_ps(vDelta), vOver),
                                   _mm_andnot_ps(vOver, vClamped));
    const __m128 vTerm = _mm_or_ps(_mm_and_ps(vOver, vDelta),
                                   _mm_andnot_ps(vOver, _mm_mul_ps(vClamped, vClamped)));

    __m128 vPoly = _mm_mul_ps(coeff4_f, vTerm);
    vPoly = _mm_add_ps(vPoly, coeff3_f);
    vPoly = _mm_mul_ps(vPoly, vTerm);
    vPoly = _mm_add_ps(vPoly, coeff2_f);
    vPoly = _mm_mul_ps(vPoly, vTerm);
    vPoly = _mm_add_ps(vPoly, coeff1_f);
    vPoly = _mm_mul_ps(vPoly, vTerm);
    vPoly = _mm_add_ps(vPoly, coeff0_f);
    vPoly = _mm_mul_ps(vPoly, vTerm);

    vPoly = _mm_mul_ps(vPoly, vRoot);
    vPoly = _mm_add_ps(vPoly, vRoot);

    const __m128 vBlended = _mm_or_ps(_mm_and_ps(vOver, _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(vPoly, vPoly))),
                                      _mm_andnot_ps(vOver, vPoly));
    const __m128 vResult = _mm_or_ps(_mm_and_ps(vBelow, vClamped),
                                     _mm_andnot_ps(vBelow, vBlended));

    return _mm_xor_ps(vResult, vSign);
}
}   // namespace f4m_141a626f0

// @f4 0x141a627e0
// hkMath::quadAcos   hkssemathfuncs.inl:2043
namespace f4m_141a627f0 {
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_piOver2;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128 linearLimit_f;
extern "C" const __m128 coeff4_f;
extern "C" const __m128 coeff3_f;
extern "C" const __m128 coeff2_f;
extern "C" const __m128 coeff1_f;
extern "C" const __m128 coeff0_f;

namespace hkMath {

// src: PC_PDB_2019 0x141a627f0
__m128 quadAcos_141a627f0(__m128 xx) {
    __m128 absx = _mm_andnot_ps(hkMath_hkSse_signMask, xx);
    __m128 sign = _mm_and_ps(xx, hkMath_hkSse_signMask);
    __m128 one = hkMath_hkSse_floatOne;
    absx = _mm_min_ps(one, absx);

    __m128 smallMask = _mm_cmplt_ps(absx, linearLimit_f);
    __m128 half = hkMath_hkSse_floatHalf;
    __m128 t = _mm_mul_ps(_mm_sub_ps(one, absx), half);
    __m128 largeMask = _mm_cmplt_ps(half, absx);
    __m128 s = _mm_sqrt_ps(t);

    __m128 u = _mm_or_ps(_mm_and_ps(s, largeMask), _mm_andnot_ps(largeMask, absx));
    __m128 z = _mm_or_ps(_mm_andnot_ps(largeMask, _mm_mul_ps(absx, absx)), _mm_and_ps(largeMask, t));

    __m128 p = _mm_mul_ps(z, coeff4_f);
    p = _mm_add_ps(p, coeff3_f);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff2_f);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff1_f);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff0_f);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(_mm_mul_ps(p, u), u);

    __m128 halfPi = hkMath_hkSse_piOver2;
    __m128 resLarge = _mm_sub_ps(halfPi, _mm_add_ps(p, p));
    __m128 asinAbs = _mm_or_ps(_mm_and_ps(resLarge, largeMask), _mm_andnot_ps(largeMask, p));
    asinAbs = _mm_or_ps(_mm_andnot_ps(smallMask, asinAbs), _mm_and_ps(smallMask, absx));
    __m128 asinVal = _mm_xor_ps(asinAbs, sign);
    return _mm_sub_ps(halfPi, asinVal);
}

}  // namespace hkMath
}   // namespace f4m_141a627f0

// @f4 0x141a62900
// hkMath::sin   hkssemathfuncs.inl:2110
namespace f4m_141a62910 {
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

__forceinline __m128 quadSinInl_141a62910(const __m128& inX) {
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

// src: PC_PDB_2019 0x141a62910
float sin_141a62910(float r) {
    __m128 rr = _mm_load_ss(&r);
    return _mm_cvtss_f32(hkMath::quadSinInl_141a62910(rr));
}

}  // namespace hkMath
}   // namespace f4m_141a62910

// @f4 0x141a62a50
// hkMath::cos   hkssemathfuncs.inl:2124
namespace f4m_141a62a60 {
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

__forceinline __m128 quadCosInl_141a62a60(const __m128& inX) {
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    emm2 = _mm_sub_epi32(emm2, two);

    __m128i emm0 = _mm_andnot_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);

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

}  // namespace hkMath

// src: PC_PDB_2019 0x141a62a60
namespace hkMath {
float cos_141a62a60(float r) {
    __m128 rr = _mm_load_ss(&r);
    return _mm_cvtss_f32(hkMath::quadCosInl_141a62a60(rr));
}

}  // namespace hkMath
}   // namespace f4m_141a62a60

// @f4 0x141a62b90
// hkMath::asin   hkssemathfuncs.inl:2138
namespace f4m_141a62ba0 {
// Reasoned: Havok's hkMath::hkMath_asin(hkReal), the SSE quadAsin polynomial on lane 0 (the expression set's hkMath_asin
// operator): |x| clamped to 1; near 0 it returns x itself, above 0.5 it uses hkMath_asin(x) = pi/2 - 2*hkMath_asin(sqrt((1-x)/2)),
// otherwise the polynomial in x^2; the sign is put back at the end.

extern const __m128 hkMath_hkSse_signMask;   // sign mask (0x80000000)
extern const __m128 hkMath_hkSse_piOver2;   // pi / 2
extern const __m128 hkMath_hkSse_floatOne;   // 1.0f
extern const __m128 hkMath_hkSse_floatHalf;   // 0.5f
extern const __m128 linearLimit_f;   // linearLimit
extern const __m128 coeff4_f;   // coeff4
extern const __m128 coeff3_f;   // coeff3
extern const __m128 coeff2_f;   // coeff2
extern const __m128 coeff1_f;   // coeff1
extern const __m128 coeff0_f;   // coeff0

namespace hkMath
{
    float hkMath_asin(float r);
}

float hkMath::hkMath_asin(float r)
{
    const __m128 xx = _mm_load_ss(&r);
    const __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, xx);
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, xx);
    x = _mm_min_ps(hkMath_hkSse_floatOne, x);

    const __m128 linearMask = _mm_cmplt_ps(x, linearLimit_f);
    const __m128 z = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatOne, x), hkMath_hkSse_floatHalf);
    const __m128 bigMask = _mm_cmplt_ps(hkMath_hkSse_floatHalf, x);

    const __m128 s = _mm_or_ps(_mm_and_ps(_mm_sqrt_ps(z), bigMask), _mm_andnot_ps(bigMask, x));
    const __m128 z2 = _mm_or_ps(_mm_andnot_ps(bigMask, _mm_mul_ps(x, x)), _mm_and_ps(bigMask, z));

    __m128 poly = _mm_mul_ps(coeff4_f, z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff3_f), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff2_f), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff1_f), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff0_f), z2);
    const __m128 res = _mm_add_ps(_mm_mul_ps(poly, s), s);

    const __m128 big = _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(res, res));
    const __m128 sel = _mm_or_ps(_mm_and_ps(big, bigMask), _mm_andnot_ps(bigMask, res));
    const __m128 result = _mm_or_ps(_mm_andnot_ps(linearMask, sel), _mm_and_ps(linearMask, x));
    return _mm_cvtss_f32(_mm_xor_ps(result, sign));
}
}   // namespace f4m_141a62ba0

// @f4 0x141a62ca0
// hkMath::acos   hkssemathfuncs.inl:2156
namespace f4m_141a62cb0 {
// src: PC_PDB_2019 0x14187a520

extern "C" {
extern const __m128 hkMath_hkSse_signMask;   // 0x80000000 in every lane (sign mask)
extern const __m128 hkMath_hkSse_piOver2;   // pi/2 in every lane
extern const __m128 hkMath_hkSse_floatOne;   // 1.0f in every lane
extern const __m128 hkMath_hkSse_floatHalf;   // 0.5f in every lane
extern const __m128 linearLimit_f;   // linearLimit: below it hkMath_acos(x) == pi/2 - x
extern const __m128 coeff4_f;   // coeff4
extern const __m128 coeff3_f;   // coeff3
extern const __m128 coeff2_f;   // coeff2
extern const __m128 coeff1_f;   // coeff1
extern const __m128 coeff0_f;   // coeff0
}

namespace hkMath {
__m128 hkMath_acos(float r)
{
    __m128 v = _mm_load_ss(&r);                             // the unit homes the float
    __m128 mag = _mm_andnot_ps(hkMath_hkSse_signMask, v);              // |r|
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, v);                // sign bits kept for the end
    __m128 x = _mm_min_ps(hkMath_hkSse_floatOne, mag);                 // clamp magnitude to 1

    __m128 oneMinusX = _mm_sub_ps(hkMath_hkSse_floatOne, x);
    __m128 linear = _mm_cmplt_ps(x, linearLimit_f);            // x inside the linear region
    __m128 t = _mm_mul_ps(oneMinusX, hkMath_hkSse_floatHalf);           // (1 - x) / 2
    __m128 big = _mm_cmplt_ps(hkMath_hkSse_floatHalf, x);               // x > 0.5: halve the angle

    __m128 root = _mm_sqrt_ps(t);
    __m128 arg = _mm_or_ps(_mm_and_ps(root, big), _mm_andnot_ps(big, x));
    __m128 red = _mm_or_ps(_mm_andnot_ps(big, _mm_mul_ps(x, x)), _mm_and_ps(t, big));

    auto poly5 = [](__m128 v, const __m128* c) {                // by value: the callee copies v
        __m128 p = _mm_mul_ps(v, c[0]);
        p = _mm_add_ps(p, c[1]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[2]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[3]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[4]);
        return _mm_mul_ps(p, v);
    };
    __m128 p = poly5(red, &coeff4_f);

    __m128 s = _mm_add_ps(_mm_mul_ps(p, arg), arg);            // arg * (1 + p)
    __m128 wide = _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(s, s)); // pi/2 - 2s

    __m128 asin = _mm_or_ps(_mm_and_ps(wide, big), _mm_andnot_ps(big, s));
    asin = _mm_or_ps(_mm_andnot_ps(linear, asin), _mm_and_ps(x, linear));
    asin = _mm_xor_ps(asin, sign);

    return _mm_sub_ps(hkMath_hkSse_piOver2, asin);                    // hkMath_acos = pi/2 - asin
}
} // namespace hkMath
}   // namespace f4m_141a62cb0

// @f4 0x141a62de0
// hkbCompiledExpressionSet::hkbCompiledExpressionSet   hkbcompiledexpressionset.cpp:117
namespace f4m_141a62df0 {
// Stand-in layouts for the Havok classes this constructor initialises.
// hkbCompiledExpressionSet is 56 bytes with hkReferencedObject as its base at 0;
// m_rpn and m_expressionToRpnIndex are the two 24-byte array fields at 0x10 and
// 0x20, and m_numExpressions is the byte at 0x30.
typedef unsigned int hkUint32;

class hkReferencedObject
{
public:
    hkUint32 m_referenceCounterAndFlags;

    hkReferencedObject()
    {
        m_referenceCounterAndFlags = 0xffff0001u;
    }

    virtual ~hkReferencedObject();
};

struct hkArray
{
    void* m_data;
    int m_size;
    int m_capacity;

    void init()
    {
        m_capacity = 0x80000000;
        m_data = 0;
    }
};

class hkbCompiledExpressionSet : public hkReferencedObject
{
public:
    hkArray m_rpn;
    hkArray m_expressionToRpnIndex;
    char m_numExpressions;

    hkbCompiledExpressionSet();

    virtual ~hkbCompiledExpressionSet();
};

// src: PC_PDB_2019 0x141a62df0
hkbCompiledExpressionSet::hkbCompiledExpressionSet()
{
    m_rpn.init();
    m_expressionToRpnIndex.init();
    m_numExpressions = 0;
    m_rpn.m_size = 0;
    m_expressionToRpnIndex.m_size = 0;
}
}   // namespace f4m_141a62df0

// @f4 0x141a64e90
// hkbCompiledExpressionSet::getVariables   hkbcompiledexpressionset.cpp:1348
namespace f4m_141a64ea0 {
// src: PC_PDB_2019 0x141a64ea0
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc; // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class K> struct hkMapOperations;

template <class K, class V, class OPS> class hkMapBase
{
public:
    unsigned int insert(hkMemoryAllocator& alloc, K key, V val);
    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template <class K, class V, class A> class hkPointerMap
{
public:
    void insert(K key, V val) { m_map.insert(A::get(), (unsigned __int64)key, (unsigned __int64)val); }
    hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> > m_map;
};


class hkbCompiledExpressionSet
{
public:
    struct Token
    {
        float m_data;
        signed char m_type;
    };
    void getVariables(hkPointerMap<int, bool, hkContainerHeapAllocator>& variables) const;
    char pad[0x10];
    Token* m_rpn;    // 0x10
    int m_rpnSize;   // 0x18
};

void hkbCompiledExpressionSet::getVariables(hkPointerMap<int, bool, hkContainerHeapAllocator>& variables) const
{
    const int numTokens = m_rpnSize;
    for (int i = 0; i < numTokens; i++)
    {
        if (m_rpn[i].m_type == 3)
            variables.insert((int)m_rpn[i].m_data, true);
    }
}
}   // namespace f4m_141a64ea0

// @f4 0x141a65250
// hkbCompiledExpressionSet::getNextOperatorToken   hkbcompiledexpressionset.cpp:966
namespace f4m_141a65260 {
template <typename ENUM, typename STORAGE>
class hkEnum
{
public:
    hkEnum& operator=(ENUM e)
    {
        m_storage = static_cast<STORAGE>(e);
        return *this;
    }

    operator ENUM() const
    {
        return static_cast<ENUM>(m_storage);
    }

    STORAGE m_storage;
};

class hkStringBuf
{
public:
    const char* cString() const { return m_data; }
    char* m_data;
};

class hkbCompiledExpressionSet
{
public:
    struct Token
    {
        enum TokenType
        {
            TOKEN_TYPE_NONE = 0,
            TOKEN_TYPE_OPERATOR = 1,
            TOKEN_TYPE_NUMBER = 2,
            TOKEN_TYPE_VARIABLE_INDEX = 3,
            TOKEN_TYPE_OPENING_PAREN = 4,
            TOKEN_TYPE_CLOSING_PAREN = 5,
            TOKEN_TYPE_COMMA = 6,
            TOKEN_TYPE_CHARACTER_PROPERTY_INDEX = 7
        };

        enum Operator
        {
            OP_NOP = 0,
            OP_RAND01 = 1,
            OP_LOGICAL_NOT = 2,
            OP_UNARY_MINUS = 3,
            OP_UNARY_PLUS = 4,
            OP_SIN = 5,
            OP_COS = 6,
            OP_ASIN = 7,
            OP_ACOS = 8,
            OP_SQRT = 9,
            OP_FABS = 10,
            OP_CEIL = 11,
            OP_FLOOR = 12,
            OP_SQRTINV = 13,
            OP_MUL = 14,
            OP_DIV = 15,
            OP_ADD = 16,
            OP_SUB = 17,
            OP_LOGICAL_OR = 18,
            OP_LOGICAL_AND = 19,
            OP_EQ = 20,
            OP_NEQ = 21,
            OP_LT = 22,
            OP_GT = 23,
            OP_LEQ = 24,
            OP_GEQ = 25,
            OP_POW = 26,
            OP_MAX2 = 27,
            OP_MIN2 = 28,
            OP_RANDRANGE = 29,
            OP_ATAN2_APPROX = 30,
            OP_CLAMP = 31,
            OP_MOD = 32
        };

        float m_data;
        hkEnum<TokenType, signed char> m_type;
        hkEnum<Operator, signed char> m_operator;
    };

private:
    bool isTokenFunction(Token::Operator op);
    int getFunctionArgumentCount(Token::Operator op);
    bool getNextOperatorToken(const hkStringBuf& expression, Token& token, int& currIndex, const Token& previousToken);
};

// src: PC_PDB_2019 0x141a65260
bool hkbCompiledExpressionSet::getNextOperatorToken(const hkStringBuf& expression, Token& token, int& currIndex, const Token& previousToken)
{
    const char* s = expression.cString() + currIndex;
    switch (*s)
    {
    case '!':
        if (s[1] == '=')
        {
            token.m_operator = Token::OP_NEQ;
            ++currIndex;
        }
        else
        {
            token.m_operator = Token::OP_LOGICAL_NOT;
        }
        break;

    case '*':
        token.m_operator = Token::OP_MUL;
        break;

    case '/':
        token.m_operator = Token::OP_DIV;
        break;

    case '%':
        token.m_operator = Token::OP_MOD;
        break;

    case '+':
        {
            const Token* __restrict prev = &previousToken;
            if (prev->m_type != Token::TOKEN_TYPE_NONE &&
                (prev->m_type != Token::TOKEN_TYPE_OPERATOR ||
                 (isTokenFunction(prev->m_operator) && getFunctionArgumentCount(prev->m_operator) == 0)) &&
                prev->m_type != Token::TOKEN_TYPE_OPENING_PAREN &&
                prev->m_type != Token::TOKEN_TYPE_COMMA)
            {
                token.m_operator = Token::OP_ADD;
            }
            else
            {
                token.m_operator = Token::OP_UNARY_PLUS;
            }
        }
        break;

    case '-':
        {
            const Token* __restrict prev = &previousToken;
            if (prev->m_type != Token::TOKEN_TYPE_NONE &&
                (prev->m_type != Token::TOKEN_TYPE_OPERATOR ||
                 (isTokenFunction(prev->m_operator) && getFunctionArgumentCount(prev->m_operator) == 0)) &&
                prev->m_type != Token::TOKEN_TYPE_OPENING_PAREN &&
                prev->m_type != Token::TOKEN_TYPE_COMMA)
            {
                token.m_operator = Token::OP_SUB;
            }
            else
            {
                token.m_operator = Token::OP_UNARY_MINUS;
            }
        }
        break;

    case '|':
        if (s[1] == '|')
        {
            token.m_operator = Token::OP_LOGICAL_OR;
            ++currIndex;
        }
        else
        {
            return false;
        }
        break;

    case '&':
        if (s[1] == '&')
        {
            token.m_operator = Token::OP_LOGICAL_AND;
            ++currIndex;
        }
        else
        {
            return false;
        }
        break;

    case '=':
        if (s[1] == '=')
        {
            token.m_operator = Token::OP_EQ;
            ++currIndex;
        }
        else
        {
            return false;
        }
        break;

    case '<':
        if (s[1] == '=')
        {
            token.m_operator = Token::OP_LEQ;
            ++currIndex;
        }
        else
        {
            token.m_operator = Token::OP_LT;
        }
        break;

    case '>':
        if (s[1] == '=')
        {
            token.m_operator = Token::OP_GEQ;
            ++currIndex;
        }
        else
        {
            token.m_operator = Token::OP_GT;
        }
        break;
    }

    token.m_type = Token::TOKEN_TYPE_OPERATOR;
    ++currIndex;
    return true;
}
}   // namespace f4m_141a65260

// @f4 0x141a654a0
// hkbCompiledExpressionSet::getNextFunctionOperatorToken   hkbcompiledexpressionset.cpp:1111
namespace f4m_141a654b0 {
class hkStringBuf;
struct StrBufView {
  const char *m_data;
  int m_size;
};
extern const char *hkString_strStr(const char *haystack, const char *needle);
extern int hkString_strLen(const char *src);

struct FunctionOpStruct {
  const char *functionName;
  signed char m_operator;
};
extern FunctionOpStruct hkbCompiledExpressionSet_m_functionOps[27];

struct TokenX {
  float m_data;
  signed char m_type;
  signed char m_operator;
};

class hkbCompiledExpressionSet {
public:
  bool getNextFunctionOperatorToken(const hkStringBuf &exprBuf, TokenX &token, int &currIndex);
private:
  bool isNextCharacterOperand(const hkStringBuf &expression, int currIndex);
};

// src: PC_PDB_2019 0x141a654b0
bool hkbCompiledExpressionSet::getNextFunctionOperatorToken(const hkStringBuf &exprBuf, TokenX &token, int &currIndex)
{
  const StrBufView &expression = *reinterpret_cast<const StrBufView *>(&exprBuf);
  token.m_type = 1;
  for (int i = 0; i < 27; i++) {
    const char *p = hkString_strStr(expression.m_data + currIndex, hkbCompiledExpressionSet_m_functionOps[i].functionName);
    if (p && p == expression.m_data + currIndex) {
      int idx = currIndex + hkString_strLen(hkbCompiledExpressionSet_m_functionOps[i].functionName);
      while (idx < (expression.m_size - 1) && expression.m_data[idx] == 32) idx++;
      if (!isNextCharacterOperand(exprBuf, idx)) {
        token.m_operator = hkbCompiledExpressionSet_m_functionOps[i].m_operator;
        currIndex = idx;
        return true;
      }
    }
  }
  return false;
}
}   // namespace f4m_141a654b0

// @f4 0x141a656e0
// hkbCompiledExpressionSet::isNextCharacterOperand   hkbcompiledexpressionset.cpp:1278
namespace f4m_141a656f0 {
extern void* DAT_14383e230;
extern "C" void* hkString_strStr(void* context, uint8_t* bytes);

struct StringData_141a656f0
{
    uint8_t* unk00;
    uint32_t length;
};

bool hkbCompiledExpressionSet_isNextCharacterOperand(void* self, const StringData_141a656f0* data, int32_t index)
{
    int32_t limit = (int32_t)data->length - 2;
    if (index > limit)
        return false;

    uint8_t ch = data->unk00[index];
    uint8_t bytes[2];
    bytes[1] = 0;
    bytes[0] = ch;

    uint8_t temp = (uint8_t)(ch - 0x28);
    if ((temp & 0xfa) != 0 || ch == 0x2d)
    {
        void* context = DAT_14383e230;
        if (hkString_strStr(context, bytes) == 0)
            return true;
    }
    return false;
}
}   // namespace f4m_141a656f0

// @f4 0x141a65740
// hkbCompiledExpressionSet::isOperatorLeftAssociative   hkbcompiledexpressionset.cpp:1227
namespace f4m_141a65750 {
// src: PC_PDB_2019 0x141a65750
class hkbCompiledExpressionSet
{
private:
    class Token
    {
    public:
        enum Operator
        {
            OP_NONE,          // 0
            OP_1,             // 1
            OP_NOT,           // 2
            OP_MINUS,         // 3
            OP_PLUS,          // 4
            OP_5,             // 5
            OP_6,             // 6
            OP_7,             // 7
            OP_8,             // 8
            OP_9,             // 9
            OP_10,            // 10
            OP_11,            // 11
            OP_12,            // 12
            OP_13,            // 13
            OP_MULTIPLY,      // 14
            OP_DIVIDE,        // 15
            OP_POSITIVE,      // 16
            OP_NEGATIVE,      // 17
            OP_OR,            // 18
            OP_AND,           // 19
            OP_EQUAL,         // 20
            OP_NOT_EQUAL,     // 21
            OP_LESS,          // 22
            OP_GREATER,       // 23
            OP_LESS_EQUAL,    // 24
            OP_GREATER_EQUAL, // 25
            OP_26,            // 26
            OP_27,            // 27
            OP_28,            // 28
            OP_29,            // 29
            OP_30,            // 30
            OP_31,            // 31
            OP_MODULO,        // 32
            OP_33,            // 33
            OP_34,            // 34
            OP_35,            // 35
            OP_36,            // 36
            OP_37,            // 37
            OP_38,            // 38
            OP_39,            // 39
            OP_40,            // 40
            OP_41,            // 41
            OP_42,            // 42
            OP_43             // 43
        };
    };

    bool isOperatorLeftAssociative(Token::Operator op);
};

bool hkbCompiledExpressionSet::isOperatorLeftAssociative(Token::Operator op)
{
    switch (op)
    {
    case Token::OP_1:
    case Token::OP_NOT:
    case Token::OP_MINUS:
    case Token::OP_PLUS:
    case Token::OP_5:
    case Token::OP_6:
    case Token::OP_7:
    case Token::OP_8:
    case Token::OP_9:
    case Token::OP_10:
    case Token::OP_11:
    case Token::OP_12:
    case Token::OP_13:
    case Token::OP_26:
    case Token::OP_27:
    case Token::OP_28:
    case Token::OP_29:
    case Token::OP_30:
    case Token::OP_31:
    case Token::OP_33:
    case Token::OP_34:
    case Token::OP_35:
    case Token::OP_36:
    case Token::OP_37:
    case Token::OP_38:
    case Token::OP_39:
    case Token::OP_40:
    case Token::OP_41:
    case Token::OP_42:
    case Token::OP_43:
        return false;

    case Token::OP_MULTIPLY:
    case Token::OP_DIVIDE:
    case Token::OP_POSITIVE:
    case Token::OP_NEGATIVE:
    case Token::OP_OR:
    case Token::OP_AND:
    case Token::OP_EQUAL:
    case Token::OP_NOT_EQUAL:
    case Token::OP_LESS:
    case Token::OP_GREATER:
    case Token::OP_LESS_EQUAL:
    case Token::OP_GREATER_EQUAL:
    case Token::OP_MODULO:
        return true;

    }
    return false;
}
}   // namespace f4m_141a65750

// @f4 0x141a657b0
// hkbCompiledExpressionSet::isTokenFunction   hkbcompiledexpressionset.cpp:1298
namespace f4m_141a657c0 {
bool hkbCompiledExpressionSet_isTokenFunction(unsigned int, int formType)
{
    if ((unsigned int)formType > 0x2b)
        return false;
    if (formType == 1 || (formType >= 5 && formType <= 13) ||
        (formType >= 26 && formType <= 31) || (formType >= 33 && formType <= 43))
        return true;
    return false;
}
}   // namespace f4m_141a657c0

// @f4 0x141a657e0
// hkbCompiledExpressionSet::getPrecedence   hkbcompiledexpressionset.cpp:1175
namespace f4m_141a657f0 {
class hkbCompiledExpressionSet {
public:
  struct Token {
    enum Operator {
      OP_NOP,
      OP_RAND01,
      OP_LOGICAL_NOT,
      OP_UNARY_MINUS,
      OP_UNARY_PLUS,
      OP_SIN,
      OP_COS,
      OP_ASIN,
      OP_ACOS,
      OP_SQRT,
      OP_FABS,
      OP_CEIL,
      OP_FLOOR,
      OP_SQRTINV,
      OP_MUL,
      OP_DIV,
      OP_ADD,
      OP_SUB,
      OP_LOGICAL_OR,
      OP_LOGICAL_AND,
      OP_EQ,
      OP_NEQ,
      OP_LT,
      OP_GT,
      OP_LEQ,
      OP_GEQ,
      OP_POW,
      OP_MAX2,
      OP_MIN2,
      OP_RANDRANGE,
      OP_ATAN2APPROX,
      OP_CLAMP,
      OP_MOD,
      OP_DEG2RAD,
      OP_RAD2DEG,
      OP_COSD,
      OP_SIND,
      OP_ACOSD,
      OP_ASIND,
      OP_ATAN2APPROXD,
      OP_SIGN,
      OP_LERP,
      OP_CLERP,
      OP_COND
    };
  };

  int getPrecedence(Token::Operator op);
};

// src: PC_PDB_2019 0x141a657f0
int hkbCompiledExpressionSet::getPrecedence(Token::Operator op) {
  switch (op) {
  case Token::OP_RAND01:
  case Token::OP_SIN:
  case Token::OP_COS:
  case Token::OP_ASIN:
  case Token::OP_ACOS:
  case Token::OP_SQRT:
  case Token::OP_FABS:
  case Token::OP_CEIL:
  case Token::OP_FLOOR:
  case Token::OP_SQRTINV:
  case Token::OP_POW:
  case Token::OP_MAX2:
  case Token::OP_MIN2:
  case Token::OP_RANDRANGE:
  case Token::OP_ATAN2APPROX:
  case Token::OP_CLAMP:
  case Token::OP_DEG2RAD:
  case Token::OP_RAD2DEG:
  case Token::OP_COSD:
  case Token::OP_SIND:
  case Token::OP_ACOSD:
  case Token::OP_ASIND:
  case Token::OP_ATAN2APPROXD:
  case Token::OP_SIGN:
  case Token::OP_LERP:
  case Token::OP_CLERP:
  case Token::OP_COND:
    return 6;
  case Token::OP_LOGICAL_NOT:
  case Token::OP_UNARY_MINUS:
  case Token::OP_UNARY_PLUS:
    return 5;
  case Token::OP_MUL:
  case Token::OP_DIV:
  case Token::OP_MOD:
    return 4;
  case Token::OP_ADD:
  case Token::OP_SUB:
    return 3;
  case Token::OP_LOGICAL_OR:
  case Token::OP_LOGICAL_AND:
    return 2;
  case Token::OP_EQ:
  case Token::OP_NEQ:
  case Token::OP_LT:
  case Token::OP_GT:
  case Token::OP_LEQ:
  case Token::OP_GEQ:
    return 1;
  default:
    return -1;
  }
}
}   // namespace f4m_141a657f0

// @f4 0x141a65880
// hkbCompiledExpressionSet::getFunctionArgumentCount   hkbcompiledexpressionset.cpp:1306
namespace f4m_141a65890 {
int hkbCompiledExpressionSet_getFunctionArgumentCount(uint8_t *self,int a1)
{
    switch(a1) {
    case 1:
        return 0;
    default:
        return -1;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 0xb:
    case 0xc:
    case 0xd:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x28:
        return 1;
    case 0x1a:
    case 0x1b:
    case 0x1c:
    case 0x1d:
    case 0x1e:
    case 0x27:
        return 2;
    case 0x1f:
    case 0x29:
    case 0x2b:
        return 3;
    case 0x2a:
        return 5;
    }
}
}   // namespace f4m_141a65890

// @f4 0x141a65910
// getVariableValue   hkbcompiledexpressionset.cpp:550
namespace f4m_141a65920 {
// getVariableValue_f // src: reasoned -- hkbCompiledExpressionSet expression token evaluator
typedef struct {
    char pad[4];
    signed char m_type; // +4
    char pad2[1];       // stride 6
} Tok;

typedef struct {
    void* pad[2];
    int* m_intData;     // +0x10
    char pad2[0x18];    // +0x18..+0x2f
    void** m_ptrData;   // +0x30
} Holder;
float getVariableValue_f(Tok** a0, Holder const* a1, int const* a2, int a3)
{
    Holder const* h = a1;
    long long idx = a3;
    int n = a2[idx];
    signed char type = (*a0)[idx].m_type;

    switch (type) {
    case 0: { bool b = h->m_intData[n] != 0; return (float)b; }
    case 1: return (float)*(signed char const*)&h->m_intData[n];
    case 2: return (float)*(short const*)&h->m_intData[n];
    case 3: return (float)h->m_intData[n];
    case 4: { float f; memcpy(&f, &h->m_intData[n], 4); return f; }
    case 5: {
        long long vi = h->m_intData[n];
        if (h->m_ptrData[vi] == 0) return 0.0f;
        return 1.0f;
    }
    default: return 0.0f;
    }
}
}   // namespace f4m_141a65920
