#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> bBackgroundNavmeshUpdate("bBackgroundNavmeshUpdate:Pathfinding", true);
SettingT<INISettingCollection> fObstacleUpdateDeltaWhenMoving("fObstacleUpdateDeltaWhenMoving:Pathfinding", 1.0f);
SettingT<INISettingCollection> fObstacleUpdateDeltaWhenUnknown("fObstacleUpdateDeltaWhenUnknown:Pathfinding", 5.0f);
SettingT<INISettingCollection> bCutDoors("bCutDoors:Pathfinding", true);

namespace {

SettingT<INISettingCollection> fObstacleManagerMinHeightS("fObstacleManagerMinHeight:Pathfinding", 48.0f);
SettingT<INISettingCollection> fObstacleManagerMinWidthS("fObstacleManagerMinWidth:Pathfinding", 16.0f);

}  // namespace
