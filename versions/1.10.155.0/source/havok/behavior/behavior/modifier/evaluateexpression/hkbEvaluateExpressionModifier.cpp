#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/modifier/evaluateexpression/hkbevaluateexpressionmodifier.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbExpressionDataArray::hkbExpressionDataArray(const hkbExpressionDataArray &that) {
    m_expressionsData = that.m_expressionsData;
}

hkbNode *hkbEvaluateExpressionModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbEvaluateExpressionModifier(*this);
}
