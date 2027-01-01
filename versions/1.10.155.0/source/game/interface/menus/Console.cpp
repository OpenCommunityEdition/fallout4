#include "bsmain/xinisetting.h"

namespace {

SettingT<INISettingCollection> iConsoleSizeScreenPercent("iConsoleSizeScreenPercent:Menu", 40);
SettingT<INISettingCollection> rConsoleTextColor("rConsoleTextColor:Menu", MakeRGBA(255, 255, 255, 255));
SettingT<INISettingCollection> iConsoleTextSize("iConsoleTextSize:Menu", 20);
SettingT<INISettingCollection> rConsoleHistoryTextColor("rConsoleHistoryTextColor:Menu", MakeRGBA(153, 153, 153, 153));
SettingT<INISettingCollection> iConsoleHistoryCharBufferSize("iConsoleHistoryCharBufferSize:Menu", 16384);
SettingT<INISettingCollection> iConsoleSelectedRefColor("iConsoleSelectedRefColor:Menu", 0);
SettingT<INISettingCollection> sConsoleINIFile("sConsoleINI:Menu", "Fallout4Console.ini");
SettingT<INISettingCollection> sConsoleDefaultINIFile("sConsoleDefaultINI:Menu", "Fallout4ConsoleDefault.ini");
SettingT<INISettingCollection> sConsoleNetworkPath("sConsoleNetworkPath:Menu", "\\\\bgs\\f4\\users\\");
SettingT<INISettingCollection> bUseConsoleHotkeys("bUseConsoleHotkeys:Menu", false);

}  // namespace
