#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_meshkey.h"
#include "scaleform/render/render_primitive.h"
#include "scaleform/render/render_scale9grid.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { namespace Render {

void Scale9GridData::MakeMeshKey(float *apValue) const {
    *apValue = S9Rect.x1;
    apValue[1] = S9Rect.y1;
    apValue[2] = S9Rect.x2;
    apValue[3] = S9Rect.y2;
    apValue[4] = Bounds.x1;
    apValue[5] = Bounds.y1;
    apValue[6] = Bounds.x2;
    apValue[7] = Bounds.y2;
    MeshKey::CalcMatrixKey(ViewMtx, &apValue[8], 0);
    apValue[11] = ShapeMtx.M[0][3];
    apValue[12] = ShapeMtx.M[1][3];
}

unsigned int Scale9GridInfo::GetAreaCode(float afValue, float afValue2) const {
    return (((ResultingGrid.y1 > afValue2) + (ResultingGrid.y1 > afValue2) | ResultingGrid.x1 > afValue) + ((ResultingGrid.y1 > afValue2) + (ResultingGrid.y1 > afValue2) | ResultingGrid.x1 > afValue) | afValue2 > ResultingGrid.y2) * 2 | afValue > ResultingGrid.x2;
}

unsigned int Scale9GridTess::getAreaCode(const Rect<float> &arRect, float afValue, float afValue2) const {
    return (((arRect.y1 > afValue2) + (arRect.y1 > afValue2) | arRect.x1 > afValue) + ((arRect.y1 > afValue2) + (arRect.y1 > afValue2) | arRect.x1 > afValue) | afValue2 > arRect.y2) * 2 | afValue > arRect.x2;
}

}}  // namespace Scaleform::Render
