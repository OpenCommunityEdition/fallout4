#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"

SettingT<INIPrefSettingCollection> fShadowDistance("fShadowDistance:Display", 3000.0f);
SettingT<INIPrefSettingCollection> fDirShadowDistance("fDirShadowDistance:Display", 3000.0f);
SettingT<INISettingCollection> fSunUpdateThreshold("fSunUpdateThreshold:Display", 0.5f);
SettingT<INISettingCollection> fSunShadowUpdateTime("fSunShadowUpdateTime:Display", 1.0f);
SettingT<INIPrefSettingCollection> fShadowBiasScale("fShadowBiasScale:Display", 1.0f);
