#include "havok/behavior/behavior/transitioneffect/blending/extrapolating/hkbextrapolatingtransitioneffect.h"
#include "havok/behavior/behavior/transitioneffect/blending/hkbblendingtransitioneffect.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/transitioneffect/hkbtransitioneffect.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hkbExtrapolatingTransitionEffect::update(const hkbContext &arHkbContext, float afValue) {
    hkbBlendingTransitionEffect::update(arHkbContext, afValue);
    (!arHkbContext.m_rootBehavior ? arHkbContext.m_character->getBehavior() :
        arHkbContext.m_rootBehavior)->requestUpdateActiveNodes(arHkbContext, this, m_isFromGeneratorActive &&
        (m_additivePose.getSize() > 0 || 0.0f > m_timeRemaining));
}

bool hkbExtrapolatingTransitionEffect::canRecycleOutput() const {
    return m_isFromGeneratorActive;
}

bool hkbExtrapolatingTransitionEffect::hasToGeneratorBeenActivatedInThisFrame() const {
    if ((m_timeInTransition == 0.0f || !m_additivePose.getSize()) && !m_isFromGeneratorActive)
        return true;
    return false;
}

bool hkbExtrapolatingTransitionEffect::useFromGeneratorToSyncOnly() const {
    return m_isFromGeneratorActive || 0.0f == m_timeInTransition || m_additivePose.getSize() == 0;
}

float hkbExtrapolatingTransitionEffect::getTransitionDuration() const {
    if (m_isFromGeneratorActive)
        return m_duration;
    return m_toGeneratorDuration;
}

bool hkbExtrapolatingTransitionEffect::isDone() {
    return 0.0f < m_timeInTransition && (m_fromGenerator == m_toGenerator || (0.0f >= m_timeRemaining && !m_isFromGeneratorActive));
}

hkbNode *hkbExtrapolatingTransitionEffect::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbExtrapolatingTransitionEffect(*this);
}
