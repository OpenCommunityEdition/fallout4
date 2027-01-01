#include "scaleform/gfx/gfx_shape.h"

namespace Scaleform { namespace GFx {

void PathAllocator::SetDefaultPageSize(unsigned int auiValue) {
    if (!pFirstPage)
        DefaultPageSize = auiValue;
}

}}  // namespace Scaleform::GFx
