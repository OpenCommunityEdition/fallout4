#pragma once

class BSFixedString;
namespace FaceEmotionalIdles { struct InstanceData; }

namespace `anonymous-namespace' {

enum StateIdentifiers {
    uiBlendInC,
    uiSinusoidalC,
    uiMaintainC,
    uiDialogueC,
    uiMaintainThenBlendC,
    uiCatmullRomSplineStartC,
    uiCatmullRomSplineContinueC,
    uiCatmullRomSplineEndC,
    uiStateIdentifiersCountC,
};

struct EmotionalStateMachine {
    unsigned int uiESMTransitionSize;  // 0x0
    unsigned int uiNumStates;  // 0x4
    BSFixedString * pStateNamesA;  // 0x8
    float * pStateDataA;  // 0x10
    unsigned int * pTransitionOffsetsPerStateA;  // 0x18
    unsigned char * pTransitionData;  // 0x20
};

struct InternalInstanceData {
    unsigned int uiCurrentState;  // 0x0
    unsigned int uiCurrentTactic;  // 0x4
    unsigned char pTransitionData[28];  // 0x8
};

}  // namespace `anonymous-namespace'

namespace FaceEmotionalIdles {

struct InternalManagement {
    static unsigned int GetRawHandle(const FaceEmotionalIdles::InstanceData & arData);
    static void SetRawHandle(FaceEmotionalIdles::InstanceData & arData, unsigned int uiHandle);
};

}  // namespace FaceEmotionalIdles
