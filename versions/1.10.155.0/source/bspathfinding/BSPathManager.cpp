#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> bBackgroundPathing("bBackgroundPathing:Pathfinding", true);
SettingT<INISettingCollection> bDisableUnloadedPathsSC("bDisableUnloadedPaths:Pathfinding", false);
SettingT<INISettingCollection> iMaxQueuedPathingRequests("iMaxQueuedPathingRequests:Pathfinding", 50);
SettingT<INISettingCollection> fPathManagerDebugInfoWindowSC("fPathManagerDebugInfoWindow:Pathfinding", 1.0f);
