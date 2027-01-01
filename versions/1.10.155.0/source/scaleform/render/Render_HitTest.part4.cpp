#include "f4_common.h"
#include <math.h>

// @f4 0x142397910
// Scaleform::Render::Math2D::LinePointDistanceAbs   render_math2d.h:145
namespace f4m_142397920 {
extern "C" float Render_Math2D_LinePointDistance(float a1, float a2, float a3, float a4, float a5, float a6);

// src: reasoned name — forwards the six values and returns the magnitude.
float Render_Math2D_LinePointDistanceAbs(float a1, float a2, float a3, float a4, float a5, float a6)
{
    float result = Render_Math2D_LinePointDistance(a1, a2, a3, a4, a5, a6);
    return fabsf(result);
}
}   // namespace f4m_142397920
