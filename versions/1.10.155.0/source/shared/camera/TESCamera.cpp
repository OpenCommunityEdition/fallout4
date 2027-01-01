#include "bscore/bstpoint2.h"
#include "bscore/bstpoint3.h"
#include "bscore/bstpointbase.h"
#include "shared/camera/tescamera.h"

void TESCamera::AddRotationInput(float afPitch, float afYaw) {
    RotationInput.x = afYaw + RotationInput.x;
    RotationInput.y -= afPitch;
}

void TESCamera::AddTranslationInput(float afX, float afY, float afZ) {
    TranslationInput.x = afX + TranslationInput.x;
    TranslationInput.y = afY + TranslationInput.y;
    TranslationInput.z = afZ + TranslationInput.z;
}

void TESCamera::AddZoomInput(float afZoom) {
    fZoomInput = afZoom + fZoomInput;
}
