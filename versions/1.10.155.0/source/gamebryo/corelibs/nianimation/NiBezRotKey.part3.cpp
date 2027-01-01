#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x141c4cc80
// NiBezRotKey::Equal   nibezrotkey.cpp:37
namespace f4m_141c4cc90 {
extern "C" bool NiRotKey_Equal(const float* key0, const float* key1); // NiRotKey::Equal  // src: PDB 1.10.155

namespace NiBezRotKey // src: PDB 1.10.155
{
    bool Equal(const float* key0, const float* key1);
}

bool NiBezRotKey::Equal(const float* key0, const float* key1) // src: PDB 1.10.155
{
    if (!NiRotKey_Equal(key0, key1))
        return false;
    return key0[5] == key1[5] && key0[6] == key1[6] && key0[7] == key1[7] && key0[8] == key1[8];
}
}   // namespace f4m_141c4cc90

// @f4 0x142af1f50
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142af1f60 {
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
}   // namespace f4m_142af1f60

// @f4 0x142af1f70
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142af1f80 {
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
}   // namespace f4m_142af1f80
