// @f4 0x1416540d0
// hkVector4f::setRotatedInverseDir   hkvector4f.cpp:17
// src: PC_PDB_2019 0x1416540e0
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#include "hkPlanarPrelude.h"
void hkVector4f::setRotatedInverseDir(const hkMatrix3f& r, hkVector4fParameter b) { _setRotatedInverseDir(r, b); }
