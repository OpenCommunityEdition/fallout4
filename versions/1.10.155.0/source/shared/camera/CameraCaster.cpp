#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/camera/cameracaster.h"
#include "shared/camera/cameracaster.local.h"

extern const float DEG_1;

SettingT<INISettingCollection> fCameraCasterFadeSittingRadius("fCameraCasterFadeSittingRadius:HAVOK", 45.0f);
SettingT<INISettingCollection> fActorFadeOutLimit_G("fActorFadeOutLimit:Camera", 30.0f);
SettingT<INISettingCollection> fActorFadeOutBoundMax("fActorFadeOutBoundMax:Camera", 100.0f);

namespace CameraCaster {

unsigned int GetCollisionGroup() {
    return 9;
}

}  // namespace CameraCaster

SettingT<INISettingCollection> fCameraCollisionRigSpring("fCameraCollisionRigSpring:Camera", 30.0f);
SettingT<INISettingCollection> fCameraCollisionRigSphereRadius("fCameraCollisionRigSphereRadius:Camera", 12.0f);
SettingT<INISettingCollection> fCameraCollisionRigCastLength("fCameraCollisionRigCastLength:Camera", 150.0f);

void CameraCollisionRigImpl::Reset() {
    AdjustmentSpring.Reset();
}

float CameraCollisionRigImpl::CalculateSampleYawOffset(unsigned int auiColumn) {
    return static_cast<float>(auiColumn) * fColSpreadRad + fStartColOffsetRad;
}

float CameraCollisionRigImpl::CalculateSamplePitchOffset(unsigned int auiRow) {
    return static_cast<float>(auiRow) * fRowSpreadRad + fStartRowOffsetRad;
}

const float CameraCollisionRigImpl::fRowSpreadRad = DEG_1 * 15.0f;
const float CameraCollisionRigImpl::fColSpreadRad = DEG_1 * 24.0f;
const float CameraCollisionRigImpl::fStartRowOffsetRad = CameraCollisionRigImpl::fRowSpreadRad * 3.0f * -0.5f;
const float CameraCollisionRigImpl::fStartColOffsetRad = CameraCollisionRigImpl::fColSpreadRad * 4.0f * -0.5f;

CameraCollisionRig::CameraCollisionRig() {
    pImpl = 0;
}

void CameraCollisionRig::SamplePoints(const NiPoint3 &arFrom, const NiPoint3 &arTo) {
    if (pImpl)
        pImpl->SamplePoints(arFrom, arTo);
}
