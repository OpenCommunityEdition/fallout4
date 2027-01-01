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

bool DrawingContext::NoLine() const {
    return Shapes->GetStrokeStyleCount() == 0 || StrokeStyle == 0;
}

void DrawingContext::SetNonZeroFill(bool abValue) {}

void DrawingContext::BeginFill() {
    if ((States & 0x10) != 0)
        EndFill();
    States |= 0x14;
}

bool DrawingContext::IsSolidFill(unsigned int auiValue) const {
    return !mFillStyle.pFill && mFillStyle.Color == auiValue;
}

void DrawingContext::LineTo(float afValue, float afValue2) {
    if ((States & 8) == 0)
        NewPath(Ex, Ey);
    Shapes->LineTo(&PosInfo, afValue, afValue2);
    States &= ~0x2;
    Ex = afValue;
    Ey = afValue2;
    States |= 0x80;
}

void DrawingContext::CurveTo(float afValue, float afValue2, float afValue3, float afValue4) {
    if ((States & 8) == 0)
        NewPath(Ex, Ey);
    Shapes->QuadTo(&PosInfo, afValue, afValue2, afValue3, afValue4);
    States &= ~0x2;
    Ex = afValue3;
    Ey = afValue4;
    States |= 0x80;
}

}}  // namespace Scaleform::GFx

void Scaleform::GFx::DrawingContext::FinishPath() {
    if (States & 0x10) {
        float x = Ex;
        float fValue = StX;
        States &= ~0x10;
        if (x != fValue || Ey != StY)
            LineTo(StX, StY);
    }
}
