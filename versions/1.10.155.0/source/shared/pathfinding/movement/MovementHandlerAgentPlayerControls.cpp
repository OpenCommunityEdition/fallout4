#include "bsmain/xinisetting.h"

namespace {

SettingT<INISettingCollection> bDoPlayerControlsPickIdleSC("bDoPlayerControlsPickIdle:Controls", true);
SettingT<INISettingCollection> fDefaultAngleThresholdSC("fDefaultAngleThreshold:Controls", 60.0f);
SettingT<INISettingCollection> fDefaultWalkSpeedPercentageThresholdSC("fDefaultWalkSpeedPercentageThreshold:Controls", 0.4f);
SettingT<INISettingCollection> fLockToWalkTimeSC("fLockToWalkTime:Controls", 0.5f);
SettingT<INISettingCollection> fLockCooldownFromRunTimeSC("fLockCooldownFromRunTime:Controls", 0.1f);
SettingT<INISettingCollection> fLockedWalkAccelerationMultSC("fAccelerationDampeningMult:Controls", 1.0f);
SettingT<INISettingCollection> ThirdPersonAngularAccelerationMultSC("fThirdPersonAngularAccelerationMult:Controls", 1.5f);
SettingT<INISettingCollection> ThirdPersonTransitionExtraAngularSpeed("fThirdPersonTransitionExtraAngularSpeed", 90.0f);

}  // namespace
