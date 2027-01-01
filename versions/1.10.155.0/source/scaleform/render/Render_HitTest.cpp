#include "scaleform/kernel/sf_arraystaticbuff.h"
#include "scaleform/render/render_hittest.local.h"

namespace Scaleform { namespace Render { namespace Math2D {

const QuadCoord &QuadCurvePath::GetQuad(unsigned int auiValue) const {
    return Quads[auiValue];
}

}}}  // namespace Scaleform::Render::Math2D
