#include "bsshader/bsshadowlight.h"

void BSShadowLight::ClearShadowMapData(unsigned int auiClearIndex) {}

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
    uiGodrayGridResolution = auiGridResolution;
}

unsigned int BSShadowLight::QGodrayGridResolution() const {
    return uiGodrayGridResolution;
}
