#include "havok/behavior/behavior/transitioneffect/blending/hkbblendingtransitioneffect.h"
#include "havok/behavior/utilities/transitioneffect/blending/holdfrom/hkbholdfromblendingtransitioneffect.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbHoldFromBlendingTransitionEffect::hkbHoldFromBlendingTransitionEffect() : m_heldFromPose(0), m_heldFromPoseSize(0),
                                                                         m_heldFromSkeleton(0) {}

hkbHoldFromBlendingTransitionEffect::hkbHoldFromBlendingTransitionEffect(const hkbHoldFromBlendingTransitionEffect &arHkbHoldFromBlendingTransitionEffect) : hkbBlendingTransitionEffect(arHkbHoldFromBlendingTransitionEffect), m_heldFromPose(0), m_heldFromPoseSize(0), m_heldFromSkeleton(0) {}

void hkbHoldFromBlendingTransitionEffect::activate(const hkbContext &arHkbContext) {
    hkbBlendingTransitionEffect::activate(arHkbContext);
    m_heldFromSkeleton = 0;
}

void hkbHoldFromBlendingTransitionEffect::update(const hkbContext &arHkbContext, float afValue) {
    hkbBlendingTransitionEffect::update(arHkbContext, afValue);
}

hkbNode *hkbHoldFromBlendingTransitionEffect::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbHoldFromBlendingTransitionEffect(*this);
}
