#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x142035590
// hkMath::quadAtan   hkssemathfuncs.inl:490
namespace f4m_1420355a0 {
// hkMath SSE constants (not in the symbol map; bound by address).
extern __declspec(align(16)) const int hkMath_hkSse_signMask[4];  // hkSse_signMask
extern __declspec(align(16)) const int hkMath_hkSse_piOver2[4];  // hkSse_piOver2
extern __declspec(align(16)) const int hkMath_hkSse_floatOne[4];  // hkSse_floatOne
extern __declspec(align(16)) const int hkMath_hkSse_floatTwo[4];  // hkSse_floatTwo

// quadAtan's polynomial coefficients (function-local statics a1..e0 in the SDK).
extern __declspec(align(16)) const int a1_f[4];  // a1
extern __declspec(align(16)) const int a0_f[4];  // a0
extern __declspec(align(16)) const int b1_f[4];  // b1
extern __declspec(align(16)) const int b0_f[4];  // b0
extern __declspec(align(16)) const int d1_f[4];  // d1
extern __declspec(align(16)) const int d0_f[4];  // d0
extern __declspec(align(16)) const int e1_f[4];  // e1
extern __declspec(align(16)) const int e0_f[4];  // e0

namespace hkMath {
    __forceinline __m128 __cdecl quadReciprocal(const __m128& r)
    {
        const __m128 rb = _mm_rcp_ps(r);
        const __m128 rbr = _mm_mul_ps(r, rb);
        const __m128 d = _mm_sub_ps(*(__m128*)hkMath_hkSse_floatTwo, rbr);
        return _mm_mul_ps(rb, d);
    }

    // Another out-of-line copy of quadAtan (the shared map gives that name to 0x141803180).
    __m128 __cdecl quadAtan_1420355a0(const __m128& inX);
}

// src: PC_PDB_2019 0x1420355a0
__m128 __cdecl hkMath::quadAtan_1420355a0(const __m128& inX)
{
    __m128 x = inX;

    __m128 sign = _mm_and_ps(*(__m128*)hkMath_hkSse_signMask, x);
    __m128 xabs = _mm_andnot_ps(*(__m128*)hkMath_hkSse_signMask, x);

    __m128 inv_x = hkMath::quadReciprocal(x);
    inv_x = _mm_xor_ps(inv_x, *(__m128*)hkMath_hkSse_signMask);

    __m128 select = _mm_cmpgt_ps(xabs, *(__m128*)hkMath_hkSse_floatOne);

    sign = _mm_or_ps(sign, *(__m128*)hkMath_hkSse_piOver2);
    __m128 bias = _mm_and_ps(sign, select);

    x = _mm_or_ps(_mm_andnot_ps(select, x), _mm_and_ps(select, inv_x));

    __m128 z = _mm_mul_ps(x, x);
    __m128 zm = _mm_mul_ps(z, x);
    bias = _mm_add_ps(bias, x);

    __m128 y = _mm_add_ps(_mm_mul_ps(z, *(__m128*)a1_f), *(__m128*)a0_f);
    __m128 z0 = _mm_add_ps(z, *(__m128*)b1_f);
    __m128 z1 = _mm_add_ps(z, *(__m128*)d1_f);
    __m128 z2 = _mm_add_ps(z, *(__m128*)e1_f);
    __m128 y0 = _mm_add_ps(_mm_mul_ps(z0, z), *(__m128*)b0_f);
    __m128 y1 = _mm_add_ps(_mm_mul_ps(z1, z), *(__m128*)d0_f);
    __m128 y2 = _mm_add_ps(_mm_mul_ps(z2, z), *(__m128*)e0_f);
    y = _mm_mul_ps(zm, y);
    y0 = _mm_mul_ps(y1, y0);
    y2 = _mm_mul_ps(y, y2);
    y0 = _mm_add_ps(_mm_mul_ps(y0, y2), bias);

    return y0;
}
}   // namespace f4m_1420355a0

// @f4 0x142035800
// hkMath::quadCos   hkssemathfuncs.inl:1415
namespace f4m_142035810 {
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

// src: PC_PDB_2019 0x142035810
__m128 quadCos_142035810(const __m128& inX) {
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
}   // namespace f4m_142035810

// @f4 0x142035930
// hkMath::quadSinCos   hkssemathfuncs.inl:1721
namespace f4m_142035940 {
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

// src: PC_PDB_2019 0x142035940
void quadSinCos_142035940(__m128 inX, __m128& s, __m128& c) {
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
}   // namespace f4m_142035940

// @f4 0x142035ab0
// hkMath::quadAsin   hkssemathfuncs.inl:1831
namespace f4m_142035ac0 {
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
}   // namespace f4m_142035ac0

// @f4 0x142035bb0
// hkMath::quadAcos   hkssemathfuncs.inl:2043
namespace f4m_142035bc0 {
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

// src: PC_PDB_2019 0x142035bc0
__m128 quadAcos_142035bc0(__m128 xx) {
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
}   // namespace f4m_142035bc0

// @f4 0x142035cd0
// hkMath::cos   hkssemathfuncs.inl:2124
namespace f4m_142035ce0 {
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

__forceinline __m128 quadCosInl_142035ce0(const __m128& inX) {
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

// src: PC_PDB_2019 0x142035ce0
namespace hkMath {
float cos_142035ce0(float r) {
    __m128 rr = _mm_load_ss(&r);
    return _mm_cvtss_f32(hkMath::quadCosInl_142035ce0(rr));
}

}  // namespace hkMath
}   // namespace f4m_142035ce0

// @f4 0x142035e10
// hkMath::asin   hkssemathfuncs.inl:2138
namespace f4m_142035e20 {
extern "C" {
extern const __m128 hkMath_hkSse_floatOne;   // one
extern const __m128 hkMath_hkSse_floatHalf;   // half
extern const __m128 hkMath_hkSse_signMask;   // sign bits
extern const __m128 hkMath_hkSse_piOver2;   // halfPi
extern const __m128 linearLimit_f;   // linearLimit
extern const __m128 coeff4_f;   // coeff4
extern const __m128 coeff3_f;   // coeff3
extern const __m128 coeff2_f;   // coeff2
extern const __m128 coeff1_f;   // coeff1
extern const __m128 coeff0_f;   // coeff0
}

// src: PC_PDB_2019 0x142035e20
namespace hkMath {

float hkMath_asin(float r)
{
    __m128 const rv = _mm_load_ss(&r);
    __m128 const neg = _mm_and_ps(hkMath_hkSse_signMask, rv);
    __m128 const absr = _mm_andnot_ps(hkMath_hkSse_signMask, rv);

    __m128 const t = _mm_min_ps(hkMath_hkSse_floatOne, absr);
    __m128 const lin = _mm_cmplt_ps(t, linearLimit_f);
    __m128 const v = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatOne, t), hkMath_hkSse_floatHalf);
    __m128 const root = _mm_sqrt_ps(v);
    __m128 const branch = _mm_cmplt_ps(hkMath_hkSse_floatHalf, t);

    __m128 const u = _mm_or_ps(_mm_and_ps(root, branch), _mm_andnot_ps(branch, t));
    __m128 const w = _mm_or_ps(_mm_andnot_ps(branch, _mm_mul_ps(t, t)), _mm_and_ps(branch, v));

    __m128 p = _mm_mul_ps(coeff4_f, w);
    p = _mm_add_ps(p, coeff3_f);
    p = _mm_mul_ps(p, w);
    p = _mm_add_ps(p, coeff2_f);
    p = _mm_mul_ps(p, w);
    p = _mm_add_ps(p, coeff1_f);
    p = _mm_mul_ps(p, w);
    p = _mm_add_ps(p, coeff0_f);
    p = _mm_mul_ps(p, w);
    p = _mm_mul_ps(p, u);
    p = _mm_add_ps(p, u);

    __m128 const other = _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(p, p));
    __m128 res = _mm_or_ps(_mm_and_ps(other, branch), _mm_andnot_ps(branch, p));
    res = _mm_or_ps(_mm_andnot_ps(lin, res), _mm_and_ps(lin, t));
    return _mm_cvtss_f32(_mm_xor_ps(res, neg));
}

} // namespace hkMath
}   // namespace f4m_142035e20

// @f4 0x142035f20
// hkMath::acos   hkssemathfuncs.inl:2156
namespace f4m_142035f30 {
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
}   // namespace f4m_142035f30

// @f4 0x142036050
// hkaLookAtIkSolver::solve   hkalookatiksolver.cpp:17
namespace f4m_142036060 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS

// src: Havok 2014.1.0 SDK, Animation/Animation/Ik/LookAt/hkaLookAtIkSolver.h
class hkaLookAtIkSolver : public hkReferencedObject
{
  public:
    struct Setup
    {
        hkVector4f m_fwdLS;         // 0x00
        hkVector4f m_eyePositionLS; // 0x10
        hkVector4f m_limitAxisMS;   // 0x20
        float m_limitAngle;         // 0x30
    };
    struct RangeLimits
    {
        float m_limitAngleUp;    // 0x00
        float m_limitAngleDown;  // 0x04
        float m_limitAngleLeft;  // 0x08
        float m_limitAngleRight; // 0x0c
        hkVector4f m_upAxisMS;   // 0x10
    };
    static hkBool solve(const Setup &setup, const hkVector4f &targetMS, float gain,
                        hkQsTransformf &boneModelSpaceInOut, const RangeLimits *range);
    static void sphericalFromCartesian(hkVector4f &cartesianInSphericalOut);
    static void cartesianFromSpherical(hkVector4f &sphericalInCartesianOut);
};

// src: PC_PDB_2019 0x142036060
// Q14: Keep the two YZX products separate to preserve the operand order.
// The eye offset and the local forward direction define the eye plane.
static __forceinline hkVector4f eyeNormal(const hkVector4f &eyePosLS, const hkVector4f &fwdEye)
{
    hkVector4f perp;
    hkVector4f forwardYzx;
    forwardYzx.setPermutation<hkVectorPermutation::YZXW>(fwdEye);
    hkVector4f eyeYzx;
    eyeYzx.setPermutation<hkVectorPermutation::YZXW>(eyePosLS);
    hkVector4f negative;
    negative.setMul(eyePosLS, forwardYzx);
    hkVector4f positive;
    positive.setMul(eyeYzx, fwdEye);
    hkVector4f delta;
    delta.setSub(positive, negative);
    perp.setPermutation<hkVectorPermutation::YZXW>(delta);
    return perp;
}

hkBool hkaLookAtIkSolver::solve(const Setup &setup, const hkVector4f &targetMS, float gain,
                                hkQsTransformf &boneModelSpaceInOut, const RangeLimits *range)
{
    hkSimdFloat32 limitAngle = hkSimdFloat32::fromFloat(setup.m_limitAngle);
    if (range != 0)
    {
        hkSimdFloat32 limit;
        limitAngle.setFromFloat(range->m_limitAngleLeft);

        limitAngle.setAbs(limitAngle);
        limit.setFromFloat(range->m_limitAngleRight);
        limit.setAbs(limit);
        limitAngle.setMax(limitAngle, limit);
        limit.setFromFloat(range->m_limitAngleUp);
        limit.setAbs(limit);
        limitAngle.setMax(limitAngle, limit);
        limit.setFromFloat(range->m_limitAngleDown);
        limit.setAbs(limit);
        limitAngle.setMax(limitAngle, limit);
    }

    hkBool result = true;
    hkSimdFloat32 zero;
    zero.setZero();

    hkVector4f vec;
    vec.setSub(targetMS, boneModelSpaceInOut.m_translation);
    {
        const hkSimdFloat32 targetDist = vec.normalizeWithLength<3>();

        const hkVector4f &limitAxis = setup.m_limitAxisMS;
        if (limitAxis.dot<3>(vec) < hkSimdFloat32::fromFloat(hkMath::cos(limitAngle.getReal())))
        {
            hkVector4f cross;
            cross.setCross(limitAxis, vec);
            cross.normalize<3>();
            hkQuaternionf q;
            q.setAxisAngle(cross, limitAngle);
            result = false;

            // Rotate the limit axis onto the cone boundary. The three terms below
            // carry half the rotated vector until the final doubling.
            const hkVector4f &imag = q.getImag();
            hkVector4f imagYzx;
            imagYzx.setPermutation<hkVectorPermutation::YZXW>(imag);
            hkVector4f dirYzx;
            dirYzx.setPermutation<hkVectorPermutation::YZXW>(limitAxis);
            const hkSimdFloat32 dot = imag.dot<3>(limitAxis);
            hkVector4f axial;
            axial.setMul(imag, dot);
            const hkSimdFloat32 real = q.m_vec.getComponent<3>();
            const hkSimdFloat32 factor = real * real - hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
            hkVector4f positive;
            positive.setMul(dirYzx, imag);
            hkVector4f radial;
            radial.setMul(limitAxis, factor);
            hkVector4f negative;
            negative.setMul(imagYzx, limitAxis);
            hkVector4f axisCross;
            axisCross.setSub(positive, negative);
            axisCross.setPermutation<hkVectorPermutation::YZXW>(axisCross);
            hkVector4f lateral;
            lateral.setMul(axisCross, real);
            vec.setAdd(radial, axial);
            vec.add(lateral);
            vec.add(vec);
        }

        if (range)
        {
            hkVector4f side;
            // Save the direction for the comparison after the range clamp.
            const hkVector4f unclampedVec = vec;
            hkVector4f upAxis;
            upAxis.load<4, HK_IO_SIMD_ALIGNED>(&range->m_upAxisMS(0));
            side.setCross(upAxis, limitAxis);
            hkMatrix3f frame;
            frame.setCols(limitAxis, side, upAxis);

            hkVector4f limitedVec;
            hkMatrix3f inverse;
            inverse._setTranspose(frame);
            limitedVec._setRotatedDir(inverse, vec);
            sphericalFromCartesian(limitedVec);
            hkVector4f maxAngles;
            maxAngles.set(3.40282e+38f, range->m_limitAngleLeft, range->m_limitAngleUp, 0.0f);
            hkVector4f minAngles;
            minAngles.set(-3.40282e+38f, range->m_limitAngleRight, range->m_limitAngleDown, 0.0f);
            limitedVec.setMin(limitedVec, maxAngles);
            limitedVec.setMax(limitedVec, minAngles);
            cartesianFromSpherical(limitedVec);

            vec._setRotatedDir(frame, limitedVec);
            if (!vec.allEqual<3>(unclampedVec, hkSimdFloat32(1e-3f)))
            {
                result = false;
            }
        }

        {
            hkVector4f fwdMS;
            hkQuaternionf qCorrection;
            {
                auto bodyOrientation = boneModelSpaceInOut.m_rotation;
                fwdMS._setRotatedDir(bodyOrientation, setup.m_fwdLS);
            }

            {
                hkVector4f crossCorrection;
                crossCorrection.setCross(fwdMS, vec);
                hkSimdFloat32 sinAngle = crossCorrection.normalizeWithLength<3>();
                hkSimdFloat32 angle = hkSimdFloat32::fromFloat(hkMath::asin(sinAngle.getReal()) * gain);
                hkSimdFloat32 magnitude;
                magnitude.setAbs(sinAngle);
                if (magnitude < hkSimdFloat32::fromFloat(1e-6f))
                {
                    qCorrection.setIdentity();
                }
                else
                {
                    qCorrection.setAxisAngle(crossCorrection, angle);
                }
            }

            const hkVector4f &eyePosLS = setup.m_eyePositionLS;
            if (eyePosLS.lengthSquared<3>() > zero)
            {
                const hkVector4f &fwdEye = setup.m_fwdLS;
                hkVector4f perp;
                perp = eyeNormal(eyePosLS, fwdEye);
                perp.normalize<3>();
                perp.setCross(perp, fwdEye);
                perp.normalize<3>();
                const hkSimdFloat32 eyeDist = perp.dot<3>(eyePosLS) * perp.lengthInverse<3>();

                // Retain the expanded expression when correcting for the eye offset.
                const hkSimdFloat32 targetDist2 = targetDist * targetDist;
                const hkSimdFloat32 eyeDist2 = eyeDist * eyeDist;
                hkSimdFloat32 diff2;
                diff2.setSub(targetDist2, eyeDist2);
                diff2.setAbs(diff2);
                const hkSimdFloat32 side = diff2.sqrt();
                const hkSimdFloat32 side2 = side * side;
                hkSimdFloat32 sum;
                sum = -hkSimdFloat32::getConstant<HK_QUADREAL_2>() * targetDist2 * side2 +
                      hkSimdFloat32::getConstant<HK_QUADREAL_2>() * side2 * eyeDist2 +
                      targetDist2 * targetDist2 +
                      hkSimdFloat32::getConstant<HK_QUADREAL_2>() * targetDist2 * eyeDist2 + side2 * side2 +
                      eyeDist2 * eyeDist2;
                sum.setAbs(sum);
                const hkSimdFloat32 invTwo = hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
                const hkSimdFloat32 radius = sum.sqrt() * invTwo / side;
                hkSimdFloat32 cosEye = eyeDist / radius;
                cosEye.setClamped(cosEye, hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>(),
                                  hkSimdFloat32::getConstant<HK_QUADREAL_1>());
                hkSimdFloat32 origin;
                origin.setZero();
                const hkVector4fComparison validRadius = radius.notEqual(origin);
                hkSimdFloat32 eyeAngle;
                eyeAngle.setFromFloat(hkMath::acos(cosEye.getReal()));
                eyeAngle.zeroIfFalse(validRadius);
                const hkQuaternionf eyeOrientation = boneModelSpaceInOut.m_rotation;
                hkVector4f eyeMS;
                eyeMS._setRotatedDir(eyeOrientation, eyePosLS);
                hkVector4f axis;
                axis.setCross(fwdMS, eyeMS);
                axis.normalize<3>();
                hkQuaternionf q;
                q.setAxisAngle(axis, -eyeAngle);
                qCorrection.setMul(qCorrection, q);
            }

            boneModelSpaceInOut.m_rotation.setMul(qCorrection, boneModelSpaceInOut.m_rotation);
        }
    }
    return result;
}
}   // namespace f4m_142036060

// @f4 0x142036ec0
// hkaLookAtIkSolver::sphericalFromCartesian   hkalookatiksolver.cpp:251
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatOne")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
#pragma push_macro("hkSse_pi")
#pragma push_macro("hkSse_piOver2")
#pragma push_macro("hkSse_signMask")
namespace f4m_142036ed0 {
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_pi hkMath_hkSse_pi
#define hkSse_piOver2 hkMath_hkSse_piOver2
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define g_vectorfConstants g_vectorfConstants_f

class hkaLookAtIkSolver {
public:
  static void sphericalFromCartesian(hkVector4f &cartesianInSphericalOut);
};

// src: PC_PDB_2019 0x142036ed0
void hkaLookAtIkSolver::sphericalFromCartesian(
    hkVector4f &cartesianInSphericalOut) {
  const hkSimdFloat32 epsilon = hkSimdFloat32::fromFloat(0.0001f);
  hkSimdFloat32 radius = cartesianInSphericalOut.length<3>();
  if (radius < epsilon) {
    cartesianInSphericalOut.setZero();
    return;
  }
  hkSimdFloat32 x = cartesianInSphericalOut.getComponent<0>();
  hkSimdFloat32 y = cartesianInSphericalOut.getComponent<1>();
  hkSimdFloat32 elevation = hkSimdFloat32::fromFloat(hkMath::asin(
      (cartesianInSphericalOut.getComponent<2>() / radius).getReal()));
  hkSimdFloat32 azimuth = hkVector4UtilImpl<hkFloat32>::atan2(y, x);
  cartesianInSphericalOut.set(radius, azimuth, elevation,
                              hkSimdFloat32::getConstant<HK_QUADREAL_0>());
}
}   // namespace f4m_142036ed0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatOne")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
#pragma pop_macro("hkSse_pi")
#pragma pop_macro("hkSse_piOver2")
#pragma pop_macro("hkSse_signMask")
