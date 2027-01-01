#include "bsmain/bspointerhandle.h"
#include "bsmain/bsspring.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/gameplay/bgscamerashot.h"
#include "shared/tesforms/gameplay/bgscamerashot.local.h"
#include "shared/tesforms/world/tesobjectrefr.h"

SettingT<GameSettingCollection> bCameraShotAllowDeadzone("bCameraShotAllowDeadzone", true);
SettingT<GameSettingCollection> fCameraShotActorRadiusStrength("fCameraShotActorRadiusStrength", 0.8f);
SettingT<GameSettingCollection> fCameraShotBaseActorRadiusSpring("fCameraShotBaseActorRadiusSpring", 1.0f);
SettingT<GameSettingCollection> fCameraShotPitchAdjustSpring("fCameraShotPitchAdjustSpring", 1.0f);
SettingT<GameSettingCollection> fCameraShotPitchAdjustDist("fCameraShotPitchAdjustDist", 300.0f);
SettingT<GameSettingCollection> fCameraShotTargetReferencePosSpring("fCameraShotTargetReferencePosSpring", 10.0f);
SettingT<GameSettingCollection> fCameraShotRotationOffsetSpring("fCameraShotRotationOffsetSpring", 10.0f);

void BGSCameraShotContext::ResetPath() {
    bSynchronizedAnimActive = false;
    fCameraPosPitch = 0.0f;
    fCameraPosYaw = 0.0f;
}

BGSCameraShot::~BGSCameraShot() {
    rContext.ResetCamera();
}

void BGSCameraShot::ClearData() {
    Conditions.ClearAllConditionItems();
}

const NiPoint3 &BGSCameraShot::QCurrentCameraPos() {
    return rContext.CurrentCameraPos;
}

float BGSCameraShot::QCurrentLocationSpring() {
    return rContext.LocationSpring.fSpringConstant;
}

float BGSCameraShot::QCurrentLocationPitchSpring() {
    return rContext.LocationPitchSpring.Position;
}

float BGSCameraShot::QCurrentTargetSpring() {
    return rContext.TargetSpring.fSpringConstant;
}

const NiPoint3 &BGSCameraShot::QLocationRadiusAdjustment() {
    return rContext.LocationRadiusSpring.Position;
}

const NiPoint3 &BGSCameraShot::QRotationOffset() {
    return rContext.RotationOffsetSpring.Position;
}

void BGSCameraShot::ResetContext() {
    rContext.ResetContext();
}

void BGSCameraShot::SetEnableFOVChange(bool abEnable) {
    rContext.bEnableFOVChange = abEnable;
}

NiAVObject *BGSCameraShot::GetLocationNode() const {
    return rContext.spLocationNode;
}

NiAVObject *BGSCameraShot::GetTargetNode() const {
    return rContext.spTargetNode;
}

BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BGSCameraShot::GetAttackerRef() const {
    return rContext.hAttackerRef;
}

NiAVObject *BGSCameraShot::GetImagespaceTarget() const {
    return rContext.spImagespaceTarget;
}

void BGSCameraShot::FreeCamera() {
    rContext.ResetCamera();
}
