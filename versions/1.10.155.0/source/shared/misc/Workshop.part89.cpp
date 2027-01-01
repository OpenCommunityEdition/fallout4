#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1401edec0
// hkMath::acos   hkssemathfuncs.inl:2156
namespace f4m_1401eded0 {
extern __m128 hkMath_hkSse_signMask;
extern __m128 hkMath_hkSse_floatOne;
extern __m128 hkMath_hkSse_floatHalf;
extern __m128 hkMath_hkSse_piOver2;
extern __m128 linearLimit_f;
extern __m128 coeff4_f;
extern __m128 coeff3_f;
extern __m128 coeff2_f;
extern __m128 coeff1_f;
extern __m128 coeff0_f;

// Scalar inverse-trigonometric approximation computed in vector registers.
float hkMath_acos(float value)
{
    __m128 input = _mm_load_ss(&value);
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, input);
    __m128 magnitude = _mm_andnot_ps(hkMath_hkSse_signMask, input);
    __m128 clamped = _mm_min_ps(hkMath_hkSse_floatOne, magnitude);
    __m128 remainder = _mm_sub_ps(hkMath_hkSse_floatOne, clamped);
    __m128 small = _mm_cmplt_ps(clamped, linearLimit_f);
    __m128 halved = _mm_mul_ps(remainder, hkMath_hkSse_floatHalf);
    __m128 large = _mm_cmplt_ps(hkMath_hkSse_floatHalf, clamped);
    __m128 root = _mm_sqrt_ps(halved);
    __m128 maskedRoot = _mm_and_ps(root, large);
    __m128 maskedClamped = _mm_andnot_ps(large, clamped);
    __m128 base = _mm_or_ps(maskedRoot, maskedClamped);
    __m128 square = _mm_mul_ps(clamped, clamped);
    __m128 maskedSquare = _mm_andnot_ps(large, square);
    __m128 maskedHalved = _mm_and_ps(large, halved);
    __m128 arg = _mm_or_ps(maskedSquare, maskedHalved);
    __m128 poly = _mm_mul_ps(arg, coeff4_f);
    poly = _mm_add_ps(poly, coeff3_f);
    poly = _mm_mul_ps(poly, arg);
    poly = _mm_add_ps(poly, coeff2_f);
    poly = _mm_mul_ps(poly, arg);
    poly = _mm_add_ps(poly, coeff1_f);
    poly = _mm_mul_ps(poly, arg);
    poly = _mm_add_ps(poly, coeff0_f);
    poly = _mm_mul_ps(poly, arg);
    __m128 scaled = _mm_mul_ps(poly, base);
    __m128 biased = _mm_add_ps(scaled, base);
    __m128 doubled = _mm_add_ps(biased, biased);
    __m128 reflected = _mm_sub_ps(hkMath_hkSse_piOver2, doubled);
    __m128 maskedReflected = _mm_and_ps(reflected, large);
    __m128 maskedBiased = _mm_andnot_ps(large, biased);
    __m128 result = _mm_or_ps(maskedReflected, maskedBiased);
    __m128 maskedResult = _mm_andnot_ps(small, result);
    __m128 maskedClampedSmall = _mm_and_ps(small, clamped);
    result = _mm_or_ps(maskedResult, maskedClampedSmall);
    result = _mm_xor_ps(result, sign);
    result = _mm_sub_ps(hkMath_hkSse_piOver2, result);
    return _mm_cvtss_f32(result);
}
}   // namespace f4m_1401eded0
