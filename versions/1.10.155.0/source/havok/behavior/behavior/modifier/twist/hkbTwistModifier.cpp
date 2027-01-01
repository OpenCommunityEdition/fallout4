#include "havok/behavior/behavior/modifier/twist/hkbtwistmodifier.h"
#include "havok/behavior/behavior/modifier/twist/hkbtwistmodifierutils.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/character/hkbcharactersetup.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"

void hkbTwistModifier::modify(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput) {
    hkbTwistModifierUtils::modifyInternal(*this, arHkbContext.m_character->getSetup()->m_animationSkeleton, arHkbGeneratorOutput);
}

void hkbTwistModifier::predictiveModify(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput, float afValue) {
    modify(arHkbContext, arHkbGeneratorOutput);
}

void hkbTwistModifier::getBonesForChain(short &arValue, short &arValue2) const {
    arValue = m_startBoneIndex;
    short sEndBoneIndex = m_endBoneIndex;
    arValue2 = sEndBoneIndex;
    if (arValue > sEndBoneIndex) {
        arValue = m_endBoneIndex;
        arValue2 = m_startBoneIndex;
    }
}
