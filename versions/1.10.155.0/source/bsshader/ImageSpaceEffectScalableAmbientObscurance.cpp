#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"

SettingT<INIPrefSettingCollection> bSAOEnable("bSAOEnable:Display", true);
SettingT<INISettingCollection> fSAOIntensity("fSAOIntensity:Display", 7.1f);
SettingT<INISettingCollection> fSAORadius("fSAORadius:Display", 108.2f);
SettingT<INISettingCollection> fSAOBias("fSAOBias:Display", 0.6f);
