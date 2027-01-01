#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x141c52090
// NiStepRotKey::Interpolate   nisteprotkey.cpp:64
namespace f4m_141c520a0 {
class NiQuaternion
{
public:
    NiQuaternion& operator=(const NiQuaternion& quat) { w = quat.w; x = quat.x; y = quat.y; z = quat.z; return *this; }

    float w, x, y, z;
};

class NiAnimationKey
{
protected:
    float time;         // 0x00
};
class NiRotKey : public NiAnimationKey
{
protected:
    NiQuaternion rotation;      // 0x04
};
class NiStepRotKey : public NiRotKey
{
protected:
    static void Interpolate(float fraction, const NiAnimationKey* startKey, const NiAnimationKey* endKey, void* result);
};

// src: TABLE (Interpolate slot of the interpolation table of the animation keys; the other functions of the class are in the same row)
void NiStepRotKey::Interpolate(float fraction, const NiAnimationKey* startKey, const NiAnimationKey* endKey, void* result)
{
    if (fraction < 1.0f)
        *static_cast<NiQuaternion*>(result) = static_cast<const NiStepRotKey*>(startKey)->rotation;
    else
        *static_cast<NiQuaternion*>(result) = static_cast<const NiStepRotKey*>(endKey)->rotation;
}
}   // namespace f4m_141c520a0

// @f4 0x142af21a0
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142af21b0 {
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
}   // namespace f4m_142af21b0

// @f4 0x142af21c0
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142af21d0 {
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
}   // namespace f4m_142af21d0
