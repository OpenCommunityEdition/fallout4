#include "game/magic/accumulatingvaluemodifiereffect.h"
#include "game/magic/accumulatingvaluemodifiereffect.local.h"
#include "game/magic/activeeffect.h"

FindMaxMagnitudeVisitor::FindMaxMagnitudeVisitor(AccumulatingValueModifierEffect *apIgnoreEffect) : spIgnoreEffect(apIgnoreEffect),
                                                 fMaxMagnitude(-1.0f) {}

float FindMaxMagnitudeVisitor::QMaxMagnitude() const {
    return fMaxMagnitude;
}

FinishActiveEffectVisitor::FinishActiveEffectVisitor(AccumulatingValueModifierEffect *apEndingEffect) : spEndingEffect(apEndingEffect),
                                                     bFound(false) {}

bool FinishActiveEffectVisitor::QFound() const {
    return bFound;
}
