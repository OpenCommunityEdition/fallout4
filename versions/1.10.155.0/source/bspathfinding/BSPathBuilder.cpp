#include "bsmain/xinisetting.h"

namespace {

SettingT<INISettingCollection> bUseStraightLineCheckFirst("bUseStraightLineCheckFirst:Pathfinding", true);
SettingT<INISettingCollection> bCreateDebugInfo("bCreateDebugInfo:Pathfinding", false);
SettingT<INISettingCollection> bUseRayCasts("bUseRayCasts:Pathfinding", true);
SettingT<INISettingCollection> bUseTangentSmoothingSC("bUseTangentSmoothing:Pathfinding", true);
SettingT<INISettingCollection> uSmallNavmeshInfoPathSC("uiSmallNavmeshInfoPathSC:Pathfinding", 3u);

}  // namespace
