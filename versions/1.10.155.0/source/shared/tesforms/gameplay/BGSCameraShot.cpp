#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/gameplay/bgscamerashot.local.h"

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
