#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> fLowPerfCombatantVoiceDistance("fLowPerfCombatantVoiceDistance", 1000.0f);
SettingT<INISettingCollection> bDebugCombatTextColorDark("bDebugCombatTextColorDark:Combat", false);
SettingT<INISettingCollection> fDebugCombatTextSize("fDebugCombatTextSize:Combat", 0.5f);
SettingT<INISettingCollection> bDebugCombatLOS("bDebugCombatLOS:Combat", false);
SettingT<INISettingCollection> bDebugCombatProjectileLOS("bDebugCombatProjectileLOS:Combat", false);
SettingT<INISettingCollection> fDebugCombatProjectileLOSTime("fDebugCombatProjectileLOSTime:Combat", 5.0f);
SettingT<INISettingCollection> fMountedAttackRangeMultiplier("fMountedAttackRangeMultiplier:Combat", 1.1f);
