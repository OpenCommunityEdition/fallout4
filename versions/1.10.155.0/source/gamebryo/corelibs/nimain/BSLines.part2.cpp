#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x142b51480
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142b51490 {
extern float ISQRT_ADDITIVE_CONSTANT_f;

void init_ISQRT_ADDITIVE_CONSTANT()
{
    const float scaleSquared = 0.9590659737586975f;
    const float reference = 1.000311017036438f;
    ISQRT_ADDITIVE_CONSTANT_f = reference / sqrtf(scaleSquared);
}
}   // namespace f4m_142b51490

// @f4 0x142b514a0
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142b514b0 {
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
}   // namespace f4m_142b514b0
