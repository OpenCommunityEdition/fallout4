#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x142af2670
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142af2680 {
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
}   // namespace f4m_142af2680

// @f4 0x142af2690
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142af26a0 {
// ISQRT_FACTOR for NiMeshParticleSystem // src: PDB 1.10.155
extern const float DAT_142c5d278;
extern const float DAT_142d055b0;
extern const float DAT_142d055b4;
extern float ISQRT_FACTOR_f;

void init_ISQRT_FACTOR()
{
    ISQRT_FACTOR_f = DAT_142c5d278 / (sqrtf(DAT_142d055b0) * DAT_142d055b0) * DAT_142d055b4;
}
}   // namespace f4m_142af26a0
