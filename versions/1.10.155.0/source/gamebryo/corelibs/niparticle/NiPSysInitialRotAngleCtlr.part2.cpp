#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x142af3870
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142af3880 {
// Reciprocal of the square root of a stored scale, cached back to a global.
// src: reasoned name - reads two globals, stores 1/sqrt(scale) into ISQRT_ADDITIVE_CONSTANT_f.
extern float DAT_142d055b0;
extern float DAT_142d055b4;
extern float ISQRT_ADDITIVE_CONSTANT_f;

void ComputeInverseSquareRoot()
{
    ISQRT_ADDITIVE_CONSTANT_f = DAT_142d055b4 / sqrtf(DAT_142d055b0);
}
}   // namespace f4m_142af3880

// @f4 0x142af3890
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142af38a0 {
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
}   // namespace f4m_142af38a0
