// @f4 0x141aae040
// hkQuaterniond::removeAxisComponent   hkquaterniond.cpp:291
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_D_piOver2 hkMath_hkSse_D_piOver2
#define hkSse_D_piOver4 hkMath_hkSse_D_piOver4
#define hkSse_doubleOne hkMath_hkSse_doubleOne
#define hkSse_D_signMask hkMath_hkSse_D_signMask
#define g_vectordConstants g_vectordConstants_f
#include "hkPlanarPrelude.h"

extern const double DAT_142e06d60;

extern __declspec(align(16)) const hkInt64 linearLimit_f[2];
extern __declspec(align(16)) const hkInt64 limit_f[2];
extern __declspec(align(16)) const hkInt64 morebits_f[2];
extern __declspec(align(16)) const hkInt64 R0_f[2];
extern __declspec(align(16)) const hkInt64 R1_f[2];
extern __declspec(align(16)) const hkInt64 R2_f[2];
extern __declspec(align(16)) const hkInt64 R3_f[2];
extern __declspec(align(16)) const hkInt64 R4_f[2];
extern __declspec(align(16)) const hkInt64 S1_f[2];
extern __declspec(align(16)) const hkInt64 S2_f[2];
extern __declspec(align(16)) const hkInt64 S3_f[2];
extern __declspec(align(16)) const hkInt64 S4_f[2];
extern __declspec(align(16)) const hkInt64 P0_f[2];
extern __declspec(align(16)) const hkInt64 P1_f[2];
extern __declspec(align(16)) const hkInt64 P2_f[2];
extern __declspec(align(16)) const hkInt64 P3_f[2];
extern __declspec(align(16)) const hkInt64 P4_f[2];
extern __declspec(align(16)) const hkInt64 P5_f[2];
extern __declspec(align(16)) const hkInt64 Q1_f[2];
extern __declspec(align(16)) const hkInt64 Q2_f[2];
extern __declspec(align(16)) const hkInt64 Q3_f[2];
extern __declspec(align(16)) const hkInt64 Q4_f[2];
extern __declspec(align(16)) const hkInt64 Q5_f[2];

__forceinline __m128d __cdecl arcSineOfAlignedAxes(const __m128d& xx)
    {

        __m128d a = _mm_andnot_pd( *(__m128d*)hkMath::hkSse_D_signMask, xx); a = _mm_min_pd(*(__m128d*)hkMath::hkSse_doubleOne,a);
        __m128d sign = _mm_and_pd(*(__m128d*)hkMath::hkSse_D_signMask, xx);

        __m128d lessLimit = _mm_cmplt_pd(a,*(__m128d*)linearLimit_f);

        __m128d selectGT = _mm_cmpgt_pd(a, *(__m128d*)limit_f);

        __m128d zGT;
        {
            __m128d zz = _mm_sub_pd(*(__m128d*)hkMath::hkSse_doubleOne, a);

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
            zGT = _mm_sub_pd(*(__m128d*)hkMath::hkSse_D_piOver4, zz);
            zz = _mm_sub_pd(_mm_mul_pd(zz,p),*(__m128d*)morebits_f);
            zGT = _mm_sub_pd(zGT,zz);
            zGT = _mm_add_pd(zGT, *(__m128d*)hkMath::hkSse_D_piOver4);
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

// src: PC_PDB_2019 0x141aae050
void removeQuaternionAxisComponent(hkQuaterniond* rotation, hkVector4dParameter axis)
{
    hkVector4d rotatedAxis;
    rotatedAxis._setRotatedDir(*rotation, axis);
    const hkSimdDouble64 alignment = rotatedAxis.dot<3>(axis);
    const hkSimdDouble64 one = hkSimdDouble64::getConstant<HK_QUADREAL_1>();
    const hkSimdDouble64 tolerance = hkSimdDouble64::fromFloat(DAT_142e06d60);

    hkSimdDouble64 zero;
    zero.setZero();

    if ((alignment - one).isGreater(zero - tolerance))
    {
        rotation->setIdentity();
    }
    else if ((one + alignment).isLess(tolerance))
    {
        hkVector4d perpendicular;
        hkVector4dUtil::calculatePerpendicularVector(axis, perpendicular);
        perpendicular.normalize<3>();
        rotation->m_vec = perpendicular;
        rotation->m_vec.setComponent<3>(zero);
    }
    else
    {
        const hkSimdDouble64 angle = hkSimdDouble64::convert(_mm_sub_pd(*(__m128d*)hkMath::hkSse_D_piOver2, arcSineOfAlignedAxes(alignment.m_real)));
        hkVector4d perpendicular;
        perpendicular.setCross(axis, rotatedAxis);
        perpendicular.normalize<3>();
        rotation->setAxisAngle(perpendicular, angle);
    }
}
