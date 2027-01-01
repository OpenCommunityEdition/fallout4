#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> uDelayBetweenLastObjectiveAndQuestCompleteOrFailed("uDelayBetweenLastObjectiveAndQuestCompleteOrFailed:Interface",
    1000u);

SettingT<INISettingCollection> uLocationTextDisplayTime("uLocationTextDisplayTime:Interface", 4000u);
SettingT<INISettingCollection> uQuestVignetteDisplayTime_Max("uQuestVignetteDisplayTime_Max:Interface", 10000u);
SettingT<INISettingCollection> uQuestVignetteDisplayTime_Min("uQuestVignetteDisplayTime_Min:Interface", 6000u);
SettingT<INISettingCollection> uNotificationPostDisplayCooldown("uNotificationPostDisplayCooldown:Interface", 2000u);
SettingT<INISettingCollection> uObjectiveVignetteDisplayTime_Min("uObjectiveVignetteDisplayTime_Min:Interface", 4000u);
SettingT<INISettingCollection> uObjectiveVignetteDisplayTime_Max("uObjectiveVignetteDisplayTime_Max:Interface", 8000u);
SettingT<INISettingCollection> fQuestFadePerSecond("fQuestFadePerSecond:Interface", 150.0f);
SettingT<INISettingCollection> uNotificationSyncedXPStartDelayMS("uNotificationSyncedXPStartDelayMS:Interface", 1000u);
SettingT<INISettingCollection> fXPAnimSpeed("fXPAnimSpeed:Interface", 0.0025f);
SettingT<INISettingCollection> uXPLevelUpDelay("uXPLevelUpDelay:Interface", 5250u);
SettingT<INISettingCollection> uXPNormalDelay("uXPNormalDelay:Interface", 1000u);
SettingT<INISettingCollection> uXPCooldownTimer("uXPCooldownTimer:Interface", 250u);
SettingT<INISettingCollection> uXPSoundCooldownTimer("uXPSoundCooldownTimer:Interface", 1000u);
SettingT<INISettingCollection> bCanPlayAnotherSoundIfAlreadyDisplaying("bCanPlayAnotherSoundIfAlreadyDisplaying:Interface", false);
SettingT<INISettingCollection> uDelayBeforePlayingXPSoundMS("uDelayBeforePlayingXPSoundMS:Interface", 317u);
