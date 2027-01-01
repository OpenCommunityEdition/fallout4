#include "scaleform/render/render_primitive.h"

namespace Scaleform { namespace Render {

bool PrimitiveFill::HasTexture(PrimitiveFillType aePrimitiveFillType) {
    return aePrimitiveFillType >= PrimFill_Texture;
}

}}  // namespace Scaleform::Render
