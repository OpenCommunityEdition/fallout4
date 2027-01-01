#include "bsmain/xinisetting.h"
#include "shared/camera/cameracaster.local.h"

SettingT<INISettingCollection> fCameraCasterFadeSittingRadius("fCameraCasterFadeSittingRadius:HAVOK", 45.0f);
SettingT<INISettingCollection> fActorFadeOutLimit_G("fActorFadeOutLimit:Camera", 30.0f);
SettingT<INISettingCollection> fActorFadeOutBoundMax("fActorFadeOutBoundMax:Camera", 100.0f);
SettingT<INISettingCollection> fCameraCollisionRigSpring("fCameraCollisionRigSpring:Camera", 30.0f);
SettingT<INISettingCollection> fCameraCollisionRigSphereRadius("fCameraCollisionRigSphereRadius:Camera", 12.0f);
SettingT<INISettingCollection> fCameraCollisionRigCastLength("fCameraCollisionRigCastLength:Camera", 150.0f);

float CameraCollisionRigImpl::CalculateSampleYawOffset(unsigned int auiColumn) {
    return static_cast<float>(auiColumn) * fColSpreadRad + fStartColOffsetRad;
}

float CameraCollisionRigImpl::CalculateSamplePitchOffset(unsigned int auiRow) {
    return static_cast<float>(auiRow) * fRowSpreadRad + fStartRowOffsetRad;
}
