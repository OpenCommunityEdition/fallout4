#include "bsmain/bspointerhandle.h"
#include "bsmain/bsspring.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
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

BGSCameraShotContext::BGSCameraShotContext() : pPrevLocationNode(0), pPrevTargetNode(0), eCamUser(BGSCameraShot::CAM_NONE),
    bResetSprings(true), bReferenceRelative(false), bEnableFOVChange(true) {
    ResetCamera();
}

void BGSCameraShotContext::ResetPath() {
    bSynchronizedAnimActive = false;
    fCameraPosPitch = 0.0f;
    fCameraPosYaw = 0.0f;
}

void BGSCameraShotContext::ResetContext() {
    LocationSpring.Reset();
    LocationRadiusSpring.Reset();
    TargetSpring.Reset();
    RotationOffsetSpring.Reset();
    PrevCameraModel = BSFixedString::QEmptyString();
    bResetSprings = true;
    pPrevLocationNode = 0;
    pPrevTargetNode = 0;
}

namespace {

BGSCameraShotContext CamShotContext;

#ifdef BETAVERSION
BSFixedString camFlagsTag("iFlags");

BSFixedString camActionTag("eCameraAction");

BSFixedString camLocTag("eLocation");

BSFixedString camTargetTag("eTarget");

BSFixedString camPlayerMultTag("fPlayerTimeMult");

BSFixedString camTargetMultTag("fTargetTimeMult");

BSFixedString camGlobMultTag("fGlobalTimeMult");

BSFixedString camMaxTag("fMaxTime");

BSFixedString camMinTag("fMinTime");

BSFixedString camTargetPctTag("fTargetPercentBetweenActors");

BSFixedString camNearTargDistTag("fNearTargetDistance");

BSFixedString camImageModTag("ImageSpace");
#endif

}  // namespace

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
