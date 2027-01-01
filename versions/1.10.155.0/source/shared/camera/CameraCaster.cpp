#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/camera/cameracaster.h"
#include "shared/camera/cameracaster.local.h"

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

CameraCollisionRig::CameraCollisionRig() {
    pImpl = 0;
}

void CameraCollisionRig::SamplePoints(const NiPoint3 &arFrom, const NiPoint3 &arTo) {
    if (pImpl)
        pImpl->SamplePoints(arFrom, arTo);
}

NiPoint2 CameraCollisionRig::CalculateAdjustment() {
    NiPoint2 kPoint2;
    CameraCollisionRigImpl *thing = pImpl;
    kPoint2 = NiPoint2::ZERO;
    if (thing)
        kPoint2 = thing->CalculateAdjustment();
    return kPoint2;
}
