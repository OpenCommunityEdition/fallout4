#include <limits.h>
#include "bscore/bsspinlock.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/faceemotionalidles.h"
#include "game/ai/faceemotionalidles.local.h"
#include "game/gameenums.h"
#include "game/interface/pipboyprimitivevalue.h"

namespace { extern EmotionalStateMachine state; }
namespace { void FreeRawData(); }
namespace { void ReleaseInternalHandle(unsigned int); }

namespace {

InternalInstanceData pInternalDataA[48];
unsigned int uiNextAvailable;

float TimeLeftInCatmullRomStep(void *apData, float afDelta) {
    const float *pdata = static_cast<const float *>(apData);
    return pdata[2] - (pdata[1] + afDelta);
}

BSSpinLock ProtectInternalDataLock;

void InitializeInternalHandleData() {
    for (unsigned int i = 0; i < 47; i++)
        pInternalDataA[i].uiCurrentState = i + 1;
    pInternalDataA[47].uiCurrentState = UINT_MAX;
    uiNextAvailable = 0;
}

void BuildNonUpdatingHandle(InternalInstanceData &arData) {
    arData.uiCurrentState = UINT_MAX;
    arData.uiCurrentTactic = UINT_MAX;
}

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

}  // namespace FaceEmotionalIdles

unsigned int FaceEmotionalIdles::InternalManagement::GetRawHandle(const InstanceData &arData) {
    return arData.uiInstanceHandle;
}

void FaceEmotionalIdles::InternalManagement::SetRawHandle(InstanceData &arData, unsigned int uiHandle) {
    arData.uiInstanceHandle = uiHandle;
}

namespace FaceEmotionalIdles {

void KillSDM() {
    FreeRawData();
}

unsigned int GetStateNames(const BSFixedString *&arpNames) {
    arpNames = state.pStateNamesA;
    return state.uiNumStates;
}

}  // namespace FaceEmotionalIdles
