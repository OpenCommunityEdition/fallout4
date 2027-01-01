#include "scaleform/render/render_stroker.h"
#include "scaleform/render/render_strokeraa.h"
#include "scaleform/render/render_toleranceparams.h"

namespace Scaleform { namespace Render {

void StrokerAA::SetToleranceParam(const ToleranceParams &arToleranceParams) {
    Tolerance = arToleranceParams.CurveTolerance;
    IntersectionEpsilon = arToleranceParams.IntersectionEpsilon;
}

void StrokerAA::ClosePath() {
    Path.ClosePath();
    Closed = true;
}

void StrokerAA::calcCap(const StrokeVertex &arStrokeVertex, const StrokeVertex &arStrokeVertex2, float afValue,
                        const StrokerAA::WidthsType &arWidthsType, bool abValue) {
    StrokerTypes::LineCapType eLineCapType = abValue ? EndLineCap : StartLineCap;
    if (eLineCapType >= StrokerTypes::ButtCap) {
        if (eLineCapType > StrokerTypes::SquareCap) {
            if (eLineCapType == StrokerTypes::RoundCap)
                calcRoundCap(arStrokeVertex, arStrokeVertex2, afValue, arWidthsType, abValue);
        } else {
            calcButtCap(arStrokeVertex, arStrokeVertex2, afValue, arWidthsType, abValue);
        }
    }
}

void StrokerAA::calcJoin(const StrokeVertex &arStrokeVertex, const StrokeVertex &arStrokeVertex2, const StrokeVertex &arStrokeVertex3,
                         const StrokerAA::WidthsType &arWidthsType, StrokerAA::JoinParamType &arJoinParamType) {
    calcJoinParam(arStrokeVertex, arStrokeVertex2, arStrokeVertex3, arWidthsType, arJoinParamType);
    if (LineJoin >= StrokerTypes::MiterJoin) {
        if (LineJoin > StrokerTypes::MiterBevelJoin) {
            if (LineJoin != StrokerTypes::RoundJoin) {
                if (LineJoin == StrokerTypes::BevelJoin)
                    calcBevelJoin(arStrokeVertex, arWidthsType, arJoinParamType, LineJoin);
            } else {
                calcRoundJoin(arStrokeVertex, arWidthsType, arJoinParamType);
            }
        } else {
            calcMiterJoin(arStrokeVertex, arWidthsType, arJoinParamType, LineJoin);
        }
    }
}

}}  // namespace Scaleform::Render
