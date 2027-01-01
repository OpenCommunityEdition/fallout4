#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"

SettingT<INIPrefSettingCollection> bLensFlare("bLensFlare:ImageSpace", true);
SettingT<INISettingCollection> fLensFlareFalloffRange("fLensFlareFalloffRange:ImageSpace", 256.0f);
