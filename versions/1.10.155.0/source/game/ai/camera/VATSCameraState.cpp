#include "bscore/bstpointbase.h"
#include "bsmain/xinisetting.h"
#include "game/ai/camera/vatscamerastate.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/camera/cameracaster.h"
#include "shared/misc/xgamesetting.h"

SettingT<INISettingCollection> fCameraCasterMinTargetHeight_G("fCameraCasterMinTargetHeight:Camera", 30.0f);
SettingT<GameSettingCollection> fVATSCameraCasterSpringStrength_G("fVATSCameraCasterSpringStrength", 10.0f);

VATSCameraState::~VATSCameraState() {
}

void VATSCameraState::End() {
    CollisionRig.Destroy();
    pPrevCamLocationObj = 0;
}

void VATSCameraState::GetTranslation(NiPoint3 &arTranslation) const {
    arTranslation = VATSTranslation;
}

void VATSCameraState::SetCameraRotation(float afXRot, float afYRot, float afZRot) {
    VATSRotation.x = afXRot;
    VATSRotation.y = afYRot;
    VATSRotation.z = afZRot;
}

void VATSCameraState::SetCameraTranslation(const NiPoint3 &arTranslation) {
    VATSTranslation = arTranslation;
}
