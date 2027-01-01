#include "shared/animation/bslimbikmodifierutility.h"

extern const float fHk2BSScaleSC;

BSLimbIKModifierUtilityCastInfo::BSLimbIKModifierUtilityCastInfo() : uiGroup(0), pWorld(0) {}

BSLimbIKModifierUtilityCastInfo::~BSLimbIKModifierUtilityCastInfo() {}

BSLimbIKModifierUtility::~BSLimbIKModifierUtility() {}

float BSLimbIKModifierUtility::GetConversionScaleImpl() {
    return fHk2BSScaleSC;
}
