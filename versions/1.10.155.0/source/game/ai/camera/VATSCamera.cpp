#include "game/ai/camera/vatscamera.h"
#include "game/ai/camera/vatscamerastates.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

VATSCamera::BaseCamera::BaseCamera() : pCurrentState(0), pStateTransitionCallback(0), fTransitionDurationSec(0.0f),
    fTransitionElapsedSec(0.0f), bApplyTransform(true), bStateFirstUpdate(false) {
}

void VATSCamera::BaseCamera::InitCameraRoot(const NiPointer<NiNode> &aspRoot, const NiPoint3 &arInitialPosition,
    const NiMatrix3 &arInitialRotation, float afInitialFOV) {
    spRoot = aspRoot;
    CurrentStateData.Translation = arInitialPosition;
    CurrentStateData.Rotation = arInitialRotation;
    CurrentStateData.fFOV = afInitialFOV;
    PrevStateData = CurrentStateData;
}

void VATSCamera::BaseCamera::SetCurrentState(VATSCamera::BaseState *apState, float afTransitionSec) {
    if (pCurrentState) {
        PrevStateData = CurrentStateData;
        if (pStateTransitionCallback)
            pStateTransitionCallback->OnStateExit();
    }
    fTransitionDurationSec = afTransitionSec;
    fTransitionElapsedSec = 0.0f;
    pCurrentState = apState;
    bStateFirstUpdate = true;
}
