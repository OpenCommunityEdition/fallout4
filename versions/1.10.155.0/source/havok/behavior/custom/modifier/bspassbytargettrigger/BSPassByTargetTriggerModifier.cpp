#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/custom/modifier/bspassbytargettrigger/bspassbytargettriggermodifier.h"

void BSPassByTargetTriggerModifier::activate(const hkbContext &arHkbContext) {
    m_targetPassed = true;
}

bool BSPassByTargetTriggerModifier::isValid(const hkbCharacter *apHkbCharacter, hkStringPtr &arStringPtr) const {
    return true;
}
