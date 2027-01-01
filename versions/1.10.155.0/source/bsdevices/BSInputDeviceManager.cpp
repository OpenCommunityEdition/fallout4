#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"

SettingT<INIPrefSettingCollection> bGamepadEnable_G("bGamepadEnable:General", true);
SettingT<INISettingCollection> bUseDebugGamepad("bUseDebugGamepad:General", false);
SettingT<INISettingCollection> iGamepadLight_PowerArmorLightR("uiPowerArmorLightR:GamepadLight", 255u);
SettingT<INISettingCollection> iGamepadLight_PowerArmorLightG("uiPowerArmorLightG:GamepadLight", 255u);
SettingT<INISettingCollection> iGamepadLight_PowerArmorLightB("uiPowerArmorLightB:GamepadLight", 255u);
SettingT<INISettingCollection> iGamepadLight_PowerArmorR("uiPowerArmorR:GamepadLight", 255u);
SettingT<INISettingCollection> iGamepadLight_PowerArmorG("uiPowerArmorG:GamepadLight", 173u);
SettingT<INISettingCollection> iGamepadLight_PowerArmorB("uiPowerArmorB:GamepadLight", 0u);
SettingT<INISettingCollection> iGamepadLight_PipboyLightR("uiPipboyLightR:GamepadLight", 0u);
SettingT<INISettingCollection> iGamepadLight_PipboyLightG("uiPipboyLightG:GamepadLight", 255u);
SettingT<INISettingCollection> iGamepadLight_PipboyLightB("uiPipboyLightB:GamepadLight", 0u);
