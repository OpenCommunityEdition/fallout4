#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/custom/modifier/bspassbytargettrigger/bspassbytargettriggermodifier.h"

hkbNode *BSPassByTargetTriggerModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new BSPassByTargetTriggerModifier(*this);
}

void BSPassByTargetTriggerModifier::activate(const hkbContext &arHkbContext) {
    m_targetPassed = true;
}

bool BSPassByTargetTriggerModifier::isValid(const hkbCharacter *apHkbCharacter, hkStringPtr &arStringPtr) const {
    return true;
}
