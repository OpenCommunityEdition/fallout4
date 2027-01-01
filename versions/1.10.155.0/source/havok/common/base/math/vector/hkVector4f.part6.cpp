// @f4 0x141654400
// hkVector4f::setTransformedPos   hkvector4f.cpp:42
// src: PC_PDB_2019 0x141654410
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#include "hkPlanarPrelude.h"
void hkVector4f::setTransformedPos(const hkQTransformf& t, hkVector4fParameter b) { _setTransformedPos(t, b); }
