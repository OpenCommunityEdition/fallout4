#include "havok/behavior/behavior/modifier/evaluatehandle/hkbevaluatehandlemodifier.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbNode *hkbEvaluateHandleModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbEvaluateHandleModifier(*this);
}

void hkbEvaluateHandleModifier::update(const hkbContext &arHkbContext, float afValue) {
    m_timeSinceLastModify = afValue + m_timeSinceLastModify;
}
