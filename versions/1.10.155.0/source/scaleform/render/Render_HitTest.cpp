#include "scaleform/kernel/sf_arraystaticbuff.h"
#include "scaleform/render/render_hittest.local.h"

namespace Scaleform { namespace Render { namespace Math2D {

void QuadCurvePath::QuadTo(float afValue, float afValue2, float afValue3, float afValue4) {
    QuadCoord kQuadCoord;
    kQuadCoord.cx = afValue;
    kQuadCoord.cy = afValue2;
    kQuadCoord.ax = afValue3;
    kQuadCoord.ay = afValue4;
    Quads.PushBack(kQuadCoord);
}

const QuadCoord &QuadCurvePath::GetQuad(unsigned int auiValue) const {
    return Quads[auiValue];
}

}}}  // namespace Scaleform::Render::Math2D
