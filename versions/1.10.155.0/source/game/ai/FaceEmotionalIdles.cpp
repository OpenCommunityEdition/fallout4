#include "bssystem/bsfixedstring.h"
#include "game/ai/faceemotionalidles.local.h"

namespace { extern EmotionalStateMachine state; }

namespace {

void ClearCurrentStateMachineData() {
    state.uiNumStates = 0;
    state.pStateNamesA = 0;
    state.pStateDataA = 0;
    state.pTransitionOffsetsPerStateA = 0;
    state.pTransitionData = 0;
}

}  // namespace

namespace FaceEmotionalIdles {

unsigned int GetStateNames(const BSFixedString *&arpNames) {
    arpNames = state.pStateNamesA;
    return state.uiNumStates;
}

}  // namespace FaceEmotionalIdles
