#include "bshavok/bhknpcollisionobject.h"
#include "bsmain/bscurrent.h"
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

bool FindByHandle(const RefInWater *apObject1, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aHandle) {
    return apObject1->QRefHandle() == aHandle;
}

void BGSWaterUpdateI::SetDisabled(bool abDisabled) {
    if (abDisabled) {
        uiFlags |= 1;
        ResetAllWaterRefData();
    } else {
        uiFlags &= ~0x1;
    }
}

void BGSWaterUpdateI::SetCurrent(BSCurrent::ActionArray *apCurrents) {
    pCurrents = apCurrents;
}

void BGSWaterUpdateI::SetAllEnabled(bool abEnabled) {
    for (BGSWaterUpdateI *pHead2 = pHead; pHead2; pHead2 = pHead2->pNext) {
        if (!abEnabled) {
            pHead2->uiFlags |= 1;
            pHead2->ResetAllWaterRefData();
        } else {
            pHead2->uiFlags &= ~0x1;
        }
    }
}

void BGSWaterUpdateI::RefreshCameraInWater() {}

bool BGSWaterUpdateI::GetIsSwimmable() const {
    return true;
}

void BGSWaterUpdateI::UpdateCameraInWater() {
    for (BGSWaterUpdateI *pHead2 = pHead; pHead2; pHead2 = pHead2->pNext) {
        if (pHead2->IsEnabled())
            pHead2->RefreshCameraInWater();
    }
}

#ifdef BETAVERSION
const char *bhkPlaceableWater::QName() const {
    return "placeable water";
}
#endif

void bhkPlaceableWater::RefreshCameraInWater() {}

void bhkWaterfall::ResetAllWaterRefData() const {}

bool bhkWaterfall::GetIsSwimmable() const {
    return false;
}

float bhkWaterfall::GetWaterHeight() const {
    return 0.0f;
}

#ifdef BETAVERSION
const char *bhkWaterfall::QName() const {
    return "waterfall";
}
#endif

bool AutoWater::IsEnabled() const {
    return (uiFlags & 1) == 0 && spColObj;
}

#ifdef BETAVERSION
const char *AutoWater::QName() const {
    return "autowater";
}
#endif

}  // namespace BGSWaterCollisionManager
