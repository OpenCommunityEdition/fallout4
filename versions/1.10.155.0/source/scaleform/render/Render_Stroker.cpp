#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_stroker.h"
#include "scaleform/render/render_toleranceparams.h"

namespace Scaleform { namespace Render {

void StrokePath::Clear() {
    Path.Clear();
}

void StrokePath::ClearAndRelease() {
    Path.ClearAndRelease();
}

void Stroker::SetToleranceParam(const ToleranceParams &arToleranceParams) {
    CurveTolerance = arToleranceParams.CurveTolerance;
    IntersectionEpsilon = arToleranceParams.IntersectionEpsilon;
}

void Stroker::ClosePath() {
    Path.ClosePath();
    Closed = true;
}

void StrokeSorter::AddQuad(float afValue, float afValue2, float afValue3, float afValue4) {
    AddVertexNV(afValue, afValue2, 2);
    AddVertexNV(afValue3, afValue4, 2);
}

void StrokeSorter::AddCubic(float afValue, float afValue2, float afValue3, float afValue4, float afValue5, float afValue6) {
    AddVertexNV(afValue, afValue2, 3);
    AddVertexNV(afValue3, afValue4, 3);
    AddVertexNV(afValue5, afValue6, 3);
}

}}  // namespace Scaleform::Render
