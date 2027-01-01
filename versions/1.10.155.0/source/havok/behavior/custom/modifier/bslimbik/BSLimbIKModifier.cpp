#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/custom/modifier/bslimbik/bslimbikmodifier.h"

BSLimbIKModifier::BSLimbIKModifier() : hkbModifier(static_cast<hkbNodeType>(115)), m_limitAngleDegrees(90.0f), m_currentAngle(0.0f),
                                   m_startBoneIndex(-1), m_endBoneIndex(-1), m_gain(0.5f), m_boneRadius(0.8f), m_castOffset(3.0f),
                                   m_timeStep(0.0f), m_pSkeletonMemory(0) {}

BSLimbIKModifier::BSLimbIKModifier(const BSLimbIKModifier &arLimbIKModifier) : hkbModifier(arLimbIKModifier),
                                   m_limitAngleDegrees(arLimbIKModifier.m_limitAngleDegrees),
                                   m_currentAngle(arLimbIKModifier.m_currentAngle), m_startBoneIndex(arLimbIKModifier.m_startBoneIndex),
                                   m_endBoneIndex(arLimbIKModifier.m_endBoneIndex), m_gain(arLimbIKModifier.m_gain),
                                   m_boneRadius(arLimbIKModifier.m_boneRadius), m_castOffset(arLimbIKModifier.m_castOffset),
                                   m_timeStep(arLimbIKModifier.m_timeStep), m_pSkeletonMemory(0) {}

void BSLimbIKModifier::activate(const hkbContext &arHkbContext) {
    m_currentAngle = 0.0f;
}

void BSLimbIKModifier::deactivate(const hkbContext &arHkbContext) {
    m_timeStep = 0.0f;
}

hkbNode *BSLimbIKModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new BSLimbIKModifier(*this);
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
