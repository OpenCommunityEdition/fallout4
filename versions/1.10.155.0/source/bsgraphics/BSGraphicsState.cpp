#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"

namespace BSGraphics {

SettingT<INISettingCollection> bAsyncResourceCopies("bAsyncResourceCopies:Display", false);
SettingT<INISettingCollection> bEnableCameraCache("bEnableCameraCache:Display", true);
SettingT<INIPrefSettingCollection> iINIScreenWidth("iSize W:Display", 1280);
SettingT<INIPrefSettingCollection> iINIScreenHeight("iSize H:Display", 720);
SettingT<INISettingCollection> iINIScreenPosX("iLocation X:Display", 0);
SettingT<INISettingCollection> iINIScreenPosY("iLocation Y:Display", 0);
SettingT<INIPrefSettingCollection> bFullScreen("bFull Screen:Display", false);
SettingT<INIPrefSettingCollection> bBorderless("bBorderless:Display", false);
SettingT<INIPrefSettingCollection> bMaximizeWindow("bMaximizeWindow:Display", false);
SettingT<INIPrefSettingCollection> bTopMostWindow("bTopMostWindow:Display", false);
SettingT<INIPrefSettingCollection> iPresentInterval("iPresentInterval:Display", 1);

}  // namespace BSGraphics
