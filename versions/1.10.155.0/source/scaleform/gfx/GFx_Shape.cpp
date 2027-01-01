#include "scaleform/gfx/gfx_shape.h"

namespace Scaleform { namespace GFx {

PathAllocator::PathAllocator(unsigned int auiValue) : pFirstPage(0), pLastPage(0), FreeBytes(0),
                             DefaultPageSize(static_cast<unsigned short>(auiValue)) {}

unsigned char *PathAllocator::AllocRawPath(unsigned long aiValue) {
    return AllocMemoryBlock(aiValue, aiValue);
}

void PathAllocator::SetDefaultPageSize(unsigned int auiValue) {
    if (!pFirstPage)
        DefaultPageSize = auiValue;
}

}}  // namespace Scaleform::GFx
