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
