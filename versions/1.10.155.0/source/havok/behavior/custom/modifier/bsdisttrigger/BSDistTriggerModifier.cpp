#include "havok/behavior/custom/modifier/bsdisttrigger/bsdisttriggermodifier.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbNode *BSDistTriggerModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new BSDistTriggerModifier(*this);
}

bool BSDistTriggerModifier::isValid(const hkbCharacter *apHkbCharacter, hkStringPtr &arStringPtr) const {
    return true;
}
