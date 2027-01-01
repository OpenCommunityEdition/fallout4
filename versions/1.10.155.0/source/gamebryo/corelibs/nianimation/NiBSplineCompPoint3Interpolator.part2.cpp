#include "f4_common.h"
#include "NiObject.h"
#include <stdint.h>

// @f4 0x141c37a30
// NiBSplineCompPoint3Interpolator::Update   nibsplinecomppoint3interpolator.cpp:46
namespace f4m_141c37a40 {
struct Vec3
{
    float x, y, z;
    Vec3()
    {}
    Vec3(float inX, float inY, float inZ) : x(inX), y(inY), z(inZ)
    {}
};
struct SplinePath
{
    void __thiscall NiBSplineData_GetCompactedValueDegree3(float time, float* output, unsigned int count, void* offset, unsigned int index,
                                 float scale, float bias);
};
struct SplineEvaluationState
{
    unsigned char prefix[0x10];
    float lastTime;
    float reserved;
    float startTime;
    float endTime;
    SplinePath* spline;
    void* componentOffset;
    Vec3 lastValue;
    unsigned int controlPointIndex;
    float scale;
    float bias;

    bool __thiscall NiBSplineCompPoint3Interpolator_Update(float time, unsigned int unused, Vec3* out);
};
bool SplineEvaluationState::NiBSplineCompPoint3Interpolator_Update(float time, unsigned int unused, Vec3* out)

{

    if (lastTime == time)

    {

        *out = lastValue;

        return true;

    }

    if (controlPointIndex != 0xffff)

    {

        float samples[4];

        float normalized = (time - startTime) / (endTime - startTime);

        spline->NiBSplineData_GetCompactedValueDegree3(normalized, samples, 3, componentOffset, controlPointIndex, scale, bias);

        Vec3 updatedValue(samples[0], samples[1], samples[2]);

        lastValue.x=updatedValue.x; lastValue.y=updatedValue.y;lastValue.z=updatedValue.z;

    }

    *out = lastValue;

    lastTime = time;

    return true;

}
}   // namespace f4m_141c37a40
