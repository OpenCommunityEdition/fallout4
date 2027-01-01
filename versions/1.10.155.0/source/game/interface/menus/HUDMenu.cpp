#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"
#include "shared/misc/xgamesetting.h"

SettingT<INISettingCollection> sPowerArmorGeometryNif("sPowerArmorGeometryNif:Interface", "Interface/Objects/PADashDials01.nif");
SettingT<INISettingCollection> fUIPowerArmorGeometry_TranslateX("fUIPowerArmorGeometry_TranslateX:Interface", 0.0f);
SettingT<INISettingCollection> fUIPowerArmorGeometry_TranslateY("fUIPowerArmorGeometry_TranslateY:Interface", 350.0f);
SettingT<INISettingCollection> fUIPowerArmorGeometry_TranslateZ("fUIPowerArmorGeometry_TranslateZ:Interface", 0.0f);
SettingT<INISettingCollection> fUIPowerArmorGeometry_TranslateX16x10("fUIPowerArmorGeometry_TranslateX:Interface", 0.0f);
SettingT<INISettingCollection> fUIPowerArmorGeometry_TranslateY16x10("fUIPowerArmorGeometry_TranslateY:Interface", 385.0f);
SettingT<INISettingCollection> fUIPowerArmorGeometry_TranslateZ16x10("fUIPowerArmorGeometry_TranslateZ:Interface", -6.5f);
SettingT<INIPrefSettingCollection> iHUDColorR("iHUDColorR:Interface", 0);
SettingT<INIPrefSettingCollection> iHUDColorG("iHUDColorG:Interface", 0);
SettingT<INIPrefSettingCollection> iHUDColorB("iHUDColorB:Interface", 0);
SettingT<INISettingCollection> iHUDColorWarningR("iHUDColorWarningR:Interface", 238);
SettingT<INISettingCollection> iHUDColorWarningG("iHUDColorWarningG:Interface", 86);
SettingT<INISettingCollection> iHUDColorWarningB("iHUDColorWarningB:Interface", 55);
SettingT<INISettingCollection> iHUDColorAltWarningR("iHUDColorAltWarningR:Interface", 255);
SettingT<INISettingCollection> iHUDColorAltWarningG("iHUDColorAltWarningG:Interface", 242);
SettingT<INISettingCollection> iHUDColorAltWarningB("iHUDColorAltWarningB:Interface", 0);
SettingT<INISettingCollection> bShowAAAAPattern("bShowAAAAPattern:Interface", false);
SettingT<INISettingCollection> fPAEmergencyLightBlinkPercent("fPAEmergencyLightBlinkPercent:Interface", 0.15f);
SettingT<INISettingCollection> uPAEmergencyLIghtBlinkTimer("uPAEmergencyLIghtBlinkTimer", 1000u);
SettingT<GameSettingCollection> iFavoritesDisplayTime("iFavoritesDisplayTime:Interface", 3000);
SettingT<GameSettingCollection> iHUDElementDisplayTime("iHUDElementDisplayTime", 5000);
SettingT<GameSettingCollection> iHUDElementDisplayTimeShort("iHUDElementDisplayTimeShort", 2500);
SettingT<INISettingCollection> uLocationTextThrottleTimeMS("uLocationTextThrottleTimeMS:Interface", 30000u);
SettingT<INISettingCollection> fShadedBackgroundDimFactor("fShadedBackgroundDimFactor:Interface", 4.5f);
SettingT<INISettingCollection> fPowerArmorCriticalDamagePercent("fPowerArmorCriticalDamagePercent:Interface", 25.0f);
