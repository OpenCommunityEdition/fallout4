#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"

namespace ScreenShot {

SettingT<INISettingCollection> siniBaseName("sScreenShotBaseName:Display", "ScreenShot");
SettingT<INIPrefSettingCollection> iiniIndex("iScreenShotIndex:Display", 0);
SettingT<INISettingCollection> bScreenshotToFile("bScreenshotToFile:Display", true);
SettingT<INISettingCollection> bScreenshotToClipboard("bScreenshotToClipboard:Display", false);

}  // namespace ScreenShot
