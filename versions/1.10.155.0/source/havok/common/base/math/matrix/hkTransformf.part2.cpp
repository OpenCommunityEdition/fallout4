// @f4 0x141507980
// hkTransformf::setInverse   hktransformf.cpp:168
// src: PC_PDB_2019 0x141507990
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#include "hkPlanarPrelude.h"
void hkTransformf::setInverse(const hkTransformf& t) { _setInverse(t); }
