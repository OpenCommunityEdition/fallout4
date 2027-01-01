#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/custom/modifier/bslimbik/bslimbikmodifier.h"

void BSLimbIKModifier::activate(const hkbContext &arHkbContext) {
    m_currentAngle = 0.0f;
}

void BSLimbIKModifier::deactivate(const hkbContext &arHkbContext) {
    m_timeStep = 0.0f;
}

void BSLimbIKModifier::update(const hkbContext &arHkbContext, float afValue) {
    m_timeStep = afValue;
}

bool BSLimbIKModifier::isValid(const hkbCharacter *apHkbCharacter, hkStringPtr &arStringPtr) const {
    if (m_startBoneIndex == -1) {
        arStringPtr.printf("The BSLimbIKModifier requires that the start bone has a valid index.");
        return false;
    }
    if (m_endBoneIndex == -1) {
        arStringPtr.printf("The BSLimbIKModifier requires that the end bone has a valid index.");
        return false;
    }
    return true;
}
