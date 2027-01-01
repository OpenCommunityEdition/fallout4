#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> fLThumbDeadzone_G("fLThumbDeadzone:Controls", 0.25f);
SettingT<INISettingCollection> fRThumbDeadzone_G("fRThumbDeadzone:Controls", 0.25f);
SettingT<INISettingCollection> fTriggerDeadzone_G("fTriggerDeadzone:Controls", 0.05f);
SettingT<INISettingCollection> fLThumbDeadzoneMax_G("fLThumbDeadzoneMax:Controls", 0.94f);
SettingT<INISettingCollection> fRThumbDeadzoneMax_G("fRThumbDeadzoneMax:Controls", 0.94f);
SettingT<INISettingCollection> fDirectionalDeadzone("fDirectionalDeadzone:Controls", 0.5f);
SettingT<INISettingCollection> fThumbstickRepeatShort("fThumbstickRepeatShort:Controls", 0.1f);
SettingT<INISettingCollection> fThumbstickRepeatLong("fThumbstickRepeatLong:Controls", 0.5f);
SettingT<INISettingCollection> uRepeatsUntilShort("uRepeatsUntilShort:Controls", 1u);
