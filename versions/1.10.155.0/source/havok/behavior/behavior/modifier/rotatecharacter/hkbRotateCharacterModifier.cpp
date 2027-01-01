#include <xmmintrin.h>
#include "havok/behavior/behavior/modifier/rotatecharacter/hkbrotatecharactermodifier.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbRotateCharacterModifier::hkbRotateCharacterModifier(const hkbRotateCharacterModifier &arHkbRotateCharacterModifier) :
                                                       hkbModifier(arHkbRotateCharacterModifier),
                                                       m_degreesPerSecond(arHkbRotateCharacterModifier.m_degreesPerSecond),
                                                       m_speedMultiplier(arHkbRotateCharacterModifier.m_speedMultiplier),
                                                       m_axisOfRotation(arHkbRotateCharacterModifier.m_axisOfRotation), m_angle(0.0f) {}

hkbNode *hkbRotateCharacterModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbRotateCharacterModifier(*this);
}

void hkbRotateCharacterModifier::activate(const hkbContext &arHkbContext) {
    m_angle = 0.0f;
}

void hkbRotateCharacterModifier::update(const hkbContext &arHkbContext, float afValue) {
    m_angle = m_degreesPerSecond * 0.017453292f * m_speedMultiplier * afValue;
}
