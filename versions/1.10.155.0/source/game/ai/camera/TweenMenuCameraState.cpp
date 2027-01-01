#include <math.h>
#include "bscore/bstimer.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "game/ai/camera/tweenmenucamerastate.h"
#include "game/ai/playercharacter.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"

extern SettingT<INISettingCollection> fTweenCamRotClosingSpeed;
extern SettingT<INISettingCollection> fTweenCamRotSpeed;
extern SettingT<INISettingCollection> fTweenCamZoomSpeed;

SettingT<INISettingCollection> fTweenCamRotAngle("fTweenCamRotAngle:Camera", 0.05f);
SettingT<INISettingCollection> fTweenCamRotSpeed("fTweenCamRotSpeed:Camera", 4.0f);
SettingT<INISettingCollection> fTweenCamRotClosingSpeed("fTweenCamRotClosingSpeed:Camera", 10.0f);
SettingT<INISettingCollection> fTweenCamZoomFOVMod("fTweenCamZoomFOVMod:Camera", 10.0f);
SettingT<INISettingCollection> fTweenCamZoomSpeed("fTweenCamZoomSpeed:Camera", 25.0f);

void TweenMenuCameraState::GetRotation(NiQuaternion &arRotation) const {
    NiQuaternion addedRot;
    addedRot.FromEulerAnglesXYZ(CurrentAddedRot.x, 0.0f, CurrentAddedRot.y);
    NiQuaternion qtemp = InitialRotation;
    NiQuaternion kQuaternion = qtemp *= addedRot;
    arRotation = kQuaternion;
}

void TweenMenuCameraState::UpdateInterpolation() {
    if (CurrentAddedRot != TargetAddedRot) {
        NiPoint2 deltaVec = TargetAddedRot - CurrentAddedRot;
        NiPoint2 step = deltaVec * appTimer.QRealTimeDeltaSeconds();
        float fdelta = bEndingState ? fTweenCamRotClosingSpeed.uValue.f : fTweenCamRotSpeed.uValue.f;
        step *= fdelta;
        if (step.SqrLength() > (TargetAddedRot - CurrentAddedRot).SqrLength())
            CurrentAddedRot = TargetAddedRot;
        else
            CurrentAddedRot += step;
    }
    if (fCurrentAddedFOV != fTargetAddedFOV) {
        float fovStep = fTweenCamZoomSpeed.uValue.f * appTimer.QRealTimeDeltaSeconds();
        if (fabsf(fovStep) > fabsf(fTargetAddedFOV - fCurrentAddedFOV)) {
            fCurrentAddedFOV = fTargetAddedFOV;
        } else if (fTargetAddedFOV < fCurrentAddedFOV)
            fCurrentAddedFOV -= fovStep;
        else
            fCurrentAddedFOV += fovStep;
    }
}

void TweenMenuCameraState::ZoomInAndCloseCamera() {
    if (!bEndingState) {
        NiPoint2 kZERO = NiPoint2::ZERO;
        fTargetAddedFOV = 0.0f;
        bEndingState = true;
        TargetAddedRot = kZERO;
    }
}
