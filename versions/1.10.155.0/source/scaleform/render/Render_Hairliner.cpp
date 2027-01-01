#include "scaleform/render/render_hairliner.h"
#include "scaleform/render/render_toleranceparams.h"

namespace Scaleform { namespace Render {

void Hairliner::SetToleranceParam(const ToleranceParams &arToleranceParams) {
    Epsilon = arToleranceParams.Epsilon;
    IntersectionEpsilon = arToleranceParams.IntersectionEpsilon;
}

bool Hairliner::cmpHorizontalEdges(const Hairliner::HorizontalEdgeType &arHorizontalEdgeType,
                                   const Hairliner::HorizontalEdgeType &arHorizontalEdgeType2) {
    return arHorizontalEdgeType2.y > arHorizontalEdgeType.y;
}

bool Hairliner::cmpEdges(const Hairliner::FanEdgeType &arFanEdgeType, const Hairliner::FanEdgeType &arFanEdgeType2) {
    if (arFanEdgeType.node1 != arFanEdgeType2.node1)
        return arFanEdgeType.node1 < arFanEdgeType2.node1;
    return arFanEdgeType2.slope > arFanEdgeType.slope;
}

void Hairliner::emitEdge(Hairliner::MonoChainType *apMonoChainType, unsigned int auiValue) {
    if (apMonoChainType->prevVertex != 0xFFFFFFFF && apMonoChainType->prevVertex != auiValue)
        emitEdge(apMonoChainType->prevVertex, auiValue);
    apMonoChainType->prevVertex = auiValue;
}

void Hairliner::emitEdge(Hairliner::HorizontalEdgeType *apHorizontalEdgeType, unsigned int auiValue) {
    if (apHorizontalEdgeType->rv != 0xFFFFFFFF && apHorizontalEdgeType->rv != auiValue)
        emitEdge(apHorizontalEdgeType->rv, auiValue);
    apHorizontalEdgeType->rv = auiValue;
}

}}  // namespace Scaleform::Render
