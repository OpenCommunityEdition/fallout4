#include "bscore/bstpoint2.h"
#include "bscore/bstpoint3.h"
#include "bscore/bstpointbase.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/camera/tescamera.h"
#include "shared/camera/tescamerastate.h"

TESCamera::~TESCamera() {}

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

void TESCamera::SetState(TESCameraState *apState) {
    if (spCurrentState)
        spCurrentState->End();
    spCurrentState = apState;
    if (spCurrentState)
        spCurrentState->Begin();
}

void TESCamera::SetCameraRoot(NiNode *apCameraRoot) {
    spCameraRoot = apCameraRoot;
}

void TESCamera::SetEnabled(bool abEnabled) {
    bEnabled = abEnabled;
}
