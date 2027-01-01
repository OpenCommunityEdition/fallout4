#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> sFontConfigFile("sFontConfigFile:Fonts", "Interface\\FontConfig.txt");
SettingT<INISettingCollection> fDebugFontSize("fDebugFontSize:Interface", 13.0f);
SettingT<INISettingCollection> sDebugTextFont("sDebugTextFont:Fonts", "$ConsoleFont");
SettingT<INISettingCollection> bFileUncacheOnMenuOpen("bFileUncacheOnMenuOpen:Interface", false);

namespace {

SettingT<INISettingCollection> fSafeZoneX("fSafeZoneX:Interface", 15.0f);
SettingT<INISettingCollection> fSafeZoneY("fSafeZoneY:Interface", 15.0f);
SettingT<INISettingCollection> fSafeZoneXWide("fSafeZoneXWide:Interface", 64.0f);
SettingT<INISettingCollection> fSafeZoneYWide("fSafeZoneYWide:Interface", 36.0f);
SettingT<INISettingCollection> fSafeZoneXWide16x10("fSafeZoneXWide16x10:Interface", 64.0f);
SettingT<INISettingCollection> fSafeZoneYWide16x10("fSafeZoneYWide16x10:Interface", 36.0f);

}  // namespace
