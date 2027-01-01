#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> iLowProcessingMilliseconds("iLowProcessingMilliseconds:General", 2);
SettingT<INISettingCollection> fProcessListsUpdateTimeMax("fProcessListsUpdateTimeMax:General", 2.0f);
SettingT<INISettingCollection> fProcessListsUpdateTimeMin("fProcessListsUpdateTimeMin:General", 0.5f);
SettingT<INISettingCollection> fProcessListsUpdateLowFrameRate("fProcessListsUpdateLowFrameRate:General", 20.0f);
SettingT<INISettingCollection> fProcessListsUpdateHighFrameRate("fProcessListsUpdateHighFrameRate:General", 30.0f);
SettingT<INISettingCollection> bConstantlySwitchClothLOD("bConstantlySwitchClothLOD:Cloth", false);
SettingT<INISettingCollection> bAnimateClothOnSitSleep("bAnimateClothOnSitSleep:Cloth", true);
SettingT<INISettingCollection> bAnimateClothOnSwim("bAnimateClothOnSwim:Cloth", true);
SettingT<INISettingCollection> bAnimateClothOnDown("bAnimateClothOnDown:Cloth", true);
SettingT<INISettingCollection> bAnimateClothOnDead("bAnimateClothOnDead:Cloth", false);
SettingT<INISettingCollection> bSimulateClothDisable("bSimulateClothDisable:Cloth", false);
SettingT<INISettingCollection> bParallelAnimUpdateS("bParallelAnimUpdate:General", false);
SettingT<INISettingCollection> bTaskletActorSceneGraphUpdates("bTaskletActorSceneGraphUpdates:General", true);
SettingT<INISettingCollection> bRunMiddleLowLevelProcess("bRunMiddleLowLevelProcess:General", true);

namespace {

SettingT<INISettingCollection> fClothLODDistanceSqr("fClothLODDistanceSqr:Cloth", 5000000.0f);
SettingT<INISettingCollection> fClothTimingBudget("fClothTimingBudget:Cloth", 0.01f);
SettingT<INISettingCollection> uMaxSimulatedClothCount("uMaxClothCount:Cloth", 100u);
SettingT<INISettingCollection> uMaxAnimatedClothCount("uMaxClothCount:Cloth", 200u);

}  // namespace
