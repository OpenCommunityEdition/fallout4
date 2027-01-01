#include "havok/behavior/behavior/modifier/rotatecharacter/hkbrotatecharactermodifier.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"

void hkbRotateCharacterModifier::activate(const hkbContext &arHkbContext) {
    m_angle = 0.0f;
}

void hkbRotateCharacterModifier::update(const hkbContext &arHkbContext, float afValue) {
    m_angle = m_degreesPerSecond * 0.017453292f * m_speedMultiplier * afValue;
}
