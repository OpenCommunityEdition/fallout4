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

// @f4 0x141c67e00
// NiPSysAirFieldModifier::SetAirFriction   nipsysairfieldmodifier.inl:60
namespace f4m_141c67e10 {
extern float DAT_142c48d60;

struct Object_141c67e10
{
    char pad00[0x78];
    float value;                // 0x78

    void NiPSysAirFieldModifier_SetAirFriction(float v);
};

void Object_141c67e10::NiPSysAirFieldModifier_SetAirFriction(float v)
{
    float lo = 0.0f;
    if (v < lo)
        v = lo;
    else if (v > DAT_142c48d60)
        v = DAT_142c48d60;
    value = v;
}
}   // namespace f4m_141c67e10

// @f4 0x142af2d60
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142af2d70 {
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
}   // namespace f4m_142af2d70

// @f4 0x142af2d80
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142af2d90 {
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
}   // namespace f4m_142af2d90
