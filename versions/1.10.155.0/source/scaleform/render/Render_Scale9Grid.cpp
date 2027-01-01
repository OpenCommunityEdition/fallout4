#include "scaleform/render/render_scale9grid.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { namespace Render {

unsigned int Scale9GridInfo::GetAreaCode(float afValue, float afValue2) const {
    return (((ResultingGrid.y1 > afValue2) + (ResultingGrid.y1 > afValue2) | ResultingGrid.x1 > afValue) + ((ResultingGrid.y1 > afValue2) + (ResultingGrid.y1 > afValue2) | ResultingGrid.x1 > afValue) | afValue2 > ResultingGrid.y2) * 2 | afValue > ResultingGrid.x2;
}

unsigned int Scale9GridTess::getAreaCode(const Rect<float> &arRect, float afValue, float afValue2) const {
    return (((arRect.y1 > afValue2) + (arRect.y1 > afValue2) | arRect.x1 > afValue) + ((arRect.y1 > afValue2) + (arRect.y1 > afValue2) | arRect.x1 > afValue) | afValue2 > arRect.y2) * 2 | afValue > arRect.x2;
}

}}  // namespace Scaleform::Render
