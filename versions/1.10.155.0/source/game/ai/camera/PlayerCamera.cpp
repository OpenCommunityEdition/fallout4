#include "bsmain/xinisetting.h"
#include "game/ai/camera/playercamera.h"
#include "shared/camera/tescamerastate.h"

namespace CameraCaster { unsigned int GetCollisionGroup(); }

SettingT<INISettingCollection> bDisableAutoVanityMode_G("bDisableAutoVanityMode:Camera", false);
SettingT<INISettingCollection> bForceAutoVanityMode_G("bForceAutoVanityMode:Camera", false);
SettingT<INISettingCollection> fCameraCasterSize_G("fCameraCasterSize:Camera", 15.0f);
SettingT<INISettingCollection> fCameraCasterTargetPASize_G("fCameraCasterTargetPASize:Camera", 15.0f);
SettingT<INISettingCollection> fCameraCasterTargetFurnitureSize_G("fCameraCasterTargetFurnitureSize:Camera", 40.0f);
SettingT<INISettingCollection> fCameraCasterTargetSize_G("fCameraCasterTargetSize:Camera", 8.0f);
SettingT<INISettingCollection> fCameraCasterBleedOutSize_G("fCameraCasterBleedOutSize:Camera", 17.0f);
SettingT<INISettingCollection> fCameraCasterDialogueSize_G("fCameraCasterDialogueSize:Camera", 3.0f);
SettingT<INISettingCollection> fCharControllerCheckHeightOffset_G("fCharControllerCheckHeightOffset:Camera", 124.0f);
SettingT<INISettingCollection> fLookingSpeed_G("fLookingSpeed:Camera", 0.1f);
SettingT<INISettingCollection> fMinTimeInvisible_G("fMinTimeInvisible:Camera", 0.05f);
SettingT<INISettingCollection> iHorseTransitionMillis_G("iHorseTransitionMillis:Camera", 500);
SettingT<INISettingCollection> iBleedoutTransitionMillis_G("iBleedoutTransitionMillis:Camera", 500);
SettingT<INISettingCollection> iAnimatedTransitionMillis_G("iAnimatedTransitionMillis:Camera", 1000);
SettingT<INISettingCollection> iDialogueTransitionMillis_G("iDialogueTransitionMillis:Camera", 500);
SettingT<INISettingCollection> fHorseDismountYawCorrection("fHorseDismountYawCorrection:Camera", 0.32f);
SettingT<INISettingCollection> fPitchZeroBlendTime_G("fPitchZeroBlendTime:Camera", 0.75f);
SettingT<INISettingCollection> fDefaultEyeHeightSC("fDefaultEyeHeight:Camera", 120.0f);

void PlayerCamera::UpdateTrailerCameraMode() {
    if (bTrailerCameraMode)
        CameraStatesA[3]->Update(CameraStatesA[3]);
}

unsigned int PlayerCamera::GetCameraCasterCollisionGroup() const {
    return CameraCaster::GetCollisionGroup();
}
