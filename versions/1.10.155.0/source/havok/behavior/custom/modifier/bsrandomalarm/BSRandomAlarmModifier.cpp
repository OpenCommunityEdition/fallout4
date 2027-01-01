#include "havok/behavior/custom/modifier/bsrandomalarm/bsrandomalarmmodifier.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbNode *BSRandomAlarmModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new BSRandomAlarmModifier(*this);
}

void BSRandomAlarmModifier::activate(const hkbContext &arHkbContext) {
    m_secondsRemaining = ChooseNewRandomNumber(arHkbContext);
}

bool BSRandomAlarmModifier::isValid(const hkbCharacter *apHkbCharacter, hkStringPtr &arStringPtr) const {
    if (m_alarmTimeSecondsMin < 0.0f) {
        arStringPtr = "m_alarmTimeSecondsMin must be greater than or equal to zero.";
        return false;
    }
    if (m_alarmTimeSecondsMax < 0.0f) {
        arStringPtr = "m_alarmTimeSecondsMax must be greater than or equal to zero.";
        return false;
    }
    if (m_alarmTimeSecondsMin > m_alarmTimeSecondsMax) {
        arStringPtr = "m_alarmTimeSecondsMin must be less than or equal to m_alarmTimeSecondsMax.";
        return false;
    }
    if (m_alarmEvent.m_id == -1) {
        arStringPtr = "Event to send must be valid.";
        return false;
    }
    return true;
}
