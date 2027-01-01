#include "bscore/bsassert.h"
#include "bsshader/bsshadowlight.h"

#undef BS_FILE
#define BS_FILE "BSShadowLight.cpp"

void BSShadowLight::ClearShadowMapData(unsigned int auiClearIndex) {
    BSASSERT(101, auiClearIndex < uiShadowMapCount, "BSShadowLight::ClearShadowMapData - invalid index");
}

void BSShadowLight::SetGodrayEmitter(bool abIsEmitter) {
    bIsGodrayEmitter = abIsEmitter;
}

bool BSShadowLight::QIsGodrayEmitter() const {
    return bIsGodrayEmitter;
}

void BSShadowLight::SetGodrayIntensity(float afIntensity) {
    fGodrayIntensity = afIntensity;
}

float BSShadowLight::QGodrayIntensity() const {
    return fGodrayIntensity;
}

void BSShadowLight::SetGodrayNearClipDistance(float afNearClipDistance) {
    fGodrayNearClipDistance = afNearClipDistance;
}

float BSShadowLight::QGodrayNearClipDistance() const {
    return fGodrayNearClipDistance;
}

void BSShadowLight::SetGodrayGridResolution(unsigned int auiGridResolution) {
    BSASSERT(327, auiGridResolution != 0, "Attempted to set a Godray grid resolution of 0");
    uiGodrayGridResolution = auiGridResolution;
}

unsigned int BSShadowLight::QGodrayGridResolution() const {
    return uiGodrayGridResolution;
}
