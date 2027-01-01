#include "bsanimation/animationspeedinformation.h"
#include "bscore/bstobjectarena.h"
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"

namespace {

SettingT<INISettingCollection> fDirectionDeadZoneS("fDirectionDeadZone", 0.025f);
SettingT<INISettingCollection> fRotationSpeedDeltaSmoothedMaxSpeedSC("fRotationSpeedDeltaSmoothedMaxSpeed:Animation", 150.0f);
SettingT<INISettingCollection> fRotationSpeedDeltaSmoothedMaxAccelerationSC("fRotationSpeedDeltaSmoothedMaxAcceleration:Animation", 5.0f);
SettingT<INISettingCollection> fRotationSpeedBlendOutTimeSC("fRotationSpeedBlendOutTime:Animation", 1.5f);
SettingT<INISettingCollection> fPlayerFirstSpeedDeltaSmoothedMaxSpeedSC("fPlayerFirstSpeedDeltaSmoothedMaxSpeed:Animation", 1000.0f);

SettingT<INISettingCollection> fPlayerFirstSpeedDeltaSmoothedMaxAccelerationSC("fPlayerFirstSpeedDeltaSmoothedMaxAcceleration:Animation",
    10.0f);

SettingT<INISettingCollection> fPlayerFirstSpeedBlendOutTimeSC("fPlayerFirstSpeedBlendOutTime:Animation", 0.25f);
SettingT<INISettingCollection> fDirectionSmoothedMaxSpeedSC("fDirectionSmoothedMaxSpeed:Animation", 0.25f);
SettingT<INISettingCollection> fDirectionSmoothedAccelerationSC("fDirectionSmoothedAcceleration:Animation", 2.0f);
SettingT<INISettingCollection> fControllerXMaxSC("fControllerXMax:Animation", 0.5f);
SettingT<INISettingCollection> fControllerYMaxSC("fControllerYMax:Animation", 0.5f);
SettingT<INISettingCollection> fControllerXSpeedSC("fControllerXSpeed:Animation", 0.9f);
SettingT<INISettingCollection> fControllerYSpeedSC("fControllerYSpeed:Animation", 1.0f);
SettingT<INISettingCollection> fControllerIronSightMultSC("fControllerIronSightMult:Animation", 0.45f);
SettingT<INISettingCollection> fControllerXOffsetSC("fControllerXOffset:Animation", 0.5f);
SettingT<INISettingCollection> fControllerYOffsetSC("fControllerYOffset:Animation", 0.5f);

void QueueActorAction(const Actor &arActorC, const DEFAULT_OBJECT &arAction) {
    if (arActorC.GetCurrentAIProcess())
        arActorC.GetCurrentAIProcess()->QueueAnimationAction(arAction);
}

void QueueActorAdjustments(const Actor &arActorC, const BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment,
                           BSTObjectArenaScrapAlloc, 16> &arAdjustmentAC) {
    if (arActorC.GetCurrentAIProcess())
        arActorC.GetCurrentAIProcess()->QueueAnimationGraphAdjustments(arAdjustmentAC);
}

void GetLastActorAdjustments(const Actor &arActorC, BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment,
                             BSTObjectArenaScrapAlloc, 16> &arLastAdjustmentA) {
    if (arActorC.GetCurrentAIProcess())
        arActorC.GetCurrentAIProcess()->GetLastQueuedAnimationGraphAdjustments(arLastAdjustmentA);
}

}  // namespace
