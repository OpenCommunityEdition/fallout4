#include "havok/behavior/behavior/modifier/timer/hkbtimermodifier.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"

void hkbTimerModifier::activate(const hkbContext &arHkbContext) {
    m_secondsElapsed = 0.0f;
}
