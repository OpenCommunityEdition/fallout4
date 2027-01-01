#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bshavok/hclbsclothparameterizedwindaction.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/cloth/cloth/action/simplewind/hclsimplewindaction.h"

float goodNoiseFunction(float);

float defaultNoiseFunction(float x) {
    return sinf(x * 2.0f * 3.1415927f);
}

float goodNoiseFunction(float x) {
    return sinf(sinf(x) * 3.1415927f) * 3.0f - cosf(cosf(x) * 3.1415927f) * 2.0f;
}

float fastNoiseFunction(float x) {
    return sinf(x * 3.1415927f) * 3.0f - cosf(cosf(x) * 3.1415927f) * 2.0f + 1.0f;
}

hclBSClothParameterizedWindAction::hclBSClothParameterizedWindAction(const hkVector4f &windDirection) : hclSimpleWindAction(windDirection),
                                                                     aUpdateFunction(goodNoiseFunction), bActive(false) {}

void hclBSClothParameterizedWindAction::step(float timestep) {
    m_currentTime = timestep + m_currentTime;
    if (bActive)
        _updateAirVelocity();
}
