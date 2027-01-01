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
