#include "bsmain/xinisetting.h"

namespace BSClothUtils {

SettingT<INISettingCollection> bLoadLocalSetupData("bLoadLocalSetupData:Cloth", false);
SettingT<INISettingCollection> bDrawClothDeformedBones("bDrawClothDeformedBones:Cloth", false);
SettingT<INISettingCollection> bDrawParticleStepPositions("bDrawParticleStepPositions:Cloth", false);
SettingT<INISettingCollection> bAnimClothLOD("bAnimClothLOD:Cloth", true);
SettingT<INISettingCollection> bEnablePrediction("bEnablePrediction:Cloth", true);
SettingT<INISettingCollection> bEnableScaling("bEnableScaling:Cloth", true);
SettingT<INISettingCollection> fMaxRootDistanceBeforeTeleport("fMaxRootDistanceBeforeTeleport:Cloth", 100.0f);
SettingT<INISettingCollection> fMaxRootAngleBeforeTeleport("fMaxRootAngleBeforeTeleport:Cloth", 1.5707964f);
SettingT<INISettingCollection> fMaxBoneSpeedBeforeDefaultStiffness("fMaxBoneSpeedBeforeDefaultStiffness", 50.0f);

}  // namespace BSClothUtils
