#include "bssystem/bsfixedstring.h"
#include "game/ai/faceemotionalidles.h"
#include "game/ai/faceemotionalidles.local.h"

namespace { extern EmotionalStateMachine state; }
namespace { void FreeRawData(); }
namespace { void ReleaseInternalHandle(unsigned int); }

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

InstanceData::InstanceData() : uiInstanceHandle(0xFFFFFFFF) {}

InstanceData::~InstanceData() {
    ReleaseInternalHandle(uiInstanceHandle);
}

InstanceData::InstanceData(InstanceData &arData) : uiInstanceHandle(arData.uiInstanceHandle) {
    arData.uiInstanceHandle = 0xFFFFFFFF;
}

InstanceData &InstanceData::operator=(InstanceData &arData) {
    ReleaseInternalHandle(uiInstanceHandle);
    uiInstanceHandle = arData.uiInstanceHandle;
    arData.uiInstanceHandle = 0xFFFFFFFF;
    return *this;
}

void KillSDM() {
    FreeRawData();
}

unsigned int GetStateNames(const BSFixedString *&arpNames) {
    arpNames = state.pStateNamesA;
    return state.uiNumStates;
}

}  // namespace FaceEmotionalIdles
