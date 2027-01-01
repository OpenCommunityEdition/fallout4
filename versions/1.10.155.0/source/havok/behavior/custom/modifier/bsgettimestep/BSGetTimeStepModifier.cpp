#include "havok/behavior/custom/modifier/bsgettimestep/bsgettimestepmodifier.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"

void BSGetTimeStepModifier::update(const hkbContext &arHkbContext, float afValue) {
    m_timeStep = afValue;
}
