// @f4 0x142006170
// hkQTransformf::setMulInverseMul   hkqtransformf.cpp:73
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_f
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x142006180
void hkQTransformf::setMulInverseMul(const hkQTransformf& qt1, const hkQTransformf& qt2)
{
    _setMulInverseMul(qt1, qt2);
}
