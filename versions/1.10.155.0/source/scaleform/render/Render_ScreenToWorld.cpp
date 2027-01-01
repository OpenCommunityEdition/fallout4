#include "scaleform/render/render_point3.h"
#include "scaleform/render/render_screentoworld.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { namespace Render {

void ScreenToWorld::GetWorldPoint(Point<float> *apPoint) {
    Point3<float> kPoint3;
    GetWorldPoint(&kPoint3);
    apPoint->x = kPoint3.x;
    apPoint->y = kPoint3.y;
}

void ScreenToWorld::VectorMult(float *apValue, const float *apValue2, float afValue, float afValue2, float afValue3, float afValue4) {
    *apValue = afValue2 * apValue2[1] + afValue * *apValue2 + afValue3 * apValue2[2] + afValue4 * apValue2[3];
    apValue[1] = afValue * apValue2[4] + afValue2 * apValue2[5] + afValue3 * apValue2[6] + afValue4 * apValue2[7];
    apValue[2] = afValue * apValue2[8] + afValue2 * apValue2[9] + afValue3 * apValue2[10] + afValue4 * apValue2[11];
    apValue[3] = afValue * apValue2[12] + afValue2 * apValue2[13] + afValue3 * apValue2[14] + afValue4 * apValue2[15];
}

void ScreenToWorld::VectorMult(float *apValue, const float *apValue2, const float *apValue3) {
    *apValue = apValue2[1] * apValue3[1] + *apValue2 * *apValue3 + apValue2[2] * apValue3[2] + apValue2[3] * apValue3[3];
    apValue[1] = apValue2[5] * apValue3[1] + apValue2[4] * *apValue3 + apValue2[6] * apValue3[2] + apValue2[7] * apValue3[3];
    apValue[2] = apValue2[9] * apValue3[1] + apValue2[8] * *apValue3 + apValue2[10] * apValue3[2] + apValue2[11] * apValue3[3];
    apValue[3] = apValue2[13] * apValue3[1] + apValue2[12] * *apValue3 + apValue2[14] * apValue3[2] + apValue2[15] * apValue3[3];
}

}}  // namespace Scaleform::Render
