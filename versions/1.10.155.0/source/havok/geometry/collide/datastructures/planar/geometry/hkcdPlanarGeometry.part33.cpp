// @f4 0x141f1ff00
// hkSimdInt<128>::setMul   hksimdint128.inl:172
#include "f4_common.h"
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison
#define setMul hkSimdInt_setMul
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x141f1ff10
void (hkSimdInt<128>::*g_target)(hkSimdInt<128> const&, __int64) = &hkSimdInt<128>::hkSimdInt_setMul;
