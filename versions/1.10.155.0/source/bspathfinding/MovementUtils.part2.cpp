#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <math.h>
#include <stdint.h>
#include <float.h>

// @f4 0x1424e9ab0
// MovementUtils::ComputeRotationFromDelta   movementutils.cpp:56
namespace f4m_1424e9ac0 {
extern float DAT_142c49dd8;     // upper bound of the principal range
extern float DAT_142c49ddc;     // lower bound
extern float DAT_142c54430;     // full period

// Wraps angle into the principal range, then divides by duration; 0 when duration <= 0.
float MovementUtils_ComputeRotationFromDelta(float angle, float duration)
{
    if (duration > 0.0f)
    {
        if (angle > DAT_142c49dd8)
            angle = fmodf(angle - DAT_142c49ddc, DAT_142c54430) - DAT_142c49dd8;
        else if (!(angle >= DAT_142c49ddc))
            angle = fmodf(angle - DAT_142c49ddc, DAT_142c54430) + DAT_142c49dd8;
        return angle / duration;
    }
    return 0.0f;
}
}   // namespace f4m_1424e9ac0

// @f4 0x1424e9b40
// MovementUtils::ComputeDirectionFromEulerAngles   movementutils.cpp:72
namespace f4m_1424e9b50 {
extern "C" void MovementUtils_ComputeRotationFromEulerAngles(float x, float y, float z, void* out);

extern "C" void MovementUtils_ComputeDirectionFromEulerAngles(const float* src, float* dst)
{
    float x = src[2];
    float y = src[0];
    float z = src[1];
    uint8_t out[0x30];
    MovementUtils_ComputeRotationFromEulerAngles(x, y, z, out);
    float* result = reinterpret_cast<float*>(out + 0x10);
    dst[0] = result[0];
    dst[1] = result[1];
    dst[2] = result[2];
}
}   // namespace f4m_1424e9b50

// @f4 0x1424e9b90
// MovementUtils::ComputeEulerAnglesFromDirection   movementutils.cpp:86
namespace f4m_1424e9ba0 {
struct Rotation_1424e9ba0 {
    float entry[3][3];
};

void MovementUtils_ComputeRotationFromDirection(void* object, Rotation_1424e9ba0* rotation);
void NiMatrix3_ToEulerAnglesZXY(const Rotation_1424e9ba0* rotation, float* third, float* first, float* second);

// Builds the object's rotation with MovementUtils_ComputeRotationFromDirection and converts it into the three angles of `angles` (NiMatrix3_ToEulerAnglesZXY).
void MovementUtils_ComputeEulerAnglesFromDirection(void* object, float* angles)
{
    Rotation_1424e9ba0 rotation;
    MovementUtils_ComputeRotationFromDirection(object, &rotation);
    NiMatrix3_ToEulerAnglesZXY(&rotation, angles + 2, angles, angles + 1);
}
}   // namespace f4m_1424e9ba0

// @f4 0x1424e9f90
// MovementUtils::ComputeHeadingFromVector   movementutils.cpp:143
namespace f4m_1424e9fa0 {
// src: reasoned - atan2f(self[0], self[1])
float MovementUtils_ComputeHeadingFromVector(float* self)
{
    return atan2f(self[0], self[1]);
}
}   // namespace f4m_1424e9fa0

// @f4 0x1424eb120
// MovementUtils::DenormalizeSpeed   movementutils.cpp:608
namespace f4m_1424eb130 {
float MovementUtils_DenormalizeSpeed(float arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(static_cast<uint8_t>(arg3) == 0)) {
        const float value51 = 1.99000001f;
        if (!(!(arg1 >= value51))) {
            const float value141 = *reinterpret_cast<const float*>(arg2 + 0x2c);
            return value141;
        } else {
            const float value201 = 1.0f;
            if (!(arg1 > value201)) {
                const float value331 = *reinterpret_cast<const float*>(arg2 + 0x24);
                return (arg1 * value331);
            } else {
                const float value391 = 2.0f;
                if (!(arg1 > value391)) {
                    const float value601 = *reinterpret_cast<const float*>(arg2 + 0x28);
                    const float value651 = *reinterpret_cast<const float*>(arg2 + 0x24);
                    return (((value391 - arg1) * value651) + ((arg1 - value201) * value601));
                } else {
                    const float value821 = *reinterpret_cast<const float*>(arg2 + 0x28);
                    return ((arg1 - value201) * value821);
                }
            }
        }
    } else {
        const float value201 = 1.0f;
        if (!(arg1 > value201)) {
            const float value331 = *reinterpret_cast<const float*>(arg2 + 0x24);
            return (arg1 * value331);
        } else {
            const float value391 = 2.0f;
            if (!(arg1 > value391)) {
                const float value601 = *reinterpret_cast<const float*>(arg2 + 0x28);
                const float value651 = *reinterpret_cast<const float*>(arg2 + 0x24);
                return (((value391 - arg1) * value651) + ((arg1 - value201) * value601));
            } else {
                const float value821 = *reinterpret_cast<const float*>(arg2 + 0x28);
                return ((arg1 - value201) * value821);
            }
        }
    }
}
}   // namespace f4m_1424eb130

// @f4 0x1424eb270
// MovementUtils::GetMaxRotationSpeedFromNormalizedSpeed   movementutils.cpp:651
namespace f4m_1424eb280 {
extern float DAT_142c48d60;
extern float DAT_142c49180;

void MovementUtils_GetMaxRotationSpeedFromNormalizedSpeed(float arg1, uint64_t arg2, uint64_t arg3)
{
    const float value1 = DAT_142c48d60;
    if (!(arg1 > value1)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2 + 0x44);
        *reinterpret_cast<uint32_t*>(arg3) = value2;
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0x54);
        *reinterpret_cast<uint32_t*>(arg3 + 0x4) = value4;
        const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg2 + 0x64);
        *reinterpret_cast<uint32_t*>(arg3 + 0x8) = value6;
        return;
    }
    const float value2 = DAT_142c49180;
    if (!(arg1 > value2)) {
        const float value3 = *reinterpret_cast<const float*>(arg2 + 0x44);
        const float value4 = *reinterpret_cast<const float*>(arg2 + 0x48);
        *reinterpret_cast<float*>(arg3) = (((arg1 - value1) * value4) + ((value2 - arg1) * value3));
        const float value6 = *reinterpret_cast<const float*>(arg2 + 0x58);
        const float value7 = *reinterpret_cast<const float*>(arg2 + 0x54);
        *reinterpret_cast<float*>(arg3 + 0x4) = (((arg1 - value1) * value6) + ((value2 - arg1) * value7));
        const float value9 = *reinterpret_cast<const float*>(arg2 + 0x68);
        const float value10 = *reinterpret_cast<const float*>(arg2 + 0x64);
        *reinterpret_cast<float*>(arg3 + 0x8) = (((arg1 - value1) * value9) + ((value2 - arg1) * value10));
        return;
    }
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x48);
    *reinterpret_cast<uint32_t*>(arg3) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x58);
    *reinterpret_cast<uint32_t*>(arg3 + 0x4) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg2 + 0x68);
    *reinterpret_cast<uint32_t*>(arg3 + 0x8) = value7;
    return;
}
}   // namespace f4m_1424eb280

// @f4 0x1424eb310
// MovementUtils::DenormalizeAcceleration   movementutils.cpp:672
namespace f4m_1424eb320 {
struct S1424eb320 { int f00; int f04; int f08; int f0c; int f10; int f14;
                  int f18; int f1c; int f20; int f24; float value28; };
float MovementUtils_DenormalizeAcceleration(float lhs, S1424eb320* other) { return lhs * other->value28; }
}   // namespace f4m_1424eb320

// @f4 0x1424ebe40
// MovementUtils::ComputeTimeAndDistanceToStop   movementutils.cpp:914
namespace f4m_1424ebe50 {
bool MovementUtils_ComputeTimeAndDistanceToStop(float a, float b, float* outRatio, float* outValue)
{
    float t = -a;
    if (b > 0.0f) {
        float ratio = (t < 0.0f ? -t : t) / b;
        *outRatio = ratio;
        *outValue = (t * 0.5f + a) * ratio;
        return true;
    }
    *outRatio = FLT_MAX;
    *outValue = FLT_MAX;
    return false;
}
}   // namespace f4m_1424ebe50
