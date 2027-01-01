#include "havok/behavior/behavior/transitioneffect/blending/hkbblendingtransitioneffect.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/transitioneffect/hkbtransitioneffect.h"

bool hkbBlendingTransitionEffect::canRecycleOutput() const {
    return m_fromGenerator == m_toGenerator;
}

void hkbBlendingTransitionEffect::updateSync(const hkbContext &arHkbContext) {
    updateSync(arHkbContext, this);
}

bool hkbBlendingTransitionEffect::hasToGeneratorBeenActivatedInThisFrame() const {
    return 0.0f == m_timeInTransition;
}

bool hkbBlendingTransitionEffect::useFromGeneratorToSyncOnly() const {
    return false;
}

float hkbBlendingTransitionEffect::getTransitionDuration() const {
    return m_duration;
}

void hkbBlendingTransitionEffect::update(const hkbContext &arHkbContext, float afValue) {
    update(arHkbContext, afValue, this);
}

hkbNode *hkbBlendingTransitionEffect::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbBlendingTransitionEffect(*this);
}

float hkbBlendingTransitionEffect::getFromGeneratorBlendOutTime() {
    return m_duration;
}

float hkbBlendingTransitionEffect::getToGeneratorBlendInTime() {
    return m_duration;
}
