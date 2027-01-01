#include "bscore/bstimer.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/camera/playercameratransitionstate.h"
#include "game/ai/playercharacter.h"
#include "shared/camera/tescamerastate.h"

void PlayerCameraTransitionState::SetTargets(const BSTSmartPointer<TESCameraState> &arStartState,
    const BSTSmartPointer<TESCameraState> &arEndState, unsigned int auiDuration,
    PlayerCameraTransitionState::InterpolationType aeInterpType) {
    if (!arStartState || !arEndState) {
        bUpdateStartState = false;
        bUpdateEndState = false;
        return;
    }
    spStartState = arStartState;
    spEndState = arEndState;
    uiDuration = auiDuration;
    eInterpolation = aeInterpType;
    bUpdateStartState = false;
    bUpdateEndState = false;
}

void PlayerCameraTransitionState::Begin() {
    uiStartTime = appTimer.QTimeMS();
}
