#include "scaleform/render/render_tessellator.h"
#include "scaleform/render/render_toleranceparams.h"

namespace Scaleform { namespace Render {

void Tessellator::SetToleranceParam(const ToleranceParams &arToleranceParams) {
    float fEpsilon = arToleranceParams.Epsilon;
    Epsilon = fEpsilon;
    HasEpsilon = fEpsilon > 0.0f;
    IntersectionEpsilon = arToleranceParams.IntersectionEpsilon;
}

void Tessellator::SetEdgeAAWidth(float afValue) {
    EdgeAAWidth = afValue;
    EdgeAAFlag = afValue > 0.0f;
}

void Tessellator::SetFillRule(Tessellator::FillRuleType aeFillRuleType) {
    if (aeFillRuleType == FillStroker) {
        FillRule = FillNonZero;
        StrokerMode = true;
    } else {
        FillRule = aeFillRuleType;
        StrokerMode = false;
    }
}

bool Tessellator::cmpIntersectionY(const Tessellator::IntersectionType &arIntersectionType,
                                   const Tessellator::IntersectionType &arIntersectionType2) {
    return arIntersectionType2.y > arIntersectionType.y;
}

bool Tessellator::cmpStrokerEdges(const Tessellator::StrokerEdgeType &arStrokerEdgeType,
                                  const Tessellator::StrokerEdgeType &arStrokerEdgeType2) {
    if ((arStrokerEdgeType.node1 & 0xFFFFFFF) != (arStrokerEdgeType2.node1 & 0xFFFFFFF))
        return (arStrokerEdgeType.node1 & 0xFFFFFFF) < (arStrokerEdgeType2.node1 & 0xFFFFFFF);
    return (arStrokerEdgeType.node2 & 0xFFFFFFF) < (arStrokerEdgeType2.node2 & 0xFFFFFFF);
}

bool Tessellator::cmpStrokerNode1(const Tessellator::StrokerEdgeType &arStrokerEdgeType, unsigned int auiValue) {
    return (arStrokerEdgeType.node1 & 0xFFFFFFF) < (auiValue & 0xFFFFFFF);
}

void Tessellator::resetMonotone(Tessellator::MonotoneType *apMonotoneType, unsigned int auiValue) {
    apMonotoneType->d.m.lastIdx = 0xFFFFFFFF;
    apMonotoneType->d.m.prevIdx1 = 0xFFFFFFFF;
    apMonotoneType->d.m.prevIdx2 = 0xFFFFFFFF;
    apMonotoneType->start = 0;
    apMonotoneType->lowerBase = 0;
    apMonotoneType->style = auiValue;
}

}}  // namespace Scaleform::Render
