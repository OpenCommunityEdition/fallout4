#include "shared/sky/moon.h"

void Moon::UpdateGameSettings(float afAngleFadeStart, float afAngleFadeEnd, float afAngleShadowEarlyFade, float afSpeed, float afZOffset,
                              unsigned int aiSize) {
    unsigned int uiSize = iSize;
    fAngleFadeStart = afAngleFadeStart;
    fAngleFadeEnd = afAngleFadeEnd;
    iSize = aiSize;
    fAngleShadowEarlyFade = afAngleShadowEarlyFade;
    fSpeed = afSpeed;
    fZOffset = afZOffset;
    if (aiSize != uiSize)
        RecreateGeometry();
}
