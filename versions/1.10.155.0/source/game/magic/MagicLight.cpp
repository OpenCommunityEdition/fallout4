#include "game/magic/magiclight.h"

void MagicLight::Fade(bool abIn, float afTime) {
    fFadeTargetTime = afTime;
    bFadeIn = abIn;
    fFadeTimer = 0.0f;
}
