#include <math.h>
#include "bspathfinding/bspathingspline.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

float BSPathingSpline::FindCurvatureOnSpline(float afParameter) const {
    NiPoint3 tangent;
    NiPoint3 acceleration;
    FindTangentAndAccelerationOnSpline(afParameter, tangent, acceleration);
    float fcurvature = tangent.y * acceleration.x;
    float first = acceleration.y * tangent.x;
    float det = first - fcurvature;
    if (fabsf(det) > 0.1f) {
        float s = tangent.Length();
        float t = s * s * s / det;
        return 1.0f / fabsf(t);
    }
    return 0.0f;
}
