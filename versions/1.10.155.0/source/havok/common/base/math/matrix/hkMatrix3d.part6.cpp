// @f4 0x141ab16a0
// hkMatrix3d::setTranspose   hkmatrix3d.cpp:62
// src: PC_PDB_2019 0x141ab16b0
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#include "hkPlanarPrelude.h"
void hkMatrix3d::setTranspose(const hkMatrix3d& s) { _setTranspose(s); }
