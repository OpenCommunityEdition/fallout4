#include "f4_common.h"
#include <intrin.h>
#include <math.h>

// @f4 0x1400119b0
// GetAngleDelta   bscoremath.inl:203
namespace f4m_1400119b0 {
extern float DAT_142c49ddc;
extern float TWOPI;
extern float DAT_142c49dd8;
float GetAngleDelta_f(float a, float b, float* sign) {
    float x = b - a;
    *sign = 0.0f;
    if (x == 0.0f)
        return x;
    *sign = 1.0f;
    if (x < 0.0f) {
        if (x > DAT_142c49ddc) {
            *sign = -1.0f;
            return -x;
        }
        return x + 6.2831854820251465f;
    }
    if (x > DAT_142c49dd8) {
        float r = TWOPI - x;
        *sign = -1.0f;
        return r;
    }
    return x;
}
}   // namespace f4m_1400119b0

// @f4 0x140012970
// abs   math.h:499
namespace f4m_140012970 {
// Absolute value of a float.
float abs_f(float value)
{
    return fabsf(value);
}
}   // namespace f4m_140012970
