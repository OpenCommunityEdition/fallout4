#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"
#include "shared/distantterrain/bgsterrainnode.h"

SettingT<INIPrefSettingCollection> fSplitDistanceMult("fSplitDistanceMult:TerrainManager", 0.75f);
SettingT<INIPrefSettingCollection> fBlockLevel0Distance("fBlockLevel0Distance:TerrainManager", 14336.0f);
SettingT<INIPrefSettingCollection> fBlockLevel1Distance("fBlockLevel1Distance:TerrainManager", 27876.0f);
SettingT<INIPrefSettingCollection> fBlockLevel2Distance("fBlockLevel2Distance:TerrainManager", 83232.0f);
SettingT<INIPrefSettingCollection> fBlockMaximumDistance("fBlockMaximumDistance:TerrainManager", 161232.0f);
SettingT<INIPrefSettingCollection> fTreeLoadDistance("fTreeLoadDistance:TerrainManager", 25000.0f);
SettingT<INISettingCollection> bKeepLowDetailTerrain("bKeepLowDetailTerrain:TerrainManager", true);
SettingT<INISettingCollection> bEnableCrossfading("bEnableCrossfading:TerrainManager", true);
SettingT<INISettingCollection> fFadeSeconds("fFadeSeconds:TerrainManager", 1.0f);
SettingT<INISettingCollection> uLockedTerrainLOD("uLockedTerrainLOD:MapMenu", 32u);
SettingT<INISettingCollection> uLockedObjectMapLOD("uLockedObjectMapLOD:MapMenu", 16u);

void BGSTerrainNode::Debug_CheckCleared(bool abMapCleared) {}

void BGSTerrainNode::Debug_CheckInvariants() {}
