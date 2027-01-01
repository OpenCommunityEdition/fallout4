#include "bsmain/bspointerhandle.h"
#include "bsmain/xinisetting.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/water/bgswatercollisionmanager.h"
#include "shared/water/bgswatercollisionmanager.local.h"

SettingT<INISettingCollection> fFloatingObjectFlattenedPrecisionMod("fFloatingObjectFlattenedPrecisionMod:Havok", 0.01f);

SettingT<INISettingCollection> fFloatingObjectClampOffsetForceDistanceFromCenter("fFloatingObjectClampOffsetForceDistanceFromCenter:Havok",
    0.1f);

SettingT<INISettingCollection> fFloatingObjectStartBobAtSubmergedPercent("fFloatingObjectStartBobAtSubmergedPercent:Havok", 0.25f);
SettingT<INISettingCollection> fFloatingObjectBobbingForceMultiplier("fFloatingObjectBobbingForceMultiplier:Havok", 0.1f);
SettingT<INISettingCollection> fWaterGravityFactor("fWaterGravityFactor:Havok", 0.1f);

namespace BGSWaterCollisionManager {

void Update(float afDeltaTime) {
    BGSWaterUpdateI::UpdateAll(afDeltaTime);
}

const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &RefInWater::QRefHandle() const {
    return hRef;
}

bool RefInWater::HasValidCameraBody() const {
    return CameraBodyId.value() != 0x7FFFFFFF;
}

}  // namespace BGSWaterCollisionManager
