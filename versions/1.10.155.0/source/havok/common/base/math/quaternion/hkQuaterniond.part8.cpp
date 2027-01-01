#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141aac220
// hkMath::twoSin   hkssemathfuncs.inl:1294
namespace f4m_141aac230 {
// src: PC_PDB_2019 0x141aac230
// Body: hkPlanarPrelude.h, transcribed against the pack's data symbols.

extern "C" {
extern const __m128i hkMath_hkSse_intOne[1];
extern const __m128d hkMath_hkSse_D_sinCoeff0[1];
extern const __m128d hkMath_hkSse_D_sinCoeff1[1];
extern const __m128d hkMath_hkSse_D_sinCoeff2[1];
extern const __m128d hkMath_hkSse_D_sinCoeff3[1];
extern const __m128d hkMath_hkSse_D_sinCoeff4[1];
extern const __m128d hkMath_hkSse_D_sinCoeff5[1];
extern const __m128d hkMath_hkSse_D_cosCoeff0[1];
extern const __m128d hkMath_hkSse_D_cosCoeff1[1];
extern const __m128d hkMath_hkSse_D_cosCoeff2[1];
extern const __m128d hkMath_hkSse_D_cosCoeff3[1];
extern const __m128d hkMath_hkSse_D_cosCoeff4[1];
extern const __m128d hkMath_hkSse_D_cosCoeff5[1];
extern const __m128d hkMath_hkSse_D_fourOverPi[1];
extern const __m128d hkMath_hkSse_D_DP1[1];
extern const __m128d hkMath_hkSse_D_DP2[1];
extern const __m128d hkMath_hkSse_D_DP3[1];
extern const __m128d hkMath_hkSse_doubleHalf[1];
extern const __m128d hkMath_hkSse_doubleOne[1];
extern const __m128d hkMath_hkSse_D_signMask[1];
}

namespace hkMath {

__m128d twoSin(const __m128d& inX)
{

	__m128d x = _mm_andnot_pd( *(__m128d*)hkMath_hkSse_D_signMask, inX);
	__m128d sign_bit = _mm_and_pd( *(__m128d*)hkMath_hkSse_D_signMask, inX);


	__m128d y = _mm_mul_pd(x, *(__m128d*)hkMath_hkSse_D_fourOverPi);

	__m128i one = *(__m128i*)hkMath_hkSse_intOne;
	__m128i two = _mm_add_epi32(one,one);
	__m128i four = _mm_add_epi32(two,two);

	__m128i emm2 = _mm_cvttpd_epi32(y);

	emm2 = _mm_add_epi32(emm2, one);
	emm2 = _mm_andnot_si128(one, emm2);
	y = _mm_cvtepi32_pd(emm2);

	__m128i emm0 = _mm_and_si128(emm2, four);
	emm0 = _mm_slli_epi32(emm0, 29);
	emm0 = _mm_move_epi64(emm0);
	emm0 = _mm_shuffle_epi32(emm0, (((1) << 6) | ((3) << 4) | ((0) << 2) | ((2))));
	__m128d swap_sign_bit = _mm_castsi128_pd(emm0);
	sign_bit = _mm_xor_pd(sign_bit, swap_sign_bit);



	__m128d xmm1 = *(__m128d*)hkMath_hkSse_D_DP1;
	__m128d xmm2 = *(__m128d*)hkMath_hkSse_D_DP2;
	__m128d xmm3 = *(__m128d*)hkMath_hkSse_D_DP3;
	xmm1 = _mm_mul_pd(y, xmm1);
	xmm2 = _mm_mul_pd(y, xmm2);
	xmm3 = _mm_mul_pd(y, xmm3);
	x = _mm_add_pd(x, xmm1);
	x = _mm_add_pd(x, xmm2);
	x = _mm_add_pd(x, xmm3);

	__m128d z = _mm_mul_pd(x,x);


	y = *(__m128d*)hkMath_hkSse_D_cosCoeff0;
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)hkMath_hkSse_D_cosCoeff1);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)hkMath_hkSse_D_cosCoeff2);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)hkMath_hkSse_D_cosCoeff3);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)hkMath_hkSse_D_cosCoeff4);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)hkMath_hkSse_D_cosCoeff5);
	y = _mm_mul_pd(y, z);
	y = _mm_mul_pd(y, z);
	__m128d tmp = _mm_mul_pd(z, *(__m128d*)hkMath_hkSse_doubleHalf);
	y = _mm_sub_pd(y, tmp);
	y = _mm_add_pd(y, *(__m128d*)hkMath_hkSse_doubleOne);


	__m128d y2 = *(__m128d*)hkMath_hkSse_D_sinCoeff0;
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)hkMath_hkSse_D_sinCoeff1);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)hkMath_hkSse_D_sinCoeff2);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)hkMath_hkSse_D_sinCoeff3);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)hkMath_hkSse_D_sinCoeff4);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)hkMath_hkSse_D_sinCoeff5);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_mul_pd(y2, x);
	y2 = _mm_add_pd(y2, x);








	emm2 = _mm_and_si128(emm2, two);
	emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());
	emm2 = _mm_shuffle_epi32(emm2, (((1) << 6) | ((1) << 4) | ((0) << 2) | ((0))));
	__m128d poly_mask = _mm_castsi128_pd(emm2);
	y2 = _mm_and_pd(poly_mask, y2);
	y = _mm_andnot_pd(poly_mask, y);
	y = _mm_or_pd(y,y2);

	y = _mm_min_pd(y, *(__m128d*)hkMath_hkSse_doubleOne);


	y = _mm_xor_pd(y, sign_bit);

	return y;
}
}  // namespace hkMath
}   // namespace f4m_141aac230

// @f4 0x141aac3f0
// hkMath::twoCos   hkssemathfuncs.inl:1509
namespace f4m_141aac400 {
// src: PC_PDB_2019 0x141aac400
// Body: hkPlanarPrelude.h, transcribed against the pack's data symbols.

extern "C" {
extern const __m128i hkMath_hkSse_intOne[1];
extern const __m128d hkMath_hkSse_D_sinCoeff0[1];
extern const __m128d hkMath_hkSse_D_sinCoeff1[1];
extern const __m128d hkMath_hkSse_D_sinCoeff2[1];
extern const __m128d hkMath_hkSse_D_sinCoeff3[1];
extern const __m128d hkMath_hkSse_D_sinCoeff4[1];
extern const __m128d hkMath_hkSse_D_sinCoeff5[1];
extern const __m128d hkMath_hkSse_D_cosCoeff0[1];
extern const __m128d hkMath_hkSse_D_cosCoeff1[1];
extern const __m128d hkMath_hkSse_D_cosCoeff2[1];
extern const __m128d hkMath_hkSse_D_cosCoeff3[1];
extern const __m128d hkMath_hkSse_D_cosCoeff4[1];
extern const __m128d hkMath_hkSse_D_cosCoeff5[1];
extern const __m128d hkMath_hkSse_D_fourOverPi[1];
extern const __m128d hkMath_hkSse_D_DP1[1];
extern const __m128d hkMath_hkSse_D_DP2[1];
extern const __m128d hkMath_hkSse_D_DP3[1];
extern const __m128d hkMath_hkSse_doubleHalf[1];
extern const __m128d hkMath_hkSse_doubleOne[1];
extern const __m128d hkMath_hkSse_D_signMask[1];
}

namespace hkMath {

__m128d twoCos(const __m128d& inX)
{

	__m128d x = _mm_andnot_pd( *(__m128d*)hkMath_hkSse_D_signMask, inX);


	__m128d y = _mm_mul_pd(x, *(__m128d*)hkMath_hkSse_D_fourOverPi);

	__m128i one = *(__m128i*)hkMath_hkSse_intOne;
	__m128i two = _mm_add_epi32(one,one);
	__m128i four = _mm_add_epi32(two,two);

	__m128i emm2 = _mm_cvttpd_epi32(y);

	emm2 = _mm_add_epi32(emm2, one);
	emm2 = _mm_andnot_si128(one, emm2);
	y = _mm_cvtepi32_pd(emm2);
	emm2 = _mm_sub_epi32(emm2, two);

	__m128i emm0 = _mm_andnot_si128(emm2, four);
	emm0 = _mm_slli_epi32(emm0, 29);
	emm0 = _mm_move_epi64(emm0);
	emm0 = _mm_shuffle_epi32(emm0, (((1) << 6) | ((3) << 4) | ((0) << 2) | ((2))));
	__m128d sign_bit = _mm_castsi128_pd(emm0);



	__m128d xmm1 = *(__m128d*)hkMath_hkSse_D_DP1;
	__m128d xmm2 = *(__m128d*)hkMath_hkSse_D_DP2;
	__m128d xmm3 = *(__m128d*)hkMath_hkSse_D_DP3;
	xmm1 = _mm_mul_pd(y, xmm1);
	xmm2 = _mm_mul_pd(y, xmm2);
	xmm3 = _mm_mul_pd(y, xmm3);
	x = _mm_add_pd(x, xmm1);
	x = _mm_add_pd(x, xmm2);
	x = _mm_add_pd(x, xmm3);

	__m128d z = _mm_mul_pd(x,x);


	y = *(__m128d*)hkMath_hkSse_D_cosCoeff0;
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)hkMath_hkSse_D_cosCoeff1);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)hkMath_hkSse_D_cosCoeff2);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)hkMath_hkSse_D_cosCoeff3);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)hkMath_hkSse_D_cosCoeff4);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)hkMath_hkSse_D_cosCoeff5);
	y = _mm_mul_pd(y, z);
	y = _mm_mul_pd(y, z);
	__m128d tmp = _mm_mul_pd(z, *(__m128d*)hkMath_hkSse_doubleHalf);
	y = _mm_sub_pd(y, tmp);
	y = _mm_add_pd(y, *(__m128d*)hkMath_hkSse_doubleOne);


	__m128d y2 = *(__m128d*)hkMath_hkSse_D_sinCoeff0;
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)hkMath_hkSse_D_sinCoeff1);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)hkMath_hkSse_D_sinCoeff2);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)hkMath_hkSse_D_sinCoeff3);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)hkMath_hkSse_D_sinCoeff4);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)hkMath_hkSse_D_sinCoeff5);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_mul_pd(y2, x);
	y2 = _mm_add_pd(y2, x);








	emm2 = _mm_and_si128(emm2, two);
	emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());
	emm2 = _mm_shuffle_epi32(emm2, (((1) << 6) | ((1) << 4) | ((0) << 2) | ((0))));
	__m128d poly_mask = _mm_castsi128_pd(emm2);
	y2 = _mm_and_pd(poly_mask, y2);
	y = _mm_andnot_pd(poly_mask, y);
	y = _mm_or_pd(y,y2);

	y = _mm_min_pd(y, *(__m128d*)hkMath_hkSse_doubleOne);


	y = _mm_xor_pd(y, sign_bit);

	return y;
}
}  // namespace hkMath
}   // namespace f4m_141aac400

// @f4 0x141aac5a0
// hkMath::twoSinCos   hkssemathfuncs.inl:1611
namespace f4m_141aac5b0 {
// src: PC_PDB_2019 0x141aac5b0
// Body: hkPlanarPrelude.h, transcribed against the pack's data symbols.

extern "C" {
extern const __m128i hkMath_hkSse_intOne[1];
extern const __m128d hkMath_hkSse_D_sinCoeff0[1];
extern const __m128d hkMath_hkSse_D_sinCoeff1[1];
extern const __m128d hkMath_hkSse_D_sinCoeff2[1];
extern const __m128d hkMath_hkSse_D_sinCoeff3[1];
extern const __m128d hkMath_hkSse_D_sinCoeff4[1];
extern const __m128d hkMath_hkSse_D_sinCoeff5[1];
extern const __m128d hkMath_hkSse_D_cosCoeff0[1];
extern const __m128d hkMath_hkSse_D_cosCoeff1[1];
extern const __m128d hkMath_hkSse_D_cosCoeff2[1];
extern const __m128d hkMath_hkSse_D_cosCoeff3[1];
extern const __m128d hkMath_hkSse_D_cosCoeff4[1];
extern const __m128d hkMath_hkSse_D_cosCoeff5[1];
extern const __m128d hkMath_hkSse_D_fourOverPi[1];
extern const __m128d hkMath_hkSse_D_DP1[1];
extern const __m128d hkMath_hkSse_D_DP2[1];
extern const __m128d hkMath_hkSse_D_DP3[1];
extern const __m128d hkMath_hkSse_doubleHalf[1];
extern const __m128d hkMath_hkSse_doubleOne[1];
extern const __m128d hkMath_hkSse_D_signMask[1];
}

namespace hkMath {

void twoSinCos(const __m128d& inX, __m128d& s, __m128d& c)
{

	__m128d x = _mm_andnot_pd( *(__m128d*)hkMath_hkSse_D_signMask, inX);
	__m128d sign_bit_sin = _mm_and_pd( *(__m128d*)hkMath_hkSse_D_signMask, inX);


	__m128d y = _mm_mul_pd(x, *(__m128d*)hkMath_hkSse_D_fourOverPi);

	__m128i one = *(__m128i*)hkMath_hkSse_intOne;
	__m128i two = _mm_add_epi32(one,one);
	__m128i four = _mm_add_epi32(two,two);

	__m128i emm2 = _mm_cvttpd_epi32(y);

	emm2 = _mm_add_epi32(emm2, one);
	emm2 = _mm_andnot_si128(one, emm2);
	y = _mm_cvtepi32_pd(emm2);

	__m128i emm4 = emm2;
	emm4 = _mm_sub_epi32(emm4, two);
	emm4 = _mm_andnot_si128(emm4, four);
	emm4 = _mm_slli_epi32(emm4, 29);
	emm4 = _mm_move_epi64(emm4);
	emm4 = _mm_shuffle_epi32(emm4, (((1) << 6) | ((3) << 4) | ((0) << 2) | ((2))));
	__m128d sign_bit_cos = _mm_castsi128_pd(emm4);


	__m128i emm0 = _mm_and_si128(emm2, four);
	emm0 = _mm_slli_epi32(emm0, 29);
	emm0 = _mm_move_epi64(emm0);
	emm0 = _mm_shuffle_epi32(emm0, (((1) << 6) | ((3) << 4) | ((0) << 2) | ((2))));
	sign_bit_sin = _mm_xor_pd(sign_bit_sin, _mm_castsi128_pd(emm0));



	__m128d xmm1 = *(__m128d*)hkMath_hkSse_D_DP1;
	__m128d xmm2 = *(__m128d*)hkMath_hkSse_D_DP2;
	__m128d xmm3 = *(__m128d*)hkMath_hkSse_D_DP3;
	xmm1 = _mm_mul_pd(y, xmm1);
	xmm2 = _mm_mul_pd(y, xmm2);
	xmm3 = _mm_mul_pd(y, xmm3);
	x = _mm_add_pd(x, xmm1);
	x = _mm_add_pd(x, xmm2);
	x = _mm_add_pd(x, xmm3);

	__m128d z = _mm_mul_pd(x,x);


	y = *(__m128d*)hkMath_hkSse_D_cosCoeff0;
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)hkMath_hkSse_D_cosCoeff1);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)hkMath_hkSse_D_cosCoeff2);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)hkMath_hkSse_D_cosCoeff3);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)hkMath_hkSse_D_cosCoeff4);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *(__m128d*)hkMath_hkSse_D_cosCoeff5);
	y = _mm_mul_pd(y, z);
	y = _mm_mul_pd(y, z);
	__m128d tmp = _mm_mul_pd(z, *(__m128d*)hkMath_hkSse_doubleHalf);
	y = _mm_sub_pd(y, tmp);
	y = _mm_add_pd(y, *(__m128d*)hkMath_hkSse_doubleOne);


	__m128d y2 = *(__m128d*)hkMath_hkSse_D_sinCoeff0;
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)hkMath_hkSse_D_sinCoeff1);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)hkMath_hkSse_D_sinCoeff2);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)hkMath_hkSse_D_sinCoeff3);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)hkMath_hkSse_D_sinCoeff4);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *(__m128d*)hkMath_hkSse_D_sinCoeff5);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_mul_pd(y2, x);
	y2 = _mm_add_pd(y2, x);


	emm2 = _mm_and_si128(emm2, two);
	emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());
	emm2 = _mm_shuffle_epi32(emm2, (((1) << 6) | ((1) << 4) | ((0) << 2) | ((0))));
	__m128d poly_mask = _mm_castsi128_pd(emm2);


	__m128d ysin2 = _mm_and_pd(poly_mask, y2);
	__m128d ysin1 = _mm_andnot_pd(poly_mask, y);
	y2 = _mm_sub_pd(y2,ysin2);
	y = _mm_sub_pd(y, ysin1);

	xmm1 = _mm_add_pd(ysin1,ysin2);
	xmm2 = _mm_add_pd(y,y2);


	xmm1 = _mm_min_pd(xmm1, *(__m128d*)hkMath_hkSse_doubleOne);
	xmm2 = _mm_min_pd(xmm2, *(__m128d*)hkMath_hkSse_doubleOne);


	s = _mm_xor_pd(xmm1, sign_bit_sin);
	c = _mm_xor_pd(xmm2, sign_bit_cos);
}
}  // namespace hkMath
}   // namespace f4m_141aac5b0

// @f4 0x141aac7c0
// hkMath::twoAsin   hkssemathfuncs.inl:1908
namespace f4m_141aac7d0 {
// src: PC_PDB_2019 0x141aac7d0
// Body: hkPlanarPrelude.h, transcribed against the pack's data symbols.

extern "C" {
extern const __m128d hkMath_hkSse_D_piOver4[1];
extern const __m128d hkMath_hkSse_doubleOne[1];
extern const __m128d hkMath_hkSse_D_signMask[1];
extern const __m128d linearLimit_f[1];
extern const __m128d limit_f[1];
extern const __m128d morebits_f[1];
extern const __m128d R0_f[1];
extern const __m128d R1_f[1];
extern const __m128d R2_f[1];
extern const __m128d R3_f[1];
extern const __m128d R4_f[1];
extern const __m128d S1_f[1];
extern const __m128d S2_f[1];
extern const __m128d S3_f[1];
extern const __m128d S4_f[1];
extern const __m128d P0_f[1];
extern const __m128d P1_f[1];
extern const __m128d P2_f[1];
extern const __m128d P3_f[1];
extern const __m128d P4_f[1];
extern const __m128d P5_f[1];
extern const __m128d Q1_f[1];
extern const __m128d Q2_f[1];
extern const __m128d Q3_f[1];
extern const __m128d Q4_f[1];
extern const __m128d Q5_f[1];
}

namespace hkMath {

__m128d twoAsin(const __m128d& xx)
{


	__m128d a = _mm_andnot_pd( *(__m128d*)hkMath_hkSse_D_signMask, xx); a = _mm_min_pd(*(__m128d*)hkMath_hkSse_doubleOne,a);
	__m128d sign = _mm_and_pd(*(__m128d*)hkMath_hkSse_D_signMask, xx);


	__m128d lessLimit = _mm_cmplt_pd(a,*(__m128d*)linearLimit_f);

	__m128d selectGT = _mm_cmpgt_pd(a, *(__m128d*)limit_f);


	__m128d zGT;
	{
		__m128d zz = _mm_sub_pd(*(__m128d*)hkMath_hkSse_doubleOne, a);

		__m128d polR = _mm_mul_pd(*(__m128d*)R0_f, zz);
		polR = _mm_add_pd(polR, *(__m128d*)R1_f);
		polR = _mm_mul_pd(polR, zz);
		polR = _mm_add_pd(polR, *(__m128d*)R2_f);
		polR = _mm_mul_pd(polR, zz);
		polR = _mm_add_pd(polR, *(__m128d*)R3_f);
		polR = _mm_mul_pd(polR, zz);
		polR = _mm_add_pd(polR, *(__m128d*)R4_f);
		polR = _mm_mul_pd(polR, zz);

		__m128d polS = zz;
		polS = _mm_add_pd(polS, *(__m128d*)S1_f);
		polS = _mm_mul_pd(polS, zz);
		polS = _mm_add_pd(polS, *(__m128d*)S2_f);
		polS = _mm_mul_pd(polS, zz);
		polS = _mm_add_pd(polS, *(__m128d*)S3_f);
		polS = _mm_mul_pd(polS, zz);
		polS = _mm_add_pd(polS, *(__m128d*)S4_f);

		__m128d p = _mm_div_pd(polR,polS);
		zz = _mm_sqrt_pd(_mm_add_pd(zz,zz));
		zGT = _mm_sub_pd(*(__m128d*)hkMath_hkSse_D_piOver4, zz);
		zz = _mm_sub_pd(_mm_mul_pd(zz,p),*(__m128d*)morebits_f);
		zGT = _mm_sub_pd(zGT,zz);
		zGT = _mm_add_pd(zGT, *(__m128d*)hkMath_hkSse_D_piOver4);
	}


	__m128d zLT;
	{
		__m128d zz = _mm_mul_pd(a,a);

		__m128d polP = _mm_mul_pd(*(__m128d*)P0_f, zz);
		polP = _mm_add_pd(polP, *(__m128d*)P1_f);
		polP = _mm_mul_pd(polP, zz);
		polP = _mm_add_pd(polP, *(__m128d*)P2_f);
		polP = _mm_mul_pd(polP, zz);
		polP = _mm_add_pd(polP, *(__m128d*)P3_f);
		polP = _mm_mul_pd(polP, zz);
		polP = _mm_add_pd(polP, *(__m128d*)P4_f);
		polP = _mm_mul_pd(polP, zz);
		polP = _mm_add_pd(polP, *(__m128d*)P5_f);
		polP = _mm_mul_pd(polP, zz);

		__m128d polQ = zz;
		polQ = _mm_add_pd(polQ, *(__m128d*)Q1_f);
		polQ = _mm_mul_pd(polQ, zz);
		polQ = _mm_add_pd(polQ, *(__m128d*)Q2_f);
		polQ = _mm_mul_pd(polQ, zz);
		polQ = _mm_add_pd(polQ, *(__m128d*)Q3_f);
		polQ = _mm_mul_pd(polQ, zz);
		polQ = _mm_add_pd(polQ, *(__m128d*)Q4_f);
		polQ = _mm_mul_pd(polQ, zz);
		polQ = _mm_add_pd(polQ, *(__m128d*)Q5_f);

		zLT = _mm_div_pd(polP,polQ);
		zLT = _mm_mul_pd(a,zLT);
		zLT = _mm_add_pd(a,zLT);
	}

	__m128d z;





	z = _mm_or_pd(_mm_andnot_pd(selectGT, zLT),_mm_and_pd(selectGT, zGT));
	z = _mm_or_pd(_mm_andnot_pd(lessLimit, z),_mm_and_pd(lessLimit, a));


	z = _mm_xor_pd(z, sign);

	return z;
}
}  // namespace hkMath
}   // namespace f4m_141aac7d0

// @f4 0x141aac9b0
// hkMath::twoAcos   hkssemathfuncs.inl:2050
namespace f4m_141aac9c0 {
// src: Havok 2014 hkSseMathFuncs.inl hkMath::twoAcos (Common/Base/Math/Functions/Sse/hkSseMathFuncs.inl:2049-2055) -> twoAsin (same file); constants bound by #define to DAT_ addresses
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#define hkSse_D_signMask hkMath_hkSse_D_signMask
#define hkSse_doubleOne hkMath_hkSse_doubleOne
#define hkSse_D_piOver2 hkMath_hkSse_D_piOver2
#define hkSse_D_piOver4 hkMath_hkSse_D_piOver4

__m128d hkMath_twoAcos(const __m128d& xx)
{
	return hkMath::twoAcos(xx);
}
}   // namespace f4m_141aac9c0

// @f4 0x141aacc30
// hkMath::sin   hkssemathfuncs.inl:2116
namespace f4m_141aacc40 {
// src: Havok 2014 hkSseMathFuncs.inl hkMath::sin(hkDouble64) -> twoSin (Common/Base/Math/Functions/Sse/hkSseMathFuncs.inl, twoSin at 1293, wrapper sin(hkDouble64) at 2115-2120); twoSin body comes from the shared hkPlanarPrelude; constants bound by #define to DAT_ addresses
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#define hkSse_D_cosCoeff0 hkMath_hkSse_D_cosCoeff0
#define hkSse_D_cosCoeff1 hkMath_hkSse_D_cosCoeff1
#define hkSse_D_cosCoeff2 hkMath_hkSse_D_cosCoeff2
#define hkSse_D_cosCoeff3 hkMath_hkSse_D_cosCoeff3
#define hkSse_D_cosCoeff4 hkMath_hkSse_D_cosCoeff4
#define hkSse_D_cosCoeff5 hkMath_hkSse_D_cosCoeff5
#define hkSse_D_DP1 hkMath_hkSse_D_DP1
#define hkSse_D_DP2 hkMath_hkSse_D_DP2
#define hkSse_D_DP3 hkMath_hkSse_D_DP3
#define hkSse_D_fourOverPi hkMath_hkSse_D_fourOverPi
#define hkSse_D_signMask hkMath_hkSse_D_signMask
#define hkSse_D_sinCoeff0 hkMath_hkSse_D_sinCoeff0
#define hkSse_D_sinCoeff1 hkMath_hkSse_D_sinCoeff1
#define hkSse_D_sinCoeff2 hkMath_hkSse_D_sinCoeff2
#define hkSse_D_sinCoeff3 hkMath_hkSse_D_sinCoeff3
#define hkSse_D_sinCoeff4 hkMath_hkSse_D_sinCoeff4
#define hkSse_D_sinCoeff5 hkMath_hkSse_D_sinCoeff5
#define hkSse_doubleHalf hkMath_hkSse_doubleHalf
#define hkSse_doubleOne hkMath_hkSse_doubleOne

double hkMath_sin(const double r)
{
	__m128d rr = _mm_load_sd(&r);
	__m128d s = hkMath::twoSin(rr);
	return _mm_cvtsd_f64(s);
}
}   // namespace f4m_141aacc40

// @f4 0x141aace00
// hkMath::cos   hkssemathfuncs.inl:2130
namespace f4m_141aace10 {
// src: Havok 2014 hkSseMathFuncs.inl hkMath::cos(hkDouble64) -> twoCos (Common/Base/Math/Functions/Sse/hkSseMathFuncs.inl:1508, 2129-2134); twoCos body comes from the shared hkPlanarPrelude; constants bound by #define to DAT_ addresses
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#define hkSse_D_cosCoeff0 hkMath_hkSse_D_cosCoeff0
#define hkSse_D_cosCoeff1 hkMath_hkSse_D_cosCoeff1
#define hkSse_D_cosCoeff2 hkMath_hkSse_D_cosCoeff2
#define hkSse_D_cosCoeff3 hkMath_hkSse_D_cosCoeff3
#define hkSse_D_cosCoeff4 hkMath_hkSse_D_cosCoeff4
#define hkSse_D_cosCoeff5 hkMath_hkSse_D_cosCoeff5
#define hkSse_D_DP1 hkMath_hkSse_D_DP1
#define hkSse_D_DP2 hkMath_hkSse_D_DP2
#define hkSse_D_DP3 hkMath_hkSse_D_DP3
#define hkSse_D_fourOverPi hkMath_hkSse_D_fourOverPi
#define hkSse_D_signMask hkMath_hkSse_D_signMask
#define hkSse_D_sinCoeff0 hkMath_hkSse_D_sinCoeff0
#define hkSse_D_sinCoeff1 hkMath_hkSse_D_sinCoeff1
#define hkSse_D_sinCoeff2 hkMath_hkSse_D_sinCoeff2
#define hkSse_D_sinCoeff3 hkMath_hkSse_D_sinCoeff3
#define hkSse_D_sinCoeff4 hkMath_hkSse_D_sinCoeff4
#define hkSse_D_sinCoeff5 hkMath_hkSse_D_sinCoeff5
#define hkSse_doubleHalf hkMath_hkSse_doubleHalf
#define hkSse_doubleOne hkMath_hkSse_doubleOne

double hkMath_cos(const double r)
{
	__m128d rr = _mm_load_sd(&r);
	__m128d s = hkMath::twoCos(rr);
	return _mm_cvtsd_f64(s);
}
}   // namespace f4m_141aace10

// @f4 0x141aacfc0
// hkQuaterniond::setAxisAngle   hkquaterniond.cpp:26
namespace f4m_141aacfd0 {
class hkSimdDouble64
{
public:
    void setFromFloat(const double& x) { m_real = _mm_load1_pd(&x); }

    __m128d m_real;
};

class hkVector4d
{
public:
    __m128d m_quad[2];
};

class hkQuaterniond
{
public:
    void setAxisAngle(const hkVector4d& axis, double angle);
    void setAxisAngle(const hkVector4d& axis, const hkSimdDouble64& angle);
    hkVector4d m_vec;
};

// src: PC_PDB_2019 0x141aacfd0
void hkQuaterniond::setAxisAngle(const hkVector4d& axis, double angle)
{
    hkSimdDouble64 a;
    a.setFromFloat(angle);
    setAxisAngle(axis, a);
}
}   // namespace f4m_141aacfd0

// @f4 0x141aacff0
// hkQuaterniond::setAxisAngle   hkquaterniond.cpp:15
namespace f4m_141aad000 {
extern const __m128i hkMath_hkSse_intOne;
extern const __m128d hkMath_hkSse_D_sinCoeff0;
extern const __m128d hkMath_hkSse_D_sinCoeff1;
extern const __m128d hkMath_hkSse_D_sinCoeff2;
extern const __m128d hkMath_hkSse_D_sinCoeff3;
extern const __m128d hkMath_hkSse_D_sinCoeff4;
extern const __m128d hkMath_hkSse_D_sinCoeff5;
extern const __m128d hkMath_hkSse_D_cosCoeff0;
extern const __m128d hkMath_hkSse_D_cosCoeff1;
extern const __m128d hkMath_hkSse_D_cosCoeff2;
extern const __m128d hkMath_hkSse_D_cosCoeff3;
extern const __m128d hkMath_hkSse_D_cosCoeff4;
extern const __m128d hkMath_hkSse_D_cosCoeff5;
extern const __m128d hkMath_hkSse_D_fourOverPi;
extern const __m128d hkMath_hkSse_D_DP1;
extern const __m128d hkMath_hkSse_D_DP2;
extern const __m128d hkMath_hkSse_D_DP3;
extern const __m128d hkMath_hkSse_doubleHalf;
extern const __m128d hkMath_hkSse_doubleOne;
extern const __m128d hkMath_hkSse_D_signMask;
extern const __m128d DAT_143828a30;

__forceinline static void __cdecl axisSinCos(const __m128d& inX, __m128d& s, __m128d& c)
    {

        __m128d x = _mm_andnot_pd( hkMath_hkSse_D_signMask, inX);
        __m128d sign_bit_sin = _mm_and_pd( hkMath_hkSse_D_signMask, inX);

        __m128d y = _mm_mul_pd(x, hkMath_hkSse_D_fourOverPi);

        __m128i one = hkMath_hkSse_intOne;
        __m128i two = _mm_add_epi32(one,one);
        __m128i four = _mm_add_epi32(two,two);

        __m128i emm2 = _mm_cvttpd_epi32(y);

        emm2 = _mm_add_epi32(emm2, one);
        emm2 = _mm_andnot_si128(one, emm2);
        y = _mm_cvtepi32_pd(emm2);

        __m128i emm4 = emm2;
        emm4 = _mm_sub_epi32(emm4, two);
        emm4 = _mm_andnot_si128(emm4, four);
        emm4 = _mm_slli_epi32(emm4, 29);
        emm4 = _mm_move_epi64(emm4);
        emm4 = _mm_shuffle_epi32(emm4, (((1) << 6) | ((3) << 4) | ((0) << 2) | ((2))));
        __m128d sign_bit_cos = _mm_castsi128_pd(emm4);

        __m128i emm0 = _mm_and_si128(emm2, four);
        emm0 = _mm_slli_epi32(emm0, 29);
        emm0 = _mm_move_epi64(emm0);
        emm0 = _mm_shuffle_epi32(emm0, (((1) << 6) | ((3) << 4) | ((0) << 2) | ((2))));
        sign_bit_sin = _mm_xor_pd(sign_bit_sin, _mm_castsi128_pd(emm0));

        __m128d xmm1 = hkMath_hkSse_D_DP1;
        __m128d xmm2 = hkMath_hkSse_D_DP2;
        __m128d xmm3 = hkMath_hkSse_D_DP3;
        xmm1 = _mm_mul_pd(y, xmm1);
        xmm2 = _mm_mul_pd(y, xmm2);
        xmm3 = _mm_mul_pd(y, xmm3);
        x = _mm_add_pd(x, xmm1);
        x = _mm_add_pd(x, xmm2);
        x = _mm_add_pd(x, xmm3);

        __m128d z = _mm_mul_pd(x,x);

        y = hkMath_hkSse_D_cosCoeff0;
        y = _mm_mul_pd(y, z);
        y = _mm_add_pd(y, hkMath_hkSse_D_cosCoeff1);
        y = _mm_mul_pd(y, z);
        y = _mm_add_pd(y, hkMath_hkSse_D_cosCoeff2);
        y = _mm_mul_pd(y, z);
        y = _mm_add_pd(y, hkMath_hkSse_D_cosCoeff3);
        y = _mm_mul_pd(y, z);
        y = _mm_add_pd(y, hkMath_hkSse_D_cosCoeff4);
        y = _mm_mul_pd(y, z);
        y = _mm_add_pd(y, hkMath_hkSse_D_cosCoeff5);
        y = _mm_mul_pd(y, z);
        y = _mm_mul_pd(y, z);
        __m128d tmp = _mm_mul_pd(z, hkMath_hkSse_doubleHalf);
        y = _mm_sub_pd(y, tmp);
        y = _mm_add_pd(y, hkMath_hkSse_doubleOne);

        __m128d y2 = hkMath_hkSse_D_sinCoeff0;
        y2 = _mm_mul_pd(y2, z);
        y2 = _mm_add_pd(y2, hkMath_hkSse_D_sinCoeff1);
        y2 = _mm_mul_pd(y2, z);
        y2 = _mm_add_pd(y2, hkMath_hkSse_D_sinCoeff2);
        y2 = _mm_mul_pd(y2, z);
        y2 = _mm_add_pd(y2, hkMath_hkSse_D_sinCoeff3);
        y2 = _mm_mul_pd(y2, z);
        y2 = _mm_add_pd(y2, hkMath_hkSse_D_sinCoeff4);
        y2 = _mm_mul_pd(y2, z);
        y2 = _mm_add_pd(y2, hkMath_hkSse_D_sinCoeff5);
        y2 = _mm_mul_pd(y2, z);
        y2 = _mm_mul_pd(y2, x);
        y2 = _mm_add_pd(y2, x);

        emm2 = _mm_and_si128(emm2, two);
        emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());
        emm2 = _mm_shuffle_epi32(emm2, (((1) << 6) | ((1) << 4) | ((0) << 2) | ((0))));
        __m128d poly_mask = _mm_castsi128_pd(emm2);

        __m128d ysin2 = _mm_and_pd(poly_mask, y2);
        __m128d ysin1 = _mm_andnot_pd(poly_mask, y);
        y2 = _mm_sub_pd(y2,ysin2);
        y = _mm_sub_pd(y, ysin1);

        xmm1 = _mm_add_pd(ysin1,ysin2);
        xmm2 = _mm_add_pd(y,y2);

        xmm1 = _mm_min_pd(xmm1, hkMath_hkSse_doubleOne);
        xmm2 = _mm_min_pd(xmm2, hkMath_hkSse_doubleOne);

        s = _mm_xor_pd(xmm1, sign_bit_sin);
        c = _mm_xor_pd(xmm2, sign_bit_cos);
    }

// src: PC_PDB_2019 0x141aad000
void setQuaternionAxisAngle(hkQuaterniond& rotation, hkVector4dParameter axis, hkSimdDouble64Parameter angle)
{
    const hkSimdDouble64 halfAngle = hkSimdDouble64::convert(_mm_mul_pd(angle.m_real, DAT_143828a30));
    hkSimdDouble64 sine, cosine;
    axisSinCos(halfAngle.m_real, sine.m_real, cosine.m_real);
    hkVector4d scaled;
    scaled.setMul(axis, sine);
    rotation.m_vec.setXYZ_W(scaled, cosine);
}
}   // namespace f4m_141aad000

// @f4 0x141aad300
// hkQuaterniond::setFromEulerAngles   hkquaterniond.cpp:86
namespace f4m_141aad310 {
class hkSimdDouble64
{
public:
    explicit hkSimdDouble64(double value)
    {
        m_real = _mm_load1_pd(&value);
    }

    __m128d m_real;
};

struct hkQuadDouble64
{
    __m128d xy;
    __m128d zw;
};

class hkVector4d
{
public:
    hkQuadDouble64 m_quad;
};

class hkQuaterniond
{
public:
    void setFromEulerAngles(double roll, double pitch, double yaw);
    void setFromEulerAngles(const hkSimdDouble64& roll, const hkSimdDouble64& pitch,
                            const hkSimdDouble64& yaw);

    hkVector4d m_vec;
};

// src: PC_PDB_2019 0x141aad310
void hkQuaterniond::setFromEulerAngles(double roll, double pitch, double yaw)
{
    setFromEulerAngles(hkSimdDouble64(roll), hkSimdDouble64(pitch), hkSimdDouble64(yaw));
}
}   // namespace f4m_141aad310

// @f4 0x141aadd80
// hkQuaterniond::set   hkquaterniond.cpp:138
namespace f4m_141aadd90 {
// src: PC_PDB_2019 0x141aadd90


struct __declspec(align(16)) hkVector4d_141aadd90 {
    double m_xy[2];
    double m_zw[2];

    __forceinline const double& at(int32_t i) const {
        return (i < 2) ? m_xy[i] : m_zw[i - 2];
    }
};

struct hkRotationd_141aadd90 {
    hkVector4d_141aadd90 m_col[3];

    __forceinline const double& operator()(int32_t r, int32_t c) const {
        return m_col[c].at(r);
    }
};

struct __declspec(align(32)) hkQuaterniond_141aadd90 {
    __m128d m_xy;
    __m128d m_zw;

    void set_141aadd90(const hkRotationd_141aadd90& r);
};

static __forceinline double sqrt_d_141aadd90(double v) {
    return _mm_cvtsd_f64(_mm_sqrt_sd(_mm_setzero_pd(), _mm_load_sd(&v)));
}

void hkQuaterniond_141aadd90::set_141aadd90(const hkRotationd_141aadd90& r)
{
    double trace = r.m_col[0].m_xy[0] + r.m_col[1].m_xy[1] + r.m_col[2].m_zw[0];
    __declspec(align(32)) double q[4];

    if (trace > 0.0) {
        double s = sqrt_d_141aadd90(trace + 1.0);
        double t = 0.5 / s;
        q[0] = (r.m_col[1].m_zw[0] - r.m_col[2].m_xy[1]) * t;
        q[1] = (r.m_col[2].m_xy[0] - r.m_col[0].m_zw[0]) * t;
        q[2] = (r.m_col[0].m_xy[1] - r.m_col[1].m_xy[0]) * t;
        q[3] = s * 0.5;
    } else {
        const int32_t next[3] = { 1, 2, 0 };
        int32_t i = 0;
        if (r.m_col[1].m_xy[1] > r.m_col[0].m_xy[0]) {
            i = 1;
        }
        if (r.m_col[2].m_zw[0] > r(i, i)) {
            i = 2;
        }
        int32_t j = next[i];
        int32_t k = next[j];

        double s = sqrt_d_141aadd90(r(i, i) - (r(j, j) + r(k, k)) + 1.0);
        double t = 0.5 / s;
        q[i] = s * 0.5;
        q[3] = (r(k, j) - r(j, k)) * t;
        q[j] = (r(j, i) + r(i, j)) * t;
        q[k] = (r(k, i) + r(i, k)) * t;
    }

    m_xy = _mm_load_pd(&q[0]);
    m_zw = _mm_load_pd(&q[2]);
}
}   // namespace f4m_141aadd90

// @f4 0x141aaf220
// hkQuaterniond::getAngleSr   hkquaterniond.cpp:120
namespace f4m_141aaf230 {
extern __declspec(align(16)) const long long linearLimit_f[2];
extern __declspec(align(16)) const long long limit_f[2];
extern __declspec(align(16)) const long long morebits_f[2];
extern __declspec(align(16)) const long long R0_f[2];
extern __declspec(align(16)) const long long R1_f[2];
extern __declspec(align(16)) const long long R2_f[2];
extern __declspec(align(16)) const long long R3_f[2];
extern __declspec(align(16)) const long long R4_f[2];
extern __declspec(align(16)) const long long S1_f[2];
extern __declspec(align(16)) const long long S2_f[2];
extern __declspec(align(16)) const long long S3_f[2];
extern __declspec(align(16)) const long long S4_f[2];
extern __declspec(align(16)) const long long P0_f[2];
extern __declspec(align(16)) const long long P1_f[2];
extern __declspec(align(16)) const long long P2_f[2];
extern __declspec(align(16)) const long long P3_f[2];
extern __declspec(align(16)) const long long P4_f[2];
extern __declspec(align(16)) const long long P5_f[2];
extern __declspec(align(16)) const long long Q1_f[2];
extern __declspec(align(16)) const long long Q2_f[2];
extern __declspec(align(16)) const long long Q3_f[2];
extern __declspec(align(16)) const long long Q4_f[2];
extern __declspec(align(16)) const long long Q5_f[2];
extern __declspec(align(16)) const long long hkMath_hkSse_doubleOne[2];
extern __declspec(align(16)) const long long hkMath_hkSse_D_signMask[2];
extern __declspec(align(16)) const long long hkMath_hkSse_D_piOver4[2];
extern __declspec(align(16)) const long long hkMath_hkSse_D_piOver2[2];

struct hkSimdDouble64 {
    __m128d m_real;
    __forceinline hkSimdDouble64 abs() const {
        hkSimdDouble64 r;
        r.m_real = _mm_castsi128_pd(_mm_srli_epi64(_mm_slli_epi64(_mm_castpd_si128(m_real), 1), 1));
        return r;
    }
};

struct hkVector4d {
    __m128d xy;
    __m128d zw;
    __forceinline hkSimdDouble64 getComponent3() const {
        hkSimdDouble64 r;
        r.m_real = _mm_unpackhi_pd(zw, zw);
        return r;
    }
};

static __forceinline __m128d twoAsin(__m128d xx)
{
    __m128d a = _mm_andnot_pd(*(const __m128d*)hkMath_hkSse_D_signMask, xx);
    a = _mm_min_pd(*(const __m128d*)hkMath_hkSse_doubleOne, a);
    __m128d sign = _mm_and_pd(*(const __m128d*)hkMath_hkSse_D_signMask, xx);
    __m128d lessLimit = _mm_cmplt_pd(a, *(const __m128d*)linearLimit_f);
    __m128d selectGT = _mm_cmpgt_pd(a, *(const __m128d*)limit_f);

    __m128d zGT;
    {
        __m128d zz = _mm_sub_pd(*(const __m128d*)hkMath_hkSse_doubleOne, a);
        __m128d polR = _mm_mul_pd(*(const __m128d*)R0_f, zz);
        polR = _mm_add_pd(polR, *(const __m128d*)R1_f);
        polR = _mm_mul_pd(polR, zz);
        polR = _mm_add_pd(polR, *(const __m128d*)R2_f);
        polR = _mm_mul_pd(polR, zz);
        polR = _mm_add_pd(polR, *(const __m128d*)R3_f);
        polR = _mm_mul_pd(polR, zz);
        polR = _mm_add_pd(polR, *(const __m128d*)R4_f);
        polR = _mm_mul_pd(polR, zz);
        __m128d polS = zz;
        polS = _mm_add_pd(polS, *(const __m128d*)S1_f);
        polS = _mm_mul_pd(polS, zz);
        polS = _mm_add_pd(polS, *(const __m128d*)S2_f);
        polS = _mm_mul_pd(polS, zz);
        polS = _mm_add_pd(polS, *(const __m128d*)S3_f);
        polS = _mm_mul_pd(polS, zz);
        polS = _mm_add_pd(polS, *(const __m128d*)S4_f);
        __m128d p = _mm_div_pd(polR, polS);
        zz = _mm_sqrt_pd(_mm_add_pd(zz, zz));
        zGT = _mm_sub_pd(*(const __m128d*)hkMath_hkSse_D_piOver4, zz);
        zz = _mm_sub_pd(_mm_mul_pd(zz, p), *(const __m128d*)morebits_f);
        zGT = _mm_sub_pd(zGT, zz);
        zGT = _mm_add_pd(zGT, *(const __m128d*)hkMath_hkSse_D_piOver4);
    }

    __m128d zLT;
    {
        __m128d zz = _mm_mul_pd(a, a);
        __m128d polP = _mm_mul_pd(*(const __m128d*)P0_f, zz);
        polP = _mm_add_pd(polP, *(const __m128d*)P1_f);
        polP = _mm_mul_pd(polP, zz);
        polP = _mm_add_pd(polP, *(const __m128d*)P2_f);
        polP = _mm_mul_pd(polP, zz);
        polP = _mm_add_pd(polP, *(const __m128d*)P3_f);
        polP = _mm_mul_pd(polP, zz);
        polP = _mm_add_pd(polP, *(const __m128d*)P4_f);
        polP = _mm_mul_pd(polP, zz);
        polP = _mm_add_pd(polP, *(const __m128d*)P5_f);
        polP = _mm_mul_pd(polP, zz);
        __m128d polQ = zz;
        polQ = _mm_add_pd(polQ, *(const __m128d*)Q1_f);
        polQ = _mm_mul_pd(polQ, zz);
        polQ = _mm_add_pd(polQ, *(const __m128d*)Q2_f);
        polQ = _mm_mul_pd(polQ, zz);
        polQ = _mm_add_pd(polQ, *(const __m128d*)Q3_f);
        polQ = _mm_mul_pd(polQ, zz);
        polQ = _mm_add_pd(polQ, *(const __m128d*)Q4_f);
        polQ = _mm_mul_pd(polQ, zz);
        polQ = _mm_add_pd(polQ, *(const __m128d*)Q5_f);
        zLT = _mm_div_pd(polP, polQ);
        zLT = _mm_mul_pd(a, zLT);
        zLT = _mm_add_pd(a, zLT);
    }

    __m128d z = _mm_or_pd(_mm_andnot_pd(selectGT, zLT), _mm_and_pd(selectGT, zGT));
    z = _mm_or_pd(_mm_andnot_pd(lessLimit, z), _mm_and_pd(lessLimit, a));
    return _mm_xor_pd(z, sign);
}

static __forceinline __m128d twoAcos(__m128d xx)
{
    __m128d x = _mm_sub_pd(*(const __m128d*)hkMath_hkSse_D_piOver2, twoAsin(xx));
    return x;
}

struct hkQuaterniond {
    hkVector4d m_vec;
    hkSimdDouble64 getAngleSr() const;
};

// src: PC_PDB_2019 0x141aaf230
hkSimdDouble64 hkQuaterniond::getAngleSr() const
{
    hkSimdDouble64 w = m_vec.getComponent3().abs();
    __m128d acos = twoAcos(w.m_real);
    hkSimdDouble64 r;
    r.m_real = _mm_add_pd(acos, acos);
    return r;
}
}   // namespace f4m_141aaf230

// @f4 0x141aaf4d0
// hkQuaterniond::setFlippedRotation   hkquaterniond.cpp:143
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141aaf4e0 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// src: PC_PDB_2019 0x141aaf4e0
void setQuaterniondFlippedRotation(hkQuaterniond& rotation, hkVector4dParameter axis)
{
    hkVector4d perpendicular;
    hkVector4dUtil::calculatePerpendicularVector(axis, perpendicular);
    perpendicular.normalize<3>();
    perpendicular.setXYZ_0(perpendicular);
    rotation.m_vec = perpendicular;
}
}   // namespace f4m_141aaf4e0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141aaf690
// hkVector4d::getIndexOfMaxAbsComponent<3>   hkvector4d.inl:339
namespace f4m_141aaf6a0 {
#define hkVector4Comparison_maskToLastIndex hkVector4Comparison_maskToLastIndex_f
#define hkVector4dComparison_maskToComparison_2 hkVector4dComparison_maskToComparison
extern "C" __declspec(align(16)) const __int64 hkVector4dComparison_maskToComparison[8];

// src: PC_PDB_2019 0x141aaf6a0

int getIndexOfMaxAbsComponent3(const hkVector4d& vector)
{
    return vector.getIndexOfMaxAbsComponent<3>();
}
}   // namespace f4m_141aaf6a0

// @f4 0x141aaf720
// hkVector4d::getIndexOfMaxComponent<3>   hkvector4d.inl:381
namespace f4m_141aaf730 {
extern "C" const unsigned char hkVector4Comparison_maskToLastIndex_f[16];
extern "C" const __declspec(align(16)) __int64 DAT_142e06b90[2];

struct Quad4d_141aaf730
{
    __m128d xy;
    __m128d zw;
};

struct Cmp4d_141aaf730
{
    Quad4d_141aaf730 m_mask;

    __forceinline void setAnd(const Cmp4d_141aaf730& a, const Cmp4d_141aaf730& b)
    {
        m_mask.xy = _mm_and_pd(a.m_mask.xy, b.m_mask.xy);
        m_mask.zw = _mm_and_pd(a.m_mask.zw, b.m_mask.zw);
    }

    __forceinline void setXyz()
    {
        const __m128d zeros = _mm_setzero_pd();
        const __m128d ones = _mm_castsi128_pd(_mm_cmpeq_epi32(_mm_setzero_si128(), _mm_setzero_si128()));
        (void)zeros;
        m_mask.xy = ones;
        m_mask.zw = _mm_load_pd(reinterpret_cast<const double*>(DAT_142e06b90));
    }

    __forceinline int getIndexOfLastComponentSet() const
    {
        int yx = _mm_movemask_pd(m_mask.xy);
        int wz = _mm_movemask_pd(m_mask.zw);
        int xyzw = yx | (wz << 2);
        return hkVector4Comparison_maskToLastIndex_f[xyzw];
    }
};

struct Vec4d_141aaf730
{
    __declspec(align(32)) Quad4d_141aaf730 m_quad;

    __forceinline __m128d horizontalMax3() const
    {
        const __m128d xy = _mm_max_pd(_mm_shuffle_pd(m_quad.xy, m_quad.xy, 1), m_quad.xy);
        const __m128d xyz = _mm_max_pd(xy, m_quad.zw);
        return _mm_shuffle_pd(xyz, xyz, 0);
    }

    __forceinline void setHorizontalMax3(const Vec4d_141aaf730& v)
    {
        __m128d a = v.horizontalMax3();
        m_quad.xy = a;
        m_quad.zw = a;
    }

    __forceinline Cmp4d_141aaf730 greaterEqual(const Vec4d_141aaf730& a) const
    {
        Cmp4d_141aaf730 comp;
        comp.m_mask.xy = _mm_cmpge_pd(m_quad.xy, a.m_quad.xy);
        comp.m_mask.zw = _mm_cmpge_pd(m_quad.zw, a.m_quad.zw);
        return comp;
    }

    int getIndexOfMaxComponent3() const;
};

// src: PC_PDB_2019 0x141aaf730
int Vec4d_141aaf730::getIndexOfMaxComponent3() const
{
    Vec4d_141aaf730 ma;
    ma.setHorizontalMax3(*this);
    Cmp4d_141aaf730 isMax = greaterEqual(ma);
    Cmp4d_141aaf730 xyzMask;
    xyzMask.setXyz();
    isMax.setAnd(isMax, xyzMask);
    return isMax.getIndexOfLastComponentSet();
}
}   // namespace f4m_141aaf730

// @f4 0x141aafca0
// hkVector4d::_setRotatedDir   hkvector4d.inl:10
namespace f4m_141aafcb0 {
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
void (hkVector4d::*force_emit)(hkQuaterniondParameter, hkVector4dParameter) = &hkVector4d::_setRotatedDir;
}   // namespace f4m_141aafcb0

// @f4 0x141aafdd0
// hkVector4UtilImpl<double>::aCos   hkssevector4util_d.inl:113
namespace f4m_141aafde0 {
#define hkSse_doubleOne hkMath_hkSse_doubleOne
#define hkSse_D_signMask hkMath_hkSse_D_signMask
#define hkSse_D_piOver2 hkMath_hkSse_D_piOver2
#define hkSse_D_piOver4 hkMath_hkSse_D_piOver4
#undef hkSse_doubleOne
#undef hkSse_D_signMask
#undef hkSse_D_piOver2
#undef hkSse_D_piOver4

// src: PC_PDB_2019 0x141aafde0
typedef hkSimdDouble64 (__cdecl *AcosFunction)(hkSimdDouble64Parameter);
extern AcosFunction const hkVector4UtilAcos = &hkVector4UtilImpl<hkDouble64>::aCos;
}   // namespace f4m_141aafde0

// @f4 0x141ab00b0
// hkVector4UtilImpl<double>::calculatePerpendicularVector   hkvector4util.inl:516
namespace f4m_141ab00c0 {
// src: PC_PDB_2019 0x141ab00c0

static auto s_fn = &hkVector4UtilImpl<double>::calculatePerpendicularVector;
extern "C" void* g_ref = &s_fn;
}   // namespace f4m_141ab00c0

// @f4 0x141ab04c0
// hkQuaterniond::setInverseMul   hkquaterniond.inl:148
namespace f4m_141ab04d0 {
void (hkQuaterniond::*force_emit)(hkQuaterniondParameter, hkQuaterniondParameter) = &hkQuaterniond::setInverseMul;
}   // namespace f4m_141ab04d0

// @f4 0x141ab06a0
// hkVector4UtilImpl<double>::sinCos   hkssevector4util_d.inl:66
#pragma push_macro("K")
namespace f4m_141ab06b0 {
extern const __declspec(align(16)) double hkMath_hkSse_D_signMask[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_fourOverPi[2];
extern const __declspec(align(16)) double hkMath_hkSse_intOne[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_DP1[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_DP2[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_DP3[2];
extern const __declspec(align(16)) double hkMath_hkSse_doubleHalf[2];
extern const __declspec(align(16)) double hkMath_hkSse_doubleOne[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_sinCoeff0[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_sinCoeff1[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_sinCoeff2[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_sinCoeff3[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_sinCoeff4[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_sinCoeff5[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_cosCoeff0[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_cosCoeff1[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_cosCoeff2[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_cosCoeff3[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_cosCoeff4[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_cosCoeff5[2];

#define K(n) (*(const __m128d *)n)

struct hkSimdDouble64 {
    __m128d m_real;
};

template <typename T> struct hkVector4UtilImpl;

template <> struct hkVector4UtilImpl<double> {
    static void sinCos(const hkSimdDouble64 &r, hkSimdDouble64 &s, hkSimdDouble64 &c);
};

// src: reasoned name, from the constant pools and the class layout
void hkVector4UtilImpl<double>::sinCos(const hkSimdDouble64 &r, hkSimdDouble64 &s, hkSimdDouble64 &c) {
    const __m128d &inX = r.m_real;
    __m128d x = _mm_andnot_pd(K(hkMath_hkSse_D_signMask), inX);
    __m128d sign_bit_sin = _mm_and_pd(K(hkMath_hkSse_D_signMask), inX);
    __m128d y = _mm_mul_pd(x, K(hkMath_hkSse_D_fourOverPi));

    __m128i one = *(const __m128i *)hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);
    __m128i emm2 = _mm_cvttpd_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_pd(emm2);

    __m128i emm4 = emm2;
    emm4 = _mm_sub_epi32(emm4, two);
    emm4 = _mm_andnot_si128(emm4, four);
    emm4 = _mm_slli_epi32(emm4, 29);
    emm4 = _mm_move_epi64(emm4);
    emm4 = _mm_shuffle_epi32(emm4, _MM_SHUFFLE(1, 3, 0, 2));
    __m128d sign_bit_cos = _mm_castsi128_pd(emm4);

    __m128i emm0 = _mm_and_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);
    emm0 = _mm_move_epi64(emm0);
    emm0 = _mm_shuffle_epi32(emm0, _MM_SHUFFLE(1, 3, 0, 2));
    sign_bit_sin = _mm_xor_pd(sign_bit_sin, _mm_castsi128_pd(emm0));

    __m128d xmm1 = K(hkMath_hkSse_D_DP1);
    __m128d xmm2 = K(hkMath_hkSse_D_DP2);
    __m128d xmm3 = K(hkMath_hkSse_D_DP3);
    xmm1 = _mm_mul_pd(y, xmm1);
    xmm2 = _mm_mul_pd(y, xmm2);
    xmm3 = _mm_mul_pd(y, xmm3);
    x = _mm_add_pd(x, xmm1);
    x = _mm_add_pd(x, xmm2);
    x = _mm_add_pd(x, xmm3);

    __m128d z = _mm_mul_pd(x, x);

    y = K(hkMath_hkSse_D_cosCoeff0);
    y = _mm_mul_pd(y, z);
    y = _mm_add_pd(y, K(hkMath_hkSse_D_cosCoeff1));
    y = _mm_mul_pd(y, z);
    y = _mm_add_pd(y, K(hkMath_hkSse_D_cosCoeff2));
    y = _mm_mul_pd(y, z);
    y = _mm_add_pd(y, K(hkMath_hkSse_D_cosCoeff3));
    y = _mm_mul_pd(y, z);
    y = _mm_add_pd(y, K(hkMath_hkSse_D_cosCoeff4));
    y = _mm_mul_pd(y, z);
    y = _mm_add_pd(y, K(hkMath_hkSse_D_cosCoeff5));
    y = _mm_mul_pd(y, z);
    y = _mm_mul_pd(y, z);
    __m128d tmp = _mm_mul_pd(z, K(hkMath_hkSse_doubleHalf));
    y = _mm_sub_pd(y, tmp);
    y = _mm_add_pd(y, K(hkMath_hkSse_doubleOne));

    __m128d y2 = K(hkMath_hkSse_D_sinCoeff0);
    y2 = _mm_mul_pd(y2, z);
    y2 = _mm_add_pd(y2, K(hkMath_hkSse_D_sinCoeff1));
    y2 = _mm_mul_pd(y2, z);
    y2 = _mm_add_pd(y2, K(hkMath_hkSse_D_sinCoeff2));
    y2 = _mm_mul_pd(y2, z);
    y2 = _mm_add_pd(y2, K(hkMath_hkSse_D_sinCoeff3));
    y2 = _mm_mul_pd(y2, z);
    y2 = _mm_add_pd(y2, K(hkMath_hkSse_D_sinCoeff4));
    y2 = _mm_mul_pd(y2, z);
    y2 = _mm_add_pd(y2, K(hkMath_hkSse_D_sinCoeff5));
    y2 = _mm_mul_pd(y2, z);
    y2 = _mm_mul_pd(y2, x);
    y2 = _mm_add_pd(y2, x);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());
    emm2 = _mm_shuffle_epi32(emm2, _MM_SHUFFLE(1, 1, 0, 0));
    __m128d poly_mask = _mm_castsi128_pd(emm2);

    __m128d ysin2 = _mm_and_pd(poly_mask, y2);
    __m128d ysin1 = _mm_andnot_pd(poly_mask, y);
    y2 = _mm_sub_pd(y2, ysin2);
    y = _mm_sub_pd(y, ysin1);

    xmm1 = _mm_add_pd(ysin1, ysin2);
    xmm2 = _mm_add_pd(y, y2);

    xmm1 = _mm_min_pd(xmm1, K(hkMath_hkSse_doubleOne));
    xmm2 = _mm_min_pd(xmm2, K(hkMath_hkSse_doubleOne));

    s.m_real = _mm_xor_pd(xmm1, sign_bit_sin);
    c.m_real = _mm_xor_pd(xmm2, sign_bit_cos);
}
}   // namespace f4m_141ab06b0
#pragma pop_macro("K")
