#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> uVaultBoyConditionDisplayTime("uVaultBoyConditionDisplayTime:Interface", 5000u);
SettingT<INISettingCollection> fExplosiveIndicatorScreenRadius("fExplosiveIndicatorScreenRadius:Interface", 133.2f);

namespace HUDNamespace {

SettingT<INISettingCollection> iMaxExplosiveIndicators("iMaxExplosiveIndicators:Interface", 8);
SettingT<INISettingCollection> iMaxDirectionalHitIndicators("iMaxDirectionalHitIndicators:Interface", 16);

}  // namespace HUDNamespace
