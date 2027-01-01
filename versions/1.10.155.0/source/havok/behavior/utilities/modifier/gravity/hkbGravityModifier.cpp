#include <xmmintrin.h>
#include "havok/behavior/utilities/modifier/gravity/hkbgravitymodifier.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"

void hkbGravityModifier::activate(const hkbContext &arHkbContext) {
    m_secondsElapsed = 0.0f;
    m_currentVelocityInMS = m_initialVelocityInMS;
}

void hkbGravityModifier::update(const hkbContext &arHkbContext, float afValue) {
    m_secondsElapsed = afValue + m_secondsElapsed;
}
