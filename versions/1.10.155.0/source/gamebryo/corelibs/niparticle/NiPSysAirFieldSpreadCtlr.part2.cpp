#include "f4_common.h"
#include <cfloat>
#include <cmath>
#include <math.h>

// @f4 0x141c69df0
// NiPSysAirFieldSpreadCtlr::SetTargetFloatValue   nipsysairfieldspreadctlr.cpp:54
namespace f4m_141c69e00 {
extern float DAT_142c48d60;

struct FloatTarget
{
    char pad00[0x84];
    float value;
};

struct Controller
{
    char pad00[0x58];
    FloatTarget* target;
};

// src: PC_PDB_2019 0x141c69e00
void NiPSysAirFieldSpreadCtlr_SetTargetFloatValue(Controller* self, float fValue)
{
    self->target->value = (fValue < 0.0f) ? 0.0f : ((fValue > DAT_142c48d60) ? DAT_142c48d60 : fValue);
}
}   // namespace f4m_141c69e00
