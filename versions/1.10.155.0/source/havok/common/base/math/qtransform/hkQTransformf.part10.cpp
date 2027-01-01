// @f4 0x142006cf0
// hkQTransformf::setMulMulInverse   hkqtransformf.cpp:122
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_f
#include "hkPlanarPrelude.h"


// src: PC_PDB_2019 0x142006d00
void hkQTransformf::setMulMulInverse(const hkQTransformf& qt1, const hkQTransformf& qt2)
{
    _setMulMulInverse(qt1, qt2);
}
