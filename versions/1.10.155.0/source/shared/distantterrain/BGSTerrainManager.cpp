#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> bUseNewTerrainSystem("bUseNewTerrainSystem:TerrainManager", true);
SettingT<INIPrefSettingCollection> bShowLODInEditor("bShowLODInEditor:TerrainManager", false);
SettingT<INISettingCollection> bDisplayCloudLOD("bDisplayCloudLOD:TerrainManager", true);
SettingT<INISettingCollection> fCameraAboveMaxHeightThreshold("fCameraAboveMaxHeightThreshold:TerrainManager", 2048.0f);
