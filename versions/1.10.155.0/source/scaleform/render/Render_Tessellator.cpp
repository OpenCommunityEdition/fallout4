#include "scaleform/render/render_tessellator.h"

namespace Scaleform { namespace Render {

void Tessellator::resetMonotone(Tessellator::MonotoneType *apMonotoneType, unsigned int auiValue) {
    apMonotoneType->d.m.lastIdx = 0xFFFFFFFF;
    apMonotoneType->d.m.prevIdx1 = 0xFFFFFFFF;
    apMonotoneType->d.m.prevIdx2 = 0xFFFFFFFF;
    apMonotoneType->start = 0;
    apMonotoneType->lowerBase = 0;
    apMonotoneType->style = auiValue;
}

}}  // namespace Scaleform::Render
