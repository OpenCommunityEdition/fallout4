// @f4 0x14169c800
// hkMatrix3f::invertSymmetric   hkmatrix3f.cpp:189
// src: PC_PDB_2019 0x14169c810
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#include "hkPlanarPrelude.h"
void hkMatrix3f::invertSymmetric() { hkMatrix3f tmp(*this); setInverseSymmetric(tmp); }
