#include "bsmain/xinisetting.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/world/tesobjectcell.h"

SettingT<INISettingCollection> bUseCombinedObjects("bUseCombinedObjects:General", true);
SettingT<INISettingCollection> bAllowPluginPreCalcDataWipe("bAllowPluginPreCalcDataWipe:General", true);
SettingT<INISettingCollection> bUseMultibounds("bUseMultibounds:General", true);
SettingT<INISettingCollection> iNumCellWorldExtents("iNumCellWorldExtents:Havok", 128);
SettingT<INISettingCollection> iMinAnimatedRefDelayFrames("iMinAnimatedRefDelayFrames:Animation", 1);
SettingT<INISettingCollection> iMaxAnimatedRefDelayFrames("iMaxAnimatedRefDelayFrames:Animation", 1);
SettingT<INISettingCollection> iMaxAnimatedRefPhysicsDelayFrames("iMaxAnimatedRefPhysicsDelayFrames:Animation", 1);
SettingT<INISettingCollection> uDistantObjectExtraHideDelayMS("uDistantObjectExtraHideDelayMS:LOD", 0u);
SettingT<INISettingCollection> fFlickeringLightDistance("fFlickeringLightDistance:General", 1024.0f);
SettingT<INISettingCollection> fSmallObjectSize("fSmallObjectSize:General", 100.0f);
SettingT<INISettingCollection> bDefaultCOCPlacement("bDefaultCOCPlacement:General", false);
SettingT<GameSettingCollection> TESObjectCELL::sDefaultCellName("sDefaultCellName", "Wilderness");
SettingT<GameSettingCollection> TESObjectCELL::fSeenDataUpdateRadius("fSeenDataUpdateRadius", 1024.0f);
SettingT<GameSettingCollection> TESObjectCELL::iHoursToClearCorpses("iHoursToClearCorpses", 24);
SettingT<GameSettingCollection> TESObjectCELL::iHoursToRespawnCell("iHoursToRespawnCell", 72);
SettingT<GameSettingCollection> TESObjectCELL::iHoursToRespawnCellCleared("iHoursToRespawnCellCleared", 144);
SettingT<GameSettingCollection> TESObjectCELL::fSkyCellRefProcessDistanceMult("fSkyCellRefProcessDistanceMult", 10.0f);
SettingT<GameSettingCollection> TESObjectCELL::sDefaultInteriorCubeMapName("sDefaultCubeMap", "Cubemaps\\CaveGreenCube_e.dds");
SettingT<INISettingCollection> uDefaultCombinedObjectLevelsXY("uDefaultCombinedObjectLevelsXY:General", 2u);
SettingT<INISettingCollection> uDefaultCombinedObjectLevelsZ("uDefaultCombinedObjectLevelsZ:General", 4u);
