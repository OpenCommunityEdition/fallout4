#include "bsshader/bsshadowlight.h"

void BSShadowLight::ClearShadowMapData(unsigned int auiClearIndex) {}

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
