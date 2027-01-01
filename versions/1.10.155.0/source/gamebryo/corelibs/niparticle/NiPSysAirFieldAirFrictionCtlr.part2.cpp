#include "f4_common.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <float.h>
#include <cmath>
#include <math.h>

// @f4 0x141c67d20
// NiPSysAirFieldAirFrictionCtlr::SetTargetFloatValue   nipsysairfieldairfrictionctlr.cpp:54
namespace f4m_141c67d30 {
extern float DAT_142c48d60;

// src: PC_PDB_2019 0x141c67d30
void NiPSysAirFieldAirFrictionCtlr_SetTargetFloatValue(void* self, float fValue) {
    void* rax = *(void**)((char*)self + 0x58);
    float zero = 0.0f;
    float value = fValue;
    if (value < zero) {
        value = zero;
    } else {
        float maxv = DAT_142c48d60;
        if (value > maxv)
            value = maxv;
    }
    *(float*)((char*)rax + 0x78) = value;
}
}   // namespace f4m_141c67d30
