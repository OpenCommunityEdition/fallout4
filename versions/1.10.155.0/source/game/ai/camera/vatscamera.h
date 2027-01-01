#pragma once
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class NiMatrix3;
class NiNode;
class NiPoint3;
namespace VATSCamera { class BaseState; class CameraData; class IStateTransitionCallback; struct StateOutput; }

namespace VATSCamera {

struct StateOutput {
    StateOutput() : Rotation(NiMatrix3::IDENTITY), Translation(NiPoint3::ZERO), fFOV(0.0f) {}
    NiMatrix3 Rotation;  // 0x0
    NiPoint3 Translation;  // 0x30
    float fFOV;  // 0x3c
};

class IStateTransitionCallback {
public:
    virtual void OnStateTransitionComplete() = 0;
    virtual void OnStateExit() = 0;
};

class BaseCamera {
public:
    void Update(float afTimeDelta);
    void InitCameraRoot(const NiPointer<NiNode> & aspRoot, const NiPoint3 & arInitialPosition, const NiMatrix3 & arInitialRotation, float afInitialFOV);
    void SetCurrentState(VATSCamera::BaseState * apState, float afTransitionSec);
    const VATSCamera::StateOutput & QCurrentStateData() const { return CurrentStateData; }
    void SetApplyTransform(bool abApplyTransform) { bApplyTransform = abApplyTransform; }
    void SetStateTransitionCallback(VATSCamera::IStateTransitionCallback *);
protected:
    BaseCamera();
    ~BaseCamera();
    VATSCamera::StateOutput CurrentStateData;  // 0x0
    VATSCamera::StateOutput PrevStateData;  // 0x40
    VATSCamera::BaseState * pCurrentState;  // 0x80
    VATSCamera::IStateTransitionCallback * pStateTransitionCallback;  // 0x88
    NiPointer<NiNode> spRoot;  // 0x90
    float fTransitionDurationSec;  // 0x98
    float fTransitionElapsedSec;  // 0x9c
    bool bApplyTransform;  // 0xa0
    bool bStateFirstUpdate;  // 0xa1
};

class Camera : public VATSCamera::BaseCamera {
public:
    Camera();
    ~Camera();

    template <class T, class U>
    void ActivateState(const U &arData, float afTransitionSec) {
        if (pCurrentState)
            pCurrentState->Deactivate();
        T *pactivatingState = GetState<T>();
        pactivatingState->Activate(arData);
        SetCurrentState(pactivatingState, afTransitionSec);
    }

protected:
    template <class T> T *GetState();

    VATSCamera::CameraData * pData;  // 0xb0
};

}  // namespace VATSCamera
