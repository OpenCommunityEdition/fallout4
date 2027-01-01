#include "bsmain/xinisetting.h"

namespace ATTENUATION_SETTINGS {

SettingT<INISettingCollection> eLinearMethod("uLinearMethod:bLightAttenuation", 1u);
SettingT<INISettingCollection> eQuadraticMethod("uQuadraticMethod:bLightAttenuation", 2u);
SettingT<INISettingCollection> fLinearValue("fLinearValue:bLightAttenuation", 3.0f);
SettingT<INISettingCollection> fQuadraticValue("fQuadraticValue:bLightAttenuation", 16.0f);
SettingT<INISettingCollection> fConstantValue("fConstantValue:bLightAttenuation", 0.0f);
SettingT<INISettingCollection> bOutQuadInLin("bOutQuadInLin:bLightAttenuation", false);
SettingT<INISettingCollection> fLinearRadiusMult("fLinearRadiusMult:bLightAttenuation", 1.0f);
SettingT<INISettingCollection> fQuadraticRadiusMult("fQuadraticRadiusMult:bLightAttenuation", 1.0f);

}  // namespace ATTENUATION_SETTINGS
