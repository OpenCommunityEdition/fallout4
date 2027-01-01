#include "bssystem/bstsmartpointer.h"
#include "shared/camera/tescamerastate.h"

void TransitionState::SetTarget(BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> &aspTargetState, float afDuration) {
    spTargetState = aspTargetState;
    if (spTargetState) {
        spTargetState->GetRotation(EndRotation);
        spTargetState->GetTranslation(EndTranslation);
    }
    fDuration = afDuration;
}
