#include "bsmain/xinisetting.h"
#include "shared/misc/xgamesetting.h"

SettingT<GameSettingCollection> fRefTranslationAlmostDonePercentSC("fRefTranslationAlmostDonePercent", 0.9f);
SettingT<GameSettingCollection> fLeveledLockMult("fLeveledLockMult", 1.5f);
SettingT<GameSettingCollection> sLockLevelNameEasy("sLockLevelNameEasy", "Easy");
SettingT<GameSettingCollection> sLockLevelNameAverage("sLockLevelNameAverage", "Average");
SettingT<GameSettingCollection> sLockLevelNameHard("sLockLevelNameHard", "Hard");
SettingT<GameSettingCollection> sLockLevelNameVeryHard("sLockLevelNameVeryHard", "Very Hard");
SettingT<GameSettingCollection> sLockLevelNameTerminal("sLockLevelNameTerminal", "Requires Terminal");
SettingT<GameSettingCollection> sLockLevelNameInaccessible("sLockLevelNameinaccessible", "Inaccessible");
SettingT<GameSettingCollection> sLockLevelNameImpossible("sLockLevelNameImpossible", "Requires Key");
SettingT<GameSettingCollection> sLockLevelNameBarred("sLockLevelNameBarred", "Barred");
SettingT<GameSettingCollection> sLockLevelNameChained("sLockLevelNameChained", "Chained");
SettingT<GameSettingCollection> iLockLevelMaxEasy("iLockLevelMaxEasy", 25);
SettingT<GameSettingCollection> iLockLevelMaxAverage("iLockLevelMaxAverage", 50);
SettingT<GameSettingCollection> iLockLevelMaxHard("iLockLevelMaxHard", 75);
SettingT<GameSettingCollection> iLockLevelMaxVeryHard("iLockLevelMaxVeryHard", 100);
SettingT<GameSettingCollection> iLockLevelMaxBarred("iLockLevelMaxBarred", 251);
SettingT<GameSettingCollection> iLockLevelMaxChained("iLockLevelMaxChained", 252);
SettingT<GameSettingCollection> iLockLevelMaxTerminal("iLockLevelMaxTerminal", 253);
SettingT<GameSettingCollection> iLockLevelMaxInaccessible("iLockLevelMaxInaccessible", 254);
SettingT<GameSettingCollection> iLockLevelMaxImpossible("iLockLevelMaxImpossible", 255);
SettingT<GameSettingCollection> fHealthDataValue1("fHealthDataValue1", 1.1f);
SettingT<GameSettingCollection> sHealthDataPrefixWeap1("sHealthDataPrefixWeap1", "Fine");
SettingT<GameSettingCollection> sHealthDataPrefixArmo1("sHealthDataPrefixArmo1", "Fine");
SettingT<GameSettingCollection> fHealthDataValue2("fHealthDataValue2", 1.2f);
SettingT<GameSettingCollection> sHealthDataPrefixWeap2("sHealthDataPrefixWeap2", "Very Fine");
SettingT<GameSettingCollection> sHealthDataPrefixArmo2("sHealthDataPrefixArmo2", "Very Fine");
SettingT<GameSettingCollection> fHealthDataValue3("fHealthDataValue3", 1.3f);
SettingT<GameSettingCollection> sHealthDataPrefixWeap3("sHealthDataPrefixWeap3", "Extra Fine");
SettingT<GameSettingCollection> sHealthDataPrefixArmo3("sHealthDataPrefixArmo3", "Extra Fine");
SettingT<GameSettingCollection> fHealthDataValue4("fHealthDataValue4", 1.4f);
SettingT<GameSettingCollection> sHealthDataPrefixWeap4("sHealthDataPrefixWeap4", "Super Fine");
SettingT<GameSettingCollection> sHealthDataPrefixArmo4("sHealthDataPrefixArmo4", "Super Fine");
SettingT<GameSettingCollection> fHealthDataValue5("fHealthDataValue5", 1.5f);
SettingT<GameSettingCollection> sHealthDataPrefixWeap5("sHealthDataPrefixWeap5", "Super Duper Fine");
SettingT<GameSettingCollection> sHealthDataPrefixArmo5("sHealthDataPrefixArmo5", "Super Duper Fine");
SettingT<GameSettingCollection> fHealthDataValue6("fHealthDataValue6", 1.6f);
SettingT<GameSettingCollection> sHealthDataPrefixWeap6("sHealthDataPrefixWeap6", "Ultra Fine");
SettingT<GameSettingCollection> sHealthDataPrefixArmo6("sHealthDataPrefixArmo6", "Ultra Fine");
SettingT<GameSettingCollection> fLeveledActorMultEasy("fLeveledActorMultEasy", 0.25f);
SettingT<GameSettingCollection> fLeveledActorMultMedium("fLeveledActorMultMedium", 0.5f);
SettingT<GameSettingCollection> fLeveledActorMultHard("fLeveledActorMultHard", 0.75f);
SettingT<GameSettingCollection> fLeveledActorMultVeryHard("fLeveledActorMultVeryHard", 1.0f);
SettingT<GameSettingCollection> fAttachedArrowAgeMax("fAttachedArrowAgeMax", 30.0f);
SettingT<GameSettingCollection> fDestructionMassHealthMult("fDestructionMassHealthMult", 4.0f);

namespace BreakableFXManager {

SettingT<INISettingCollection> fBreakableFXExpireTimeSec("fBreakableFXExpireTimeSec:Breakables", 2.5f);
SettingT<INISettingCollection> fBreakableFXStopTimeSec("fBreakableFXStopTimeSec:Breakables", 1.0f);

}  // namespace BreakableFXManager
