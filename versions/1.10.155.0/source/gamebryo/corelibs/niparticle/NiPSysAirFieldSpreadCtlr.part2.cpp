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

// @f4 0x142af2eb0
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142af2ec0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float ISQRT_ADDITIVE_CONSTANT_f;

void init_ISQRT_ADDITIVE_CONSTANT()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_f = result;
}
}   // namespace f4m_142af2ec0

// @f4 0x142af2ed0
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142af2ee0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float ISQRT_FACTOR_f;

void init_ISQRT_FACTOR()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_f = result;
}
}   // namespace f4m_142af2ee0
