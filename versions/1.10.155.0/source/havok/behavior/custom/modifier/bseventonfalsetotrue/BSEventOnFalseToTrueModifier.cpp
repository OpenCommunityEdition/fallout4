#include "havok/behavior/custom/modifier/bseventonfalsetotrue/bseventonfalsetotruemodifier.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbNode *BSEventOnFalseToTrueModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new BSEventOnFalseToTrueModifier(*this);
}

bool BSEventOnFalseToTrueModifier::isValid(const hkbCharacter *apHkbCharacter, hkStringPtr &arStringPtr) const {
    if (m_EventToSend1.m_id == -1 && m_EventToSend2.m_id == -1 && m_EventToSend3.m_id == -1)
        arStringPtr = "At least one event has to be valid.";
    return arStringPtr.getLength() == 0;
}
