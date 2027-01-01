#include "game/magic/accumulatingvaluemodifiereffect.local.h"

float FindMaxMagnitudeVisitor::QMaxMagnitude() const {
    return fMaxMagnitude;
}

bool FinishActiveEffectVisitor::QFound() const {
    return bFound;
}
