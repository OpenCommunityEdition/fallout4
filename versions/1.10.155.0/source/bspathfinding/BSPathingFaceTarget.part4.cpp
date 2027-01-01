#include "f4_common.h"
#include <math.h>

// @f4 0x1425349f0
// BSPathingFaceTarget::IsWithinTolerance   bspathingfacetarget.cpp:150
namespace f4m_142534a00 {
extern float DAT_142c49dd8;
extern float DAT_142c49ddc;
extern float DAT_142c54430;

struct Vec_142534a00 {
    float x, y, z, w;
};

struct Target_142534a00 {
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void GetRotation(Vec_142534a00* out);
};

struct Limits_142534a00 {
    char pad00[0x14];
    float minAngle;             // 0x14
    float maxAngle;             // 0x18

    bool BSPathingFaceTarget_IsWithinTolerance(Target_142534a00* target);
};

void BSPathingFaceTarget_ComputeTargetAngle(Limits_142534a00* self, Target_142534a00* target, Vec_142534a00* out);

bool Limits_142534a00::BSPathingFaceTarget_IsWithinTolerance(Target_142534a00* target) {
    Vec_142534a00 a;
    Vec_142534a00 b;
    BSPathingFaceTarget_ComputeTargetAngle(this, target, &a);
    target->GetRotation(&b);
    float d = a.z - b.z;
    if (d > DAT_142c49dd8)
        d = fmodf(d - DAT_142c49ddc, DAT_142c54430) - DAT_142c49dd8;
    else if (d < DAT_142c49ddc)
        d = fmodf(d - DAT_142c49ddc, DAT_142c54430) + DAT_142c49dd8;
    if (-minAngle > d || d > maxAngle)
        return false;
    return true;
}
}   // namespace f4m_142534a00
