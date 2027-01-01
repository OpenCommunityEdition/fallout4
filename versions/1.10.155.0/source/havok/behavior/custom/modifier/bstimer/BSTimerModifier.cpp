#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/custom/modifier/bstimer/bstimermodifier.h"

void BSTimerModifier::activate(const hkbContext &arHkbContext) {
    m_secondsElapsed = 0.0f;
}
