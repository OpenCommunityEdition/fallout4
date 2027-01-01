#include "havok/behavior/custom/modifier/bseventeverynevents/bseventeveryneventsmodifier.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

void BSEventEveryNEventsModifier::activate(const hkbContext &arHkbContext) {
    if (m_calculatedNumberOfEventsBeforeSend <= 0)
        m_calculatedNumberOfEventsBeforeSend = 1;
    m_numberOfEventsSeen = 0;
    if (m_randomizeNumberOfEvents)
        ChooseNewRandomNumber(arHkbContext);
}

hkbNode *BSEventEveryNEventsModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new BSEventEveryNEventsModifier(*this);
}

bool BSEventEveryNEventsModifier::isValid(const hkbCharacter *apHkbCharacter, hkStringPtr &arStringPtr) const {
    if (m_numberOfEventsBeforeSend <= 0) {
        arStringPtr = "m_numberOfEventsBeforeSend has to be greater than zero.";
        return false;
    }
    if (m_minimumNumberOfEventsBeforeSend <= 0) {
        arStringPtr = "m_minimumNumberOfEventsBeforeSend has to be greater than zero.";
        return false;
    }
    if (m_minimumNumberOfEventsBeforeSend > m_numberOfEventsBeforeSend) {
        arStringPtr = "m_minimumNumberOfEventsBeforeSend has to be less than or equal to m_numberOfEventsBeforeSend.";
        return false;
    }
    if (m_eventToCheckFor.m_id == -1) {
        arStringPtr = "Event to check for has to be valid.";
        return false;
    }
    if (m_eventToSend.m_id == -1) {
        arStringPtr = "Event to send has to be valid.";
        return false;
    }
    return true;
}
