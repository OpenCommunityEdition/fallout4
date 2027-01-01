#include "scaleform/gfx/gfx_drawingcontext.h"
#include "scaleform/render/render_shapedatadefs.h"

namespace Scaleform { namespace GFx {

void DrawingContext::SetNoLine() {
    States &= ~0x2;
    StrokeStyle = 0;
}

void DrawingContext::SetNoFill() {
    FillStyle0 = 0;
    FillStyle1 = 0;
}

void DrawingContext::SetNonZeroFill(bool abValue) {}

bool DrawingContext::IsSolidFill(unsigned int auiValue) const {
    return !mFillStyle.pFill && mFillStyle.Color == auiValue;
}

}}  // namespace Scaleform::GFx
