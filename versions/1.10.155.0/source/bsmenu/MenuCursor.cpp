#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> fDefaultGamepadCursorSpeed_G("fGamepadCursorSpeed:Interface", 1400.0f);
SettingT<INISettingCollection> iGamepadCursorMouseOverride("iGamepadCursorMouseOverride:Interface", 1);
SettingT<INISettingCollection> fGamepadCursorDeadzone("fGamepadCursorDeadzone:Interface", 0.07f);
