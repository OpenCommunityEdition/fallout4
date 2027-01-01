#include "havok/behavior/behavior/modifier/timer/hkbtimermodifier.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

void hkbTimerModifier::activate(const hkbContext &arHkbContext) {
    m_secondsElapsed = 0.0f;
}

hkbNode *hkbTimerModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbTimerModifier(*this);
}
