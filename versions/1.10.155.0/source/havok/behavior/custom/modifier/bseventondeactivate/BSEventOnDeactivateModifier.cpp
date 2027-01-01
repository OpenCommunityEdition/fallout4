#include "havok/behavior/custom/modifier/bseventondeactivate/bseventondeactivatemodifier.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbNode *BSEventOnDeactivateModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new BSEventOnDeactivateModifier(*this);
}

bool BSEventOnDeactivateModifier::isValid(const hkbCharacter *apHkbCharacter, hkStringPtr &arStringPtr) const {
    if (m_event.m_id == -1)
        arStringPtr = "Event On Deactivate Modifier needs event set.";
    return m_event.m_id != -1;
}
