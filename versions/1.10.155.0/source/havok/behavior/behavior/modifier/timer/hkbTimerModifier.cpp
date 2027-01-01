#include "havok/behavior/behavior/modifier/timer/hkbtimermodifier.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbTimerModifier::hkbTimerModifier() : hkbModifier(HKB_NODE_TYPE_TIMER_MODIFIER), m_alarmTimeSeconds(0.0f) {
    m_alarmEvent.m_id = -1;
    m_secondsElapsed = 0.0f;
}

void hkbTimerModifier::activate(const hkbContext &arHkbContext) {
    m_secondsElapsed = 0.0f;
}

hkbNode *hkbTimerModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbTimerModifier(*this);
}
