#include <xmmintrin.h>
#include "havok/behavior/behavior/modifier/movecharacter/hkbmovecharactermodifier.h"
#include "havok/behavior/behavior/modifier/movecharacter/hkbmovecharactermodifierutils.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbMoveCharacterModifier::hkbMoveCharacterModifier(const hkbMoveCharacterModifier &arHkbMoveCharacterModifier) :
                                                   hkbModifier(arHkbMoveCharacterModifier),
                                                   m_offsetPerSecondMS(arHkbMoveCharacterModifier.m_offsetPerSecondMS),
                                                   m_timeSinceLastModify(0.0f) {}

void hkbMoveCharacterModifier::activate(const hkbContext &arHkbContext) {
    m_timeSinceLastModify = 0.0f;
}

hkbNode *hkbMoveCharacterModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbMoveCharacterModifier(*this);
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
