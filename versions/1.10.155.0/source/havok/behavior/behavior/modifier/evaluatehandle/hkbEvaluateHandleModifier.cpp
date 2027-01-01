#include "havok/behavior/behavior/modifier/evaluatehandle/hkbevaluatehandlemodifier.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"

void hkbEvaluateHandleModifier::update(const hkbContext &arHkbContext, float afValue) {
    m_timeSinceLastModify = afValue + m_timeSinceLastModify;
}
