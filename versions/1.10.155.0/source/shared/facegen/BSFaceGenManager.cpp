#include "bsmain/xinisetting.h"
#include "shared/facegen/bsfacegenmanager.h"

SettingT<INISettingCollection> BSFaceGenManager::bUseFaceGenPreprocessedHeads("bUseFaceGenPreprocessedHeads:General", true);
SettingT<INISettingCollection> BSFaceGenManager::bDisableCustomFaceGeneration("bDisableCustomFaceGeneration:General", false);
SettingT<INISettingCollection> BSFaceGenManager::fLodDistance("fLodDistance:LOD", 500.0f);
SettingT<INISettingCollection> BSFaceGenManager::fTalkingDistance("fTalkingDistance:LOD", 2000.0f);
SettingT<INISettingCollection> BSFaceGenManager::bUseMultiThreadedFaceGen("bUseMultiThreadedFaceGen:BackgroundLoad", true);
SettingT<INISettingCollection> BSFaceGenManager::bUseEyeEnvMapping("bUseEyeEnvMapping:General", true);
SettingT<INISettingCollection> BSFaceGenManager::bUseRaceMorph("bUseRaceMorph:FaceGen", true);
SettingT<INISettingCollection> BSFaceGenManager::bUseCustomizationMorphs("bUseCustomizationMorphs:FaceGen", true);
SettingT<INISettingCollection> BSFaceGenManager::bApplyWrinkles("bApplyWrinkles:FaceGen", true);
SettingT<INISettingCollection> BSFaceGenManager::uiNumActorsAllowedToMorph("uiNumActorsAllowedToMorph:FaceGen", 10u);
SettingT<INISettingCollection> BSFaceGenManager::bLoadBackgroundFaceGen("bLoadBackgroundFaceGen:BackgroundLoad", false);
