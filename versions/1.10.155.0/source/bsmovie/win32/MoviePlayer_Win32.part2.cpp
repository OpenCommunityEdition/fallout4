#include "f4_common.h"
#include <math.h>

// @f4 0x142b38280
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142b38290 {
extern float DAT_142d055b0;
extern float DAT_142d055b4;
extern float ISQRT_ADDITIVE_CONSTANT_f;

// Stores the factor globals' ratio, scaled by the square root of the first.
void init_ISQRT_ADDITIVE_CONSTANT()
{
    float divisor = DAT_142d055b0;
    float factor = DAT_142d055b4;
    ISQRT_ADDITIVE_CONSTANT_f = factor / sqrtf(divisor);
}
}   // namespace f4m_142b38290

// @f4 0x142b382a0
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142b382b0 {
extern float DAT_142d055b0;
extern float DAT_142c5d278;
extern float DAT_142d055b4;
extern float ISQRT_FACTOR_f;

void init_ISQRT_FACTOR()
{
    float value = DAT_142d055b0;
    float numerator = DAT_142c5d278;
    float denominator = sqrtf(value) * value;
    ISQRT_FACTOR_f = (numerator / denominator) * DAT_142d055b4;
}
}   // namespace f4m_142b382b0
