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

}}  // namespace Scaleform::Render
