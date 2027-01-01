#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x142af2600
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142af2610 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float ISQRT_ADDITIVE_CONSTANT_f;

// Sets the scale from the ratio of the reference length to the square root of the
// squared unit length.  src: reasoned name
void UpdateLengthScale()
{
    ISQRT_ADDITIVE_CONSTANT_f = DAT_142d055b4 / sqrtf(DAT_142d055b0);
}
}   // namespace f4m_142af2610

// @f4 0x142af2620
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142af2630 {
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
}   // namespace f4m_142af2630
