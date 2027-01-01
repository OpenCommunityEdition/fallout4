#include "havok/behavior/behavior/modifier/movecharacter/hkbmovecharactermodifier.h"
#include "havok/behavior/behavior/modifier/movecharacter/hkbmovecharactermodifierutils.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"

void hkbMoveCharacterModifier::activate(const hkbContext &arHkbContext) {
    m_timeSinceLastModify = 0.0f;
}

void hkbMoveCharacterModifier::predictiveModify(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput, float afValue) {
    hkbMoveCharacterModifierUtils::modifyInternal(*this, arHkbGeneratorOutput, afValue);
}

void hkbMoveCharacterModifier::modify(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput) {
    hkbMoveCharacterModifierUtils::modifyInternal(*this, arHkbGeneratorOutput, 0.0f);
}

void hkbMoveCharacterModifier::update(const hkbContext &arHkbContext, float afValue) {
    m_timeSinceLastModify = afValue;
}
