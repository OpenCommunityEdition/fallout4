#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/custom/modifier/bstimer/bstimermodifier.h"

hkbNode *BSTimerModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new BSTimerModifier(*this);
}

void BSTimerModifier::activate(const hkbContext &arHkbContext) {
    m_secondsElapsed = 0.0f;
}
