#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x141c397c0
// NiBSplineTransformInterpolator::Update   nibsplinetransforminterpolator.cpp:54
namespace f4m_141c397d0 {
struct SplineVector
{
    float x, y, z;
    SplineVector& operator=(const SplineVector& v) { x=v.x; y=v.y; z=v.z; return *this; }
    SplineVector(float a, float b, float c) : x(a), y(b), z(c)
    {}
};
struct SplineQuaternion
{
    float w, x, y, z;
    SplineQuaternion(float a, float b, float c, float d)
    {
        NiQuaternion_ctor(a, b, c, d);
    }
    void NiQuaternion_ctor(float, float, float, float);
    void NiQuaternion_FastNormalize();
};
struct SplineTransform
{
    SplineVector translation;
    SplineQuaternion rotation;
    float scale;
    bool Valid() const
    {
        return scale != -3.4028234663852886e+38f || rotation.x != -3.4028234663852886e+38f ||
               translation.x != -3.4028234663852886e+38f;
    }
};
struct SplineData
{
    void NiBSplineData_GetValueDegree3(float, float*, unsigned, void*, unsigned);
};
struct SplineWork
{
    unsigned char prefix[0x10];
    float lastTime, reserved, startTime, endTime;
    SplineData* data;
    void* basis;
    SplineTransform transform;
    unsigned translationHandle, rotationHandle, scaleHandle;
    bool NiBSplineTransformInterpolator_Update(float, void*, SplineTransform&);
};
bool SplineWork::NiBSplineTransformInterpolator_Update(float time, void*, SplineTransform& output)

{

    if (lastTime == time)

    {

        output = transform;

        if (!transform.Valid())

            return false;

        return true;

    }

    float ratio = (time - startTime) / (endTime - startTime);

    float values[4];

    if (translationHandle != 0xffff)

    {

        data->NiBSplineData_GetValueDegree3(ratio, values, 3, basis, translationHandle);

        transform.translation = SplineVector(values[0], values[1], values[2]);

    }

    if (rotationHandle != 0xffff)

    {

        data->NiBSplineData_GetValueDegree3(ratio, values, 4, basis, rotationHandle);

        SplineQuaternion quat(values[0], values[1], values[2], values[3]);

        quat.NiQuaternion_FastNormalize();

        transform.rotation = quat;

    }

    if (scaleHandle != 0xffff)

    {

        data->NiBSplineData_GetValueDegree3(ratio, values, 1, basis, scaleHandle);

        transform.scale = values[0];

    }

    output = transform;

    if (!transform.Valid())

        return false;

    lastTime = time;

    return true;

}
}   // namespace f4m_141c397d0
