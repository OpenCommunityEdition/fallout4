#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> bAccumulateInstantDamage("bAccumulateInstantDamage:Interface", false);
SettingT<INISettingCollection> uInstantRadiationDisplayDurationMS("uInstantRadiationDisplayDurationMS:Interface", 1000u);
SettingT<INISettingCollection> uRadRadiationSoundFadeMS("uRadRadiationSoundFadeMS:Interface", 250u);
SettingT<INISettingCollection> uRadWarningDisplayTimeMS("uRadWarningDisplayTimeMS:Interface", 1000u);
SettingT<INISettingCollection> uRadiationSoundDurationMS("uRadiationSoundDurationMS:Interface", 2000u);
SettingT<INISettingCollection> fPowerArmorEnvironmentalRadsMultiplier("fPowerArmorEnvironmentalRadsMultiplier:Interface", 5.0f);
