#include "bsmain/xinisetting.h"
#include "game/ai/camera/tweenmenucamerastate.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"

SettingT<INISettingCollection> fTweenCamRotAngle("fTweenCamRotAngle:Camera", 0.05f);
SettingT<INISettingCollection> fTweenCamRotSpeed("fTweenCamRotSpeed:Camera", 4.0f);
SettingT<INISettingCollection> fTweenCamRotClosingSpeed("fTweenCamRotClosingSpeed:Camera", 10.0f);
SettingT<INISettingCollection> fTweenCamZoomFOVMod("fTweenCamZoomFOVMod:Camera", 10.0f);
SettingT<INISettingCollection> fTweenCamZoomSpeed("fTweenCamZoomSpeed:Camera", 25.0f);

void TweenMenuCameraState::ZoomInAndCloseCamera() {
    if (!bEndingState) {
        NiPoint2 kZERO = NiPoint2::ZERO;
        fTargetAddedFOV = 0.0f;
        bEndingState = true;
        TargetAddedRot = kZERO;
    }
}
