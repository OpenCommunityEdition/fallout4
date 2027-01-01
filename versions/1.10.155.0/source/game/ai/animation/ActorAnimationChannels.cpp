#include "bsmain/xinisetting.h"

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

}  // namespace
