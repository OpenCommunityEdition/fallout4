#include "f4_common.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <math.h>
#include <emmintrin.h>

// @f4 0x141dd6ec0
// hclBSClothParameterizedWindAction::_updateAirVelocity   hclbsclothparameterizedwindaction.cpp:56
namespace f4m_141dd6ed0 {
extern "C" float DAT_142c48d60;
extern "C" float DAT_142c4b1a0;

struct hclBSClothParameterizedWindAction {
    char pad0[0x10];
    float vec[4];
    float f20, f24;
    float f28;
    char pad2[4];
    float out[4];
    float f40;
    char pad1[0xc];
    float (*cb)(float);

protected:
    void _updateAirVelocity();
};

// src: PC_PDB_2019 0x141dd6ed0
void hclBSClothParameterizedWindAction::_updateAirVelocity() {
    float b = f20;
    float r = (DAT_142c48d60 + cb(f40 * f28)) * DAT_142c4b1a0 * (f24 - b) + b;
    _mm_store_ps(out, _mm_mul_ps(_mm_load_ps(vec), _mm_set1_ps(r)));
}
}   // namespace f4m_141dd6ed0
