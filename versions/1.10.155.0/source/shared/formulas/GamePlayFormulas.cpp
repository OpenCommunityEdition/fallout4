#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bscore/bstsingleton.h"
#include "bscore/win32/bscoremath_win32.inl"
#include "bsmain/bspointerhandle.h"
#include "bsmain/setting.h"
#include "game/ai/actor.h"
#include "game/ai/playercharacter.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorvalueowner.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgsentrypoint.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectarmo.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<GameSettingCollection> fMoveWeightFactorSpeedPercentageMin;
extern SettingT<GameSettingCollection> fMoveWeightMax;
extern SettingT<GameSettingCollection> fMoveWeightMin;
extern SettingT<GameSettingCollection> fMoveFlyWalkMult;
namespace GamePlayFormulas { float GetActorWalkSpeed(ActorValueOwner *apActor, float afEquippedWeight, bool abSneaking); }
extern SettingT<GameSettingCollection> fMoveFlyRunMult;
namespace GamePlayFormulas { float GetActorRunSpeed(ActorValueOwner *apActor, float afEquippedWeight, bool abSneaking, bool abSprinting); }
extern SettingT<GameSettingCollection> fLowLevelNPCBaseHealthMult;
extern SettingT<GameSettingCollection> iLowLevelNPCMaxLevel;
extern SettingT<GameSettingCollection> fMagicCostScale;
extern SettingT<GameSettingCollection> fMagicDurMagBaseCostMult;
extern SettingT<GameSettingCollection> fPotionT3AleMagMult;
extern SettingT<GameSettingCollection> fPotionT3CalMagMult;
extern SettingT<GameSettingCollection> fPotionT3RetMagMult;
extern SettingT<GameSettingCollection> fActorSwimBreathTime;
extern SettingT<GameSettingCollection> fLockMaxChance;
extern SettingT<GameSettingCollection> fLockMinChance;
extern SettingT<GameSettingCollection> fLockSkillBase;
extern SettingT<GameSettingCollection> fLockSkillMult;
extern SettingT<GameSettingCollection> fLockpickBrokenPicksMult;
extern SettingT<GameSettingCollection> fLockpickSkillSweetSpotBase;
extern SettingT<GameSettingCollection> fLockpickSkillSweetSpotMult;
extern SettingT<GameSettingCollection> fSweetSpotAverage;
extern SettingT<GameSettingCollection> fSweetSpotEasy;
extern SettingT<GameSettingCollection> fSweetSpotHard;
extern SettingT<GameSettingCollection> fSweetSpotVeryHard;
extern SettingT<GameSettingCollection> fLockpickSkillPartialPickBase;
extern SettingT<GameSettingCollection> fLockpickSkillPartialPickMult;
extern SettingT<GameSettingCollection> fPartialPickAverage;
extern SettingT<GameSettingCollection> fPartialPickEasy;
extern SettingT<GameSettingCollection> fPartialPickHard;
extern SettingT<GameSettingCollection> fPartialPickVeryHard;
extern SettingT<GameSettingCollection> fLockpickBreakAdept;
extern SettingT<GameSettingCollection> fLockpickBreakApprentice;
extern SettingT<GameSettingCollection> fLockpickBreakExpert;
extern SettingT<GameSettingCollection> fLockpickBreakMaster;
extern SettingT<GameSettingCollection> fLockpickBreakSkillBase;
extern SettingT<GameSettingCollection> fLockpickBreakSkillMult;
extern SettingT<GameSettingCollection> fRepairMax;
extern SettingT<GameSettingCollection> fRepairMin;
extern SettingT<GameSettingCollection> fRepairScavengeMult;
extern SettingT<GameSettingCollection> fRepairSkillBase;
extern SettingT<GameSettingCollection> fRepairSkillMax;
extern SettingT<GameSettingCollection> fSmithingArmorMax;
extern SettingT<GameSettingCollection> fRechargeGoldMult;
extern SettingT<GameSettingCollection> fPotionMortPestleMult;
extern SettingT<GameSettingCollection> fPickpocketSkillUsesCurve;
extern SettingT<GameSettingCollection> fAlchemySkillFactor;
extern SettingT<GameSettingCollection> fAlchemyIngredientInitMult;
extern SettingT<GameSettingCollection> fActorStrengthEncumbranceMult;
extern SettingT<GameSettingCollection> fPCBaseHealthMult;
extern SettingT<GameSettingCollection> fEnchantmentPointsMult;
extern SettingT<GameSettingCollection> fEnchantmentEffectPointsMult;
extern SettingT<GameSettingCollection> fActorSwimBreathDamage;
extern SettingT<GameSettingCollection> fImpactShaderMaxDistance;
extern SettingT<GameSettingCollection> fImpactShaderMaxMagnitude;
extern SettingT<GameSettingCollection> fImpactShaderMinMagnitude;
extern SettingT<GameSettingCollection> fSprintActionPointsWeightMult;
extern SettingT<GameSettingCollection> fSprintActionPointsWeightBase;
extern SettingT<GameSettingCollection> fSprintActionPointsEndMult;
extern SettingT<GameSettingCollection> fSprintActionPointsEndBase;
extern SettingT<GameSettingCollection> fSprintActionPointsDrainMult;
namespace nsCalculateItemValue { extern bool bSellingItem; }
extern SettingT<GameSettingCollection> fXPDeathRewardHealthThreshold;
extern SettingT<GameSettingCollection> fSkillUsageLockPickBroken;
extern SettingT<GameSettingCollection> iSkillUsageSneakFullDetection;
extern SettingT<GameSettingCollection> fSkillUsageSneakPerSecond;
extern SettingT<GameSettingCollection> fSkillUsageRechargeMult;
extern SettingT<GameSettingCollection> fEnchantingSkillCostBase;
extern SettingT<GameSettingCollection> fEnchantingSkillCostScale;
extern SettingT<GameSettingCollection> fEnchantingCostExponent;
extern SettingT<GameSettingCollection> fEnchantingSkillCostMult;
namespace nsCalculateItemValue { extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hBarterRef; }

SettingT<GameSettingCollection> fBSUnitsPerFoot("fBSUnitsPerFoot", 22.0f);
SettingT<GameSettingCollection> iActorLuckSkillBase("iActorLuckSkillBase", -20);
SettingT<GameSettingCollection> fActorLuckSkillMult("fActorLuckSkillMult", 0.4f);
SettingT<GameSettingCollection> fArmorWeightLightMaxMod("fArmorWeightLightMaxMod", 0.6f);
SettingT<GameSettingCollection> iArmorBaseSkill("iArmorBaseSkill", 50);
SettingT<GameSettingCollection> fActorWeaponDesirabilityDamageMult("fActorWeaponDesirabilityDamageMult", 0.5f);
SettingT<GameSettingCollection> fActorWeaponDesirabilitySkillMult("fActorWeaponDesirabilitySkillMult", 10.0f);
SettingT<GameSettingCollection> fActorArmorDesirabilityDamageMult("fActorArmorDesirabilityDamageMult", 0.5f);
SettingT<GameSettingCollection> fActorArmorDesirabilitySkillMult("fActorArmorDesirabilitySkillMult", 10.0f);
SettingT<GameSettingCollection> fValueofItemForNoOwnership("fValueofItemForNoOwnership", 45.0f);
SettingT<GameSettingCollection> fFeetUnderwaterThreshold("fFeetUnderwaterThreshold", 0.3f);
SettingT<GameSettingCollection> fShouldersUnderwaterThreshold("fShouldersUnderwaterThreshold", 0.7f);
SettingT<GameSettingCollection> fNecksUnderwaterThreshold("fNeckUnderwaterThreshold", 0.875f);
SettingT<GameSettingCollection> fJumpFallHeightMin("fJumpFallHeightMin", 600.0f);
SettingT<GameSettingCollection> fJumpFallHeightExponent("fJumpFallHeightExponent", 1.65f);
SettingT<GameSettingCollection> fJumpFallHeightMult("fJumpFallHeightMult", 0.1f);
SettingT<GameSettingCollection> fJumpFallHeightMinNPC("fJumpFallHeightMinNPC", 300.0f);
SettingT<GameSettingCollection> fJumpFallHeightExponentNPC("fJumpFallHeightExponentNPC", 1.65f);
SettingT<GameSettingCollection> fJumpFallHeightMultNPC("fJumpFallHeightMultNPC", 0.1f);
SettingT<GameSettingCollection> fJumpFallVelocityMin("fJumpFallVelocityMin", 600.0f);
SettingT<GameSettingCollection> fJumpFallSkillBase("fJumpFallSkillBase", 1.25f);
SettingT<GameSettingCollection> fJumpFallSkillMult("fJumpFallSkillMult", -0.01f);
SettingT<GameSettingCollection> fJumpFallRiderMult("fJumpFallRiderMult", 0.0f);
SettingT<GameSettingCollection> fJumpHeightMin("fJumpHeightMin", 64.0f);
SettingT<GameSettingCollection> fJumpSwimmingMult("fJumpSwimmingMult", 2.0f);
SettingT<GameSettingCollection> fJumpDoubleMult("fJumpDoubleMult", 0.5f);
SettingT<GameSettingCollection> fJumpMoveBase("fJumpMoveBase", 0.0f);
SettingT<GameSettingCollection> fJumpMoveMult("fJumpMoveMult", 0.3f);
SettingT<GameSettingCollection> iPerkHeavyArmorJumpSum("iPerkHeavyArmorJumpSum", 35);
SettingT<GameSettingCollection> iPerkHeavyArmorSinkSum("iPerkHeavyArmorSinkSum", 35);
SettingT<GameSettingCollection> fPerkHeavyArmorSinkGravityMult("fPerkHeavyArmorSinkGravityMult", 15.0f);
SettingT<GameSettingCollection> fPerkHeavyArmorExpertSpeedMult("fPerkHeavyArmorExpertSpeedMult", 0.5f);
SettingT<GameSettingCollection> fPerkHeavyArmorMasterSpeedMult("fPerkHeavyArmorMasterSpeedMult", 0.0f);
SettingT<GameSettingCollection> fPerkLightArmorExpertSpeedMult("fPerkLightArmorExpertSpeedMult", 0.0f);
SettingT<GameSettingCollection> fPerkLightArmorNoviceDamageMult("fPerkLightArmorNoviceDamageMult", 1.5f);
SettingT<GameSettingCollection> fPerkHeavyArmorNoviceDamageMult("fPerkHeavyArmorNoviceDamageMult", 1.5f);
SettingT<GameSettingCollection> fPerkHeavyArmorJourneymanDamageMult("fPerkHeavyArmorJourneymanDamageMult", 0.5f);
SettingT<GameSettingCollection> fPerkLightArmorJourneymanDamageMult("fPerkLightArmorJourneymanDamageMult", 0.5f);
SettingT<GameSettingCollection> iHorseTurnDegreesPerSecond("iHorseTurnDegreesPerSecond", 45);
SettingT<GameSettingCollection> iHorseTurnDegreesRampUpPerSecond("iHorseTurnDegreesRampUpPerSecond", 80);
SettingT<GameSettingCollection> fMinDistanceUseHorse("fMinDistanceUseHorse", 10000.0f);
SettingT<GameSettingCollection> fHorseMountOffsetX("fHorseMountOffsetX", -63.479f);
SettingT<GameSettingCollection> fHorseMountOffsetY("fHorseMountOffsetY", 0.0f);
SettingT<GameSettingCollection> fFallLegDamageMult("fFallLegDamageMult", 0.5f);
SettingT<GameSettingCollection> iFallLegDamageChance("iFallLegDamageChance", 50);
SettingT<GameSettingCollection> fSprintActionPointsDrainMult("fSprintActionPointsDrainMult", 15.0f);
SettingT<GameSettingCollection> fOutOfBreathActionPointsRegenDelay("fOutOfBreathActionPointsRegenDelay", 2.0f);
SettingT<GameSettingCollection> fBowZoomActionPointsDrainMult("fBowZoomActionPointsDrainMult", 15.0f);
SettingT<GameSettingCollection> fBowZoomActionPointsRegenDelay("fBowZoomActionPointsRegenDelay", 0.0f);
SettingT<GameSettingCollection> fActorStrengthEncumbranceMult("fActorStrengthEncumbranceMult", 5.0f);
SettingT<GameSettingCollection> fActorSwimBreathTime("fActorSwimBreathTime", 35.0f);
SettingT<GameSettingCollection> fActorSwimBreathDamage("fActorSwimBreathDamage", 0.2f);
SettingT<GameSettingCollection> fActorLeaveWaterBreathTimer("fActorLeaveWaterBreathTimer", 4.0f);
SettingT<GameSettingCollection> iCrimeGoldAttack("iCrimeGoldAttack", 40);
SettingT<GameSettingCollection> iCrimeGoldMurder("iCrimeGoldMurder", 1000);
SettingT<GameSettingCollection> fCrimeGoldSteal("fCrimeGoldSteal", 0.5f);
SettingT<GameSettingCollection> iCrimeGoldPickpocket("iCrimeGoldPickpocket", 25);
SettingT<GameSettingCollection> iCrimeGoldTrespass("iCrimeGoldTrespass", 5);
SettingT<GameSettingCollection> iCrimeGoldStealHorse("iCrimeGoldStealHorse", 25);
SettingT<GameSettingCollection> iCrimeGoldMinValue("iCrimeGoldMinValue", 10);
SettingT<GameSettingCollection> iCrimeGoldEscape("iCrimeGoldEscape", 100);
SettingT<GameSettingCollection> fCrimeGoldSkillPenaltyMult("fCrimeGoldSkillPenaltyMult", 0.1f);
SettingT<GameSettingCollection> fCrimeDispAttack("fCrimeDispAttack", -10.0f);
SettingT<GameSettingCollection> fCrimeDispMurder("fCrimeDispMurder", -50.0f);
SettingT<GameSettingCollection> fCrimeDispSteal("fCrimeDispSteal", -0.5f);
SettingT<GameSettingCollection> fCrimeDispPickpocket("fCrimeDispPickpocket", -25.0f);
SettingT<GameSettingCollection> fCrimeDispTresspass("fCrimeDispTresspass", -20.0f);
SettingT<GameSettingCollection> fCrimeDispPersonal("fCrimeDispPersonal", 2.0f);
SettingT<GameSettingCollection> iCrimeDaysInPrisonMod("iCrimeDaysInPrisonMod", 100);
SettingT<GameSettingCollection> iCrimeMaxNumberofDaysinJail("iCrimeMaxNumberofDaysinJail", 7);
SettingT<GameSettingCollection> iCrimeValueAttackValue("iCrimeValueAttackValue", 100);
SettingT<GameSettingCollection> fStatsHealthStartMult("fStatsHealthStartMult", 0.5f);
SettingT<GameSettingCollection> fStatsHealthLevelMult("fStatsHealthLevelMult", 0.1f);
SettingT<GameSettingCollection> fPCBaseMagickaMult("fPCBaseMagickaMult", 0.5f);
SettingT<GameSettingCollection> fNPCBaseMagickaMult("fNPCBaseMagickaMult", 0.2f);
SettingT<GameSettingCollection> fPCBaseHealthMult("fPCBaseHealthMult", 2.0f);
SettingT<GameSettingCollection> fPCHealthLevelBonus("fPCHealthLevelBonus", 5.0f);
SettingT<GameSettingCollection> fNPCHealthLevelBonus("fNPCHealthLevelBonus", 5.0f);
SettingT<GameSettingCollection> fTorchLightLevelMorning("fTorchLightLevelMorning", 0.6f);
SettingT<GameSettingCollection> fTorchLightLevelNight("fTorchLightLevelNight", 1.2f);
SettingT<GameSettingCollection> fTorchLightLevelInterior("fTorchLightLevelInterior", 40.0f);
SettingT<GameSettingCollection> fPersAdmireAggr("fPersAdmireAggr", -5.0f);
SettingT<GameSettingCollection> fPersAdmireConf("fPersAdmireConf", 1.0f);
SettingT<GameSettingCollection> fPersAdmireEner("fPersAdmireEner", -2.0f);
SettingT<GameSettingCollection> fPersAdmireResp("fPersAdmireResp", 2.0f);
SettingT<GameSettingCollection> fPersAdmireStre("fPersAdmireStre", 1.0f);
SettingT<GameSettingCollection> fPersAdmireIntel("fPersAdmireIntel", -1.0f);
SettingT<GameSettingCollection> fPersAdmireWillp("fPersAdmireWillp", -2.0f);
SettingT<GameSettingCollection> fPersAdmirePers("fPersAdmirePers", -1.0f);
SettingT<GameSettingCollection> fPersJokeAggr("fPersJokeAggr", 5.0f);
SettingT<GameSettingCollection> fPersJokeConf("fPersJokeConf", -1.0f);
SettingT<GameSettingCollection> fPersJokeEner("fPersJokeEner", 2.0f);
SettingT<GameSettingCollection> fPersJokeResp("fPersJokeResp", -2.0f);
SettingT<GameSettingCollection> fPersJokeStre("fPersJokeStre", 1.0f);
SettingT<GameSettingCollection> fPersJokeIntel("fPersJokeIntel", -2.0f);
SettingT<GameSettingCollection> fPersJokeWillp("fPersJokeWillp", 2.0f);
SettingT<GameSettingCollection> fPersJokePers("fPersJokePers", 1.0f);
SettingT<GameSettingCollection> fPersBullyAggr("fPersBullyAggr", -10.0f);
SettingT<GameSettingCollection> fPersBullyConf("fPersBullyConf", 2.0f);
SettingT<GameSettingCollection> fPersBullyEner("fPersBullyEner", 1.0f);
SettingT<GameSettingCollection> fPersBullyResp("fPersBullyResp", -1.0f);
SettingT<GameSettingCollection> fPersBullyStre("fPersBullyStre", 2.0f);
SettingT<GameSettingCollection> fPersBullyIntel("fPersBullyIntel", -1.0f);
SettingT<GameSettingCollection> fPersBullyWillp("fPersBullyWillp", 1.0f);
SettingT<GameSettingCollection> fPersBullyPers("fPersBullyPers", -2.0f);
SettingT<GameSettingCollection> fPersBoastAggr("fPersBoastAggr", 10.0f);
SettingT<GameSettingCollection> fPersBoastConf("fPersBoastConf", -2.0f);
SettingT<GameSettingCollection> fPersBoastEner("fPersBoastEner", -1.0f);
SettingT<GameSettingCollection> fPersBoastResp("fPersBoastResp", 1.0f);
SettingT<GameSettingCollection> fPersBoastStre("fPersBoastStre", 1.0f);
SettingT<GameSettingCollection> fPersBoastIntel("fPersBoastIntel", 2.0f);
SettingT<GameSettingCollection> fPersBoastWillp("fPersBoastWillp", -1.0f);
SettingT<GameSettingCollection> fPersBoastPers("fPersBoastPers", -2.0f);
SettingT<GameSettingCollection> iPersuasionPower1("iPersuasionPower1", 5);
SettingT<GameSettingCollection> iPersuasionPower2("iPersuasionPower2", 20);
SettingT<GameSettingCollection> iPersuasionPower3("iPersuasionPower3", 40);
SettingT<GameSettingCollection> iPersuasionAngleMin("iPersuasionAngleMin", 10);
SettingT<GameSettingCollection> iPersuasionAngleMax("iPersuasionAngleMax", 90);
SettingT<GameSettingCollection> iPersuasionBribeGold("iPersuasionBribeGold", 10);
SettingT<GameSettingCollection> iPersuasionDemandGold("iPersuasionDemandGold", 10);
SettingT<GameSettingCollection> iPersuasionOuter("iPersuasionOuter", 50);
SettingT<GameSettingCollection> iPersuasionMiddle("iPersuasionMiddle", 25);
SettingT<GameSettingCollection> iPersuasionInner("iPersuasionInner", 15);
SettingT<GameSettingCollection> iPersuasionDemandDisposition("iPersuasionDemandDisposition", -2);
SettingT<GameSettingCollection> fChaseDetectionTimerSetting("fChaseDetectionTimerSetting", 3.0f);
SettingT<GameSettingCollection> iDeathDropWeaponChance("iDeathDropWeaponChance", 0);
SettingT<GameSettingCollection> fSpeechCraftBase("fSpeechCraftBase", 100.0f);
SettingT<GameSettingCollection> fSpeechCraftMult("fSpeechCraftMult", 1.0f);
SettingT<GameSettingCollection> fBribeBase("fBribeBase", 10.0f);
SettingT<GameSettingCollection> fBribeMult("fBribeMult", 0.3f);
SettingT<GameSettingCollection> fDemandBase("fDemandBase", 10.0f);
SettingT<GameSettingCollection> fDemandMult("fDemandMult", 0.3f);
SettingT<GameSettingCollection> fPersuasionShape("fPersuasionShape", 10.0f);
SettingT<GameSettingCollection> fPersuasionMinDisposition("fPersuasionMinDispostion", 5.0f);
SettingT<GameSettingCollection> fPersuasionMaxDisposition("fPersuasionMaxDisposition", 50.0f);
SettingT<GameSettingCollection> fPersuasionBaseValueShape("fPersuasionBaseValueShape", 14.5f);
SettingT<GameSettingCollection> fPersuasionBaseValueMinDisposition("fPersuasionBaseValueMinDispostion", 0.4f);
SettingT<GameSettingCollection> fPersuasionBaseValueMaxDisposition("fPersuasionBaseValueMaxDisposition", 5.0f);
SettingT<GameSettingCollection> fPersuasionAccuracyMinDisposition("fPersuasionAccuracyMinDispostion", 0.05f);
SettingT<GameSettingCollection> fPersuasionAccuracyMaxDisposition("fPersuasionAccuracyMaxDisposition", 1.0f);
SettingT<GameSettingCollection> fPersuasionAccuracyMinSelect("fPersuasionAccuracyMinSelect", 0.0f);
SettingT<GameSettingCollection> fPersuasionAccuracyMaxSelect("fPersuasionAccuracyMaxSelect", 100.0f);
SettingT<GameSettingCollection> fPersuasionBaseValueMinSelect("fPersuasionBaseValueMinSelect", 0.0f);
SettingT<GameSettingCollection> fPersuasionBaseValueMaxSelect("fPersuasionBaseValueMaxSelect", 100.0f);
SettingT<GameSettingCollection> fPersuasionMinSelect("fPersuasionMinSelect", 0.0f);
SettingT<GameSettingCollection> fPersuasionMaxSelect("fPersuasionMaxSelect", 100.0f);
SettingT<GameSettingCollection> iPersuasionBribeScale("iPersuasionBribeScale", 5);
SettingT<GameSettingCollection> iPersuasionBribeRefuse("iPersuasionBribeRefuse", 60);
SettingT<GameSettingCollection> iPersuasionBribeCrime("iPersuasionBribeCrime", 90);
SettingT<GameSettingCollection> iPersuasionDemandScale("iPersuasionDemandScale", 5);
SettingT<GameSettingCollection> iPersuasionDemandRefuse("iPersuasionDemandRefuse", 75);
SettingT<GameSettingCollection> fPersuasionMaxInput("fPersuasionMaxInput", 100.0f);
SettingT<GameSettingCollection> fPersuasionMinInput("fPersuasionMinInput", 0.0f);
SettingT<GameSettingCollection> fPersuasionMinPercentCircle("fPersuasionMinPercentCircle", 25.0f);
SettingT<GameSettingCollection> fRepairMin("fRepairMin", 0.5f);
SettingT<GameSettingCollection> fRepairMax("fRepairMax", 2.0f);
SettingT<GameSettingCollection> fRepairScavengeMult("fRepairScavengeMult", 0.05f);
SettingT<GameSettingCollection> fRepairSkillBase("fRepairSkillBase", 4.0f);
SettingT<GameSettingCollection> fRepairSkillMax("fRepairSkillMax", 9.0f);
SettingT<GameSettingCollection> fItemRepairCostMult("fItemRepairCostMult", 1.0f);
SettingT<GameSettingCollection> fRechargeGoldMult("fRechargeGoldMult", 2.0f);
SettingT<GameSettingCollection> fPotionMortPestleMult("fPotionMortPestleMult", 0.25f);
SettingT<GameSettingCollection> fPotionT1MagMult("fPotionT1MagMult", 2.5f);
SettingT<GameSettingCollection> fPotionT1RetMagMult("fPotionT1RetMagMult", 0.005f);
SettingT<GameSettingCollection> fPotionT1RetDurMult("fPotionT1RetDurMult", 0.003f);
SettingT<GameSettingCollection> fPotionT1CalMagMult("fPotionT1CalMagMult", 0.0035f);
SettingT<GameSettingCollection> fPotionT1CalDurMult("fPotionT1CalDurMult", 0.0025f);
SettingT<GameSettingCollection> fPotionT1AleMagMult("fPotionT1AleMagMult", -0.01f);
SettingT<GameSettingCollection> fPotionT1AleDurMult("fPotionT1AleDurMult", -0.01f);
SettingT<GameSettingCollection> fPotionT2RetDurMult("fPotionT2RetDurMult", 0.0035f);
SettingT<GameSettingCollection> fPotionT2CalDurMult("fPotionT2CalDurMult", 0.0025f);
SettingT<GameSettingCollection> fPotionT2AleDurMult("fPotionT2AleDurMult", -0.02f);
SettingT<GameSettingCollection> fPotionT3RetMagMult("fPotionT3RetMagMult", 0.005f);
SettingT<GameSettingCollection> fPotionT3CalMagMult("fPotionT3CalMagMult", 0.003f);
SettingT<GameSettingCollection> fPotionT3AleMagMult("fPotionT3AleMagMult", -0.01f);
SettingT<GameSettingCollection> fPotionGoldValueMult("fPotionGoldValueMult", 1.0f);
SettingT<GameSettingCollection> fDetectionNightEyeBonus("fDetectionNightEyeBonus", 3.0f);
SettingT<GameSettingCollection> fTorchEvaluationTimer("fTorchEvaluationTimer", 5.0f);
SettingT<GameSettingCollection> fEnchantmentPointsMult("fEnchantmentPointsMult", 0.4f);
SettingT<GameSettingCollection> fEnchantmentEffectPointsMult("fEnchantmentEffectPointsMult", 0.4f);
SettingT<GameSettingCollection> fDisenchantSkillUse("fDisenchantSkillUse", 6.0f);
SettingT<GameSettingCollection> iPCStartSpellSkillLevel("iPCStartSpellSkillLevel", 30);
SettingT<GameSettingCollection> fBuoyancyMultBody("fBuoyancyMultBody", 1.0f);
SettingT<GameSettingCollection> fBuoyancyMultExtremity("fBuoyancyMultExtremity", -0.3f);
SettingT<GameSettingCollection> fSubmergedMaxSpeed("fSubmergedMaxSpeed", 2.0f);
SettingT<GameSettingCollection> fSubmergedLODDistance("fSubmergedLODDistance", 384.0f);
SettingT<GameSettingCollection> fSubmergedMaxWaterDistance("fSubmergedMaxWaterDistance", 48.0f);
SettingT<GameSettingCollection> fSubmergedLinearDampingH("fSubmergedLinearDampingH", 2.0f);
SettingT<GameSettingCollection> fSubmergedLinearDampingV("fSubmergedLinearDampingV", 4.0f);
SettingT<GameSettingCollection> fSubmergedAngularDamping("fSubmergedAngularDamping", 0.75f);
SettingT<GameSettingCollection> fSplashSoundHeavy("fSplashSoundHeavy", 50.0f);
SettingT<GameSettingCollection> fSplashSoundMedium("fSplashSoundMedium", 25.0f);
SettingT<GameSettingCollection> fSplashSoundLight("fSplashSoundLight", 5.0f);
SettingT<GameSettingCollection> fSplashSoundTimer("fSplashSoundTimer", 0.25f);
SettingT<GameSettingCollection> fSplashSoundVelocityMult("fSplashSoundVelocityMult", 0.05f);
SettingT<GameSettingCollection> fSplashSoundOutMult("fSplashSoundOutMult", 0.5f);
SettingT<GameSettingCollection> sSplashParticles("sSplashParticles", "Effects\\waterSplash.NIF");
SettingT<GameSettingCollection> fSplashScale1("fSplashScale1", 1.0f);
SettingT<GameSettingCollection> fSplashScale2("fSplashScale2", 0.75f);
SettingT<GameSettingCollection> fSplashScale3("fSplashScale3", 0.4f);
SettingT<GameSettingCollection> fGrabMaxWeightWalking("fGrabMaxWeightWalking", 100.0f);
SettingT<GameSettingCollection> fGrabMaxWeightRunning("fGrabMaxWeightRunning", 50.0f);
SettingT<GameSettingCollection> fHostileActorInteriorDistance("fHostileActorInteriorDistance", 2000.0f);
SettingT<GameSettingCollection> fHostileActorExteriorDistance("fHostileActorExteriorDistance", 3000.0f);
SettingT<GameSettingCollection> fHostileFlyingActorExteriorDistance("fHostileFlyingActorExteriorDistance", 15000.0f);
SettingT<GameSettingCollection> fDifficultyMinValue("fDifficultyMinValue", -2.0f);
SettingT<GameSettingCollection> fDifficultyMaxValue("fDifficultyMaxValue", 2.0f);
SettingT<GameSettingCollection> fDifficultyDefaultValue("fDifficultyDefaultValue", 0.0f);
SettingT<GameSettingCollection> fClothingJewelryBase("fClothingJewelryBase", 5.0f);
SettingT<GameSettingCollection> fClothingJewelryScale("fClothingJewelryScale", 0.05f);
SettingT<GameSettingCollection> fClothingBase("fClothingBase", 0.0f);
SettingT<GameSettingCollection> fClothingClassScale("fClothingClassScale", 2.0f);
SettingT<GameSettingCollection> fClothingArmorScale("fClothingArmorScale", 0.25f);
SettingT<GameSettingCollection> fClothingArmorBase("fClothingArmorBase", 0.0f);
SettingT<GameSettingCollection> fLowLevelNPCBaseHealthMult("fLowLevelNPCBaseHealthMult", 0.25f);
SettingT<GameSettingCollection> iLowLevelNPCMaxLevel("iLowLevelNPCMaxLevel", 3);
SettingT<GameSettingCollection> iNPCBasePerLevelHealthMult("iNPCBasePerLevelHealthMult", 4);
SettingT<GameSettingCollection> fNPCAttributeHealthMult("fNPCAttributeHealthMult", 0.5f);
SettingT<GameSettingCollection> fPlayerHealthHeartbeatSlow("fPlayerHealthHeartbeatSlow", 0.2f);
SettingT<GameSettingCollection> fPlayerHealthHeartbeatFast("fPlayerHealthHeartbeatFast", 0.1f);
SettingT<GameSettingCollection> iPlayerHealthHeartbeatFadeMS("iPlayerHealthHeartbeatFadeMS", 1000);
SettingT<GameSettingCollection> fConcussionIModInterval("fConcussionIModInterval", 40.0f);
SettingT<GameSettingCollection> fDamagedAVRegenDelay("fDamagedAVRegenDelay", 1.0f);
SettingT<GameSettingCollection> fDamagedHealthRegenDelay("fDamagedHealthRegenDelay", 1.0f);
SettingT<GameSettingCollection> fDamagedAPRegenDelay("fDamagedAPRegenDelay", 1.0f);
SettingT<GameSettingCollection> fDamagedStaminaRegenDelay("fDamagedStaminaRegenDelay", 1.0f);
SettingT<GameSettingCollection> fDamagedConditionRegenDelay("fDamagedConditionRegenDelay", 5.0f);
SettingT<GameSettingCollection> fDamagedRadsRegenDelay("fDamagedRadsRegenDelay", 1.0f);
SettingT<GameSettingCollection> fPainDelay("fPainDelay", 1.5f);
SettingT<GameSettingCollection> fRumblePainTime("fRumblePainTime", 0.5f);
SettingT<GameSettingCollection> fRumblePainStrength("fRumblePainStrength", 0.75f);
SettingT<GameSettingCollection> fRumbleStruckTime("fRumbleStruckTime", 0.3f);
SettingT<GameSettingCollection> fRumbleStruckStrength("fRumbleStruckStrength", 0.75f);
SettingT<GameSettingCollection> fRumbleBlockTime("fRumbleBlockTime", 0.3f);
SettingT<GameSettingCollection> fRumbleBlockStrength("fRumbleBlockStrength", 0.5f);
SettingT<GameSettingCollection> fRumbleHitBlockedTime("fRumbleHitBlockedTime", 0.3f);
SettingT<GameSettingCollection> fRumbleHitBlockedStrength("fRumbleHitBlockedStrength", 1.0f);
SettingT<GameSettingCollection> fRumbleHitTime("fRumbleHitTime", 0.3f);
SettingT<GameSettingCollection> fRumbleHitStrength("fRumbleHitStrength", 0.5f);
SettingT<GameSettingCollection> fRumbleShakeRadiusMult("fRumbleShakeRadiusMult", 1.0f);
SettingT<GameSettingCollection> fRumbleShakeTimeMult("fRumbleShakeTimeMult", 1.0f);
SettingT<GameSettingCollection> iClassAcrobat("iClassAcrobat", 145320);
SettingT<GameSettingCollection> iClassAgent("iClassAgent", 145298);
SettingT<GameSettingCollection> iClassAssassin("iClassAssassin", 145299);
SettingT<GameSettingCollection> iClassPilgrim("iClassPilgrim", 2098);
SettingT<GameSettingCollection> iClassKnight("iClassKnight", 2102);
SettingT<GameSettingCollection> iClassHealer("iClassHealer", 2320);
SettingT<GameSettingCollection> iClassMage("iClassMage", 67030);
SettingT<GameSettingCollection> iClassBard("iClassBard", 116772);
SettingT<GameSettingCollection> iPlayerCustomClass("iPlayerCustomClass", 141379);
SettingT<GameSettingCollection> iClassPriest("iClassPriest", 145285);
SettingT<GameSettingCollection> iClassWarrior("iClassWarrior", 145287);
SettingT<GameSettingCollection> iClassBarbarian("iClassBarbarian", 145288);
SettingT<GameSettingCollection> iClassCrusader("iClassCrusader", 145289);
SettingT<GameSettingCollection> iClassScout("iClassScout", 145290);
SettingT<GameSettingCollection> iClassArcher("iClassArcher", 145291);
SettingT<GameSettingCollection> iClassRogue("iClassRogue", 145292);
SettingT<GameSettingCollection> iClassThief("iClassThief", 145295);
SettingT<GameSettingCollection> iClassMonk("iClassMonk", 145321);
SettingT<GameSettingCollection> iClassSorcerer("iClassSorcerer", 145324);
SettingT<GameSettingCollection> iClassBattlemage("iClassBattlemage", 145815);
SettingT<GameSettingCollection> iClassWitchhunter("iClassWitchhunter", 145816);
SettingT<GameSettingCollection> iClassSpellsword("iClassSpellsword", 146439);
SettingT<GameSettingCollection> iClassNightblade("iClassNightblade", 146440);
SettingT<GameSettingCollection> iClassCharactergenClass("iClassCharactergenClass", 143590);
SettingT<GameSettingCollection> fEssentialStimpakTime("fEssentialStimpakTime", 2.0f);
SettingT<GameSettingCollection> fEssentialDeathTime("fEssentialDeathTime", 30.0f);
SettingT<GameSettingCollection> fEssentialCompanionDeathTime("fEssentialCompanionDeathTime", 10.0f);
SettingT<GameSettingCollection> fEssentialHealthPercentReGain("fEssentialHealthPercentReGain", 0.3f);
SettingT<GameSettingCollection> iNumberActorsGoThroughLoadDoorInCombat("iNumberActorsGoThroughLoadDoorInCombat", 2);
SettingT<GameSettingCollection> fPlayerMaxBlockResistance("fPlayerMaxBlockResistance", 100.0f);
SettingT<GameSettingCollection> fPlayerDropDistance("fPlayerDropDistance", 100.0f);
SettingT<GameSettingCollection> iActivatePickLength("iActivatePickLength", 150);
SettingT<GameSettingCollection> fObjectHitWeaponReach("fObjectHitWeaponReach", 150.0f);
SettingT<GameSettingCollection> fObjectHitH2HReach("fObjectHitH2HReach", 64.0f);
SettingT<GameSettingCollection> fObjectHitTwoHandReach("fObjectHitTwoHandReach", 112.0f);
SettingT<GameSettingCollection> iFlyLandingPreferredSpeed("iFlyLandingPreferredSpeed", 2);
SettingT<GameSettingCollection> iFlyMountedFastTravelPreferredSpeed("iFlyMountedFastTravelPreferredSpeed", 2);
SettingT<GameSettingCollection> fPlayerFlyingMountMaxPitch("fPlayerFlyingMountMaxPitch", 30.0f);
SettingT<GameSettingCollection> fPlayerFlyingMountMaxRoll("fPlayerFlyingMountMaxRoll", 45.0f);
SettingT<GameSettingCollection> fRemoveExcessDeadTime("fRemoveExcessDeadTime", 10.0f);
SettingT<GameSettingCollection> iRemoveExcessDeadCount("iRemoveExcessDeadCount", 15);
SettingT<GameSettingCollection> iRemoveExcessDeadTotalActorCount("iRemoveExcessDeadTotalActorCount", 20);
SettingT<GameSettingCollection> fRemoveExcessDeadComplexTime("fRemoveExcessComplexDeadTime", 2.5f);
SettingT<GameSettingCollection> iRemoveExcessDeadComplexCount("iRemoveExcessDeadComplexCount", 3);
SettingT<GameSettingCollection> iRemoveExcessDeadComplexTotalActorCount("iRemoveExcessDeadComplexTotalActorCount", 20);
SettingT<GameSettingCollection> fActorAnimZAdjust("fActorAnimZAdjust", 1.8f);
SettingT<GameSettingCollection> fDeathSoundMaxDistance("fDeathSoundMaxDistance", 1000.0f);
SettingT<GameSettingCollection> fExplosionKnockStateExplodeDownTime("fExplosionKnockStateExplodeDownTime", 15.0f);
SettingT<GameSettingCollection> fExplosionForceKnockdownMinimum("fExplosionForceKnockdownMinimum", 0.15f);
SettingT<GameSettingCollection> fExplosionForceClutterUpBias("fExplosionForceClutterUpBias", 0.5f);
SettingT<GameSettingCollection> fExplosionForceMultLinear("fExplosionForceMultLinear", 1.0f);
SettingT<GameSettingCollection> fExplosionForceMultAngular("fExplosionForceMultAngular", 1.0f);
SettingT<GameSettingCollection> fExplosionLOSBuffer("fExplosionLOSBuffer", 3.0f);
SettingT<GameSettingCollection> fExplosionImageSpaceSwapPower("fExplosionImageSpaceSwapPower", 0.6f);
SettingT<GameSettingCollection> sExplosionSplashParticles("sExplosionSplashParticles", "Effects\\ExplosionSplash.NIF");
SettingT<GameSettingCollection> fExplosionSplashRadius("fExplosionSplashRadius", 1.0f);
SettingT<GameSettingCollection> fExplosionMaxImpulse("fExplosionMaxImpulse", 8000.0f);
SettingT<GameSettingCollection> fExplosionLOSBufferDistance("fExplosionLOSBufferDistance", 24.0f);
SettingT<GameSettingCollection> fExplosionWaterRadiusRatio("fExplosionWaterRadiusRatio", 0.75f);
SettingT<GameSettingCollection> fExplosionDecalMinObjectSize("fExplosionDecalMinObjectSize", 64.0f);
SettingT<GameSettingCollection> fExplosionSourceRefMult("fExplosionSourceRefMult", 1.0f);
SettingT<GameSettingCollection> iNumExplosionDecalCDPoint("iNumExplosionDecalCDPoint", 250);
SettingT<GameSettingCollection> fConeProjectileForceBase("fConeProjectileForceBase", 0.5f);
SettingT<GameSettingCollection> fConeProjectileForceMult("fConeProjectileForceMult", 1.0f);
SettingT<GameSettingCollection> fConeProjectileForceMultLinear("fConeProjectileForceMultLinear", 1.0f);
SettingT<GameSettingCollection> fConeProjectileForceMultAngular("fConeProjectileForceMultAngular", 0.5f);
SettingT<GameSettingCollection> fConeProjectileEnvironmentTimer("fConeProjectileEnvironmentTimer", 0.1f);
SettingT<GameSettingCollection> fConeProjectileEnvironmentDistance("fConeProjectileEnvironmentDistance", 500.0f);
SettingT<GameSettingCollection> fConeProjectileWaterScaleMult("fConeProjectileWaterScaleMult", 100.0f);
SettingT<GameSettingCollection> fHazardDropMaxDistance("fHazardDropMaxDistance", 1024.0f);
SettingT<GameSettingCollection> fGameplayImpulseScale("fGameplayImpulseScale", 150.0f);
SettingT<GameSettingCollection> fGameplayImpulseMultTrap("fGameplayImpulseMultTrap", 0.15f);
SettingT<GameSettingCollection> fGameplayImpulseMultBiped("fGameplayImpulseMultBiped", 0.2f);
SettingT<GameSettingCollection> fGameplayImpulseMultProp("fGameplayImpulseMultProp", 0.1f);
SettingT<GameSettingCollection> fGameplayImpulseMultClutter("fGameplayImpulseMultClutter", 1.0f);
SettingT<GameSettingCollection> fGameplayImpulseMinMass("fGameplayImpulseMinMass", 5.0f);
SettingT<GameSettingCollection> fGameplayImpulseMultDebrisLarge("fGameplayImpulseMultDebrisLarge", 1.0f);
SettingT<GameSettingCollection> iGameplayiSpeakingEmotionDeltaChange("iGameplayiSpeakingEmotionDeltaChange", 10);
SettingT<GameSettingCollection> iGameplayiSpeakingEmotionListenValue("iGameplayiSpeakingEmotionListenValue", 50);
SettingT<GameSettingCollection> fGameplayiSpeakingEmotionMinDeltaChange("fGameplayiSpeakingEmotionMinDeltaChange", 30.0f);
SettingT<GameSettingCollection> fGameplayiSpeakingEmotionMaxDeltaChange("fGameplayiSpeakingEmotionMaxDeltaChange", 30.0f);
SettingT<GameSettingCollection> fGameplaySpeakingEmotionMaxChangeValue("fGameplaySpeakingEmotionMaxChangeValue", 1.5f);
SettingT<GameSettingCollection> fGameplaySpeakingEmotionMinChangeValue("fGameplaySpeakingEmotionMinChangeValue", 0.0f);
SettingT<GameSettingCollection> fGameOutofDialogueMenuTimer("fGameOutofDialogueMenuTimer", 25.0f);
SettingT<GameSettingCollection> fGameOutofDialogueCameraMenuTimer("fGameOutofDialogueCameraMenuTimer", 0.1f);
SettingT<GameSettingCollection> fGameplayVoiceFilePadding("fGameplayVoiceFilePadding", 0.0f);
SettingT<GameSettingCollection> fDialogueMenuFOV("fDialogueMenuFOV", 50.0f);
SettingT<GameSettingCollection> fDialogueFirstMenuFOV("fDialogueFirstMenuFOV", 50.0f);
SettingT<GameSettingCollection> fDialogueChangeRateFOV("fDialogueChangeRateFOV", 1.0f);
SettingT<GameSettingCollection> fDialogueMenuPlayerSlowDownMult("fDialogueMenuPlayerSlowDownMult", 0.4f);
SettingT<GameSettingCollection> fReFocusOnDialogueActor("fReFocusOnDialogueActor", 1.0f);
SettingT<GameSettingCollection> fPlayerFireWeaponEvent("fPlayerFireWeaponEvent", 10.0f);
SettingT<GameSettingCollection> iXPRewardKillOpponent("iXPRewardKillOpponent", 20);
SettingT<GameSettingCollection> iXPRewardDiscoverMapMarker("iXPRewardDiscoverMapMarker", 10);
SettingT<GameSettingCollection> iXPRewardDiscoverSecretArea("iXPRewardDiscoverSecretArea", 10);
SettingT<GameSettingCollection> iDialogueDispositionFriendValue("iDialogueDispositionFriendValue", 50);
SettingT<GameSettingCollection> fZKeySpringDamping("fZKeySpringDamping", 0.5f);
SettingT<GameSettingCollection> fZKeySpringElasticity("fZKeySpringElasticity", 0.2f);
SettingT<GameSettingCollection> fZKeyObjectDamping("fZKeyObjectDamping", 0.75f);
SettingT<GameSettingCollection> fZKeyMaxForce("fZKeyMaxForce", 250.0f);
SettingT<GameSettingCollection> fZKeyMaxForceScaleHigh("fZKeyMaxForceScaleHigh", 1.0f);
SettingT<GameSettingCollection> fZKeyMaxForceScaleLow("fZKeyMaxForceScaleLow", 0.2f);
SettingT<GameSettingCollection> fZKeyMaxForceWeightHigh("fZKeyMaxForceWeightHigh", 300.0f);
SettingT<GameSettingCollection> fZKeyMaxForceWeightLow("fZKeyMaxForceWeightLow", 0.0f);
SettingT<GameSettingCollection> fZKeyMaxContactMassRatio("fZKeyMaxContactMassRatio", 4.0f);
SettingT<GameSettingCollection> fZKeyMaxContactDistance("fZKeyMaxContactDistance", 10.0f);
SettingT<GameSettingCollection> fZKeyComplexHelperMinDistance("fZKeyComplexHelperMinDistance", 6.0f);
SettingT<GameSettingCollection> fZKeyComplexHelperScale("fZKeyComplexHelperScale", 2.0f);
SettingT<GameSettingCollection> fZKeyComplexHelperWeightMax("fZKeyComplexHelperWeightMax", 100.0f);
SettingT<GameSettingCollection> fZKeyComplexHelperWeightMin("fZKeyComplexHelperWeightMin", 0.0f);
SettingT<GameSettingCollection> fZKeyHeavyWeight("fZKeyHeavyWeight", 75.0f);
SettingT<GameSettingCollection> fCommentOnPlayerActionsTimer("fCommentOnPlayerActionsTimer", 10.0f);
SettingT<GameSettingCollection> fSayOncePerDayInfoTimer("fSayOncePerDayInfoTimer", 12.0f);
SettingT<GameSettingCollection> fCommentOnPlayerKnockingThings("fCommentOnPlayerKnockingThings", 20.0f);
SettingT<GameSettingCollection> fCameraShakeTime("fCameraShakeTime", 1.25f);
SettingT<GameSettingCollection> fCameraShakeFadeTime("fCameraShakeFadeTime", 0.25f);
SettingT<GameSettingCollection> fCameraShakeMultMin("fCameraShakeMultMin", 0.0f);
SettingT<GameSettingCollection> fCameraShakeDistMin("fCameraShakeDistMin", 300.0f);
SettingT<GameSettingCollection> fCameraShakeDistFadeStart("fCameraShakeDistFadeStart", 2000.0f);
SettingT<GameSettingCollection> fCameraShakeDistFadeDelta("fCameraShakeDistFadeDelta", 2500.0f);
SettingT<GameSettingCollection> fCameraShakeExplosionDistMult("fCameraShakeExplosionDistMult", 0.001f);
SettingT<GameSettingCollection> fVATSSmartCameraCheckStepDistance("fVATSSmartCameraCheckStepDistance", 128.0f);
SettingT<GameSettingCollection> fVATSSmartCameraCheckStepCount("fVATSSmartCameraCheckStepCount", 5.0f);
SettingT<GameSettingCollection> fVATSSmartCameraCheckHeightOffset("fVATSSmartCameraCheckHeightOffset", -30.0f);
SettingT<GameSettingCollection> fVATSSmartCameraCheckHeightMin("fVATSSmartCameraCheckHeightMin", 60.0f);
SettingT<GameSettingCollection> fDialogueSmartCameraCheckHeightOffset("fDialogueSmartCameraCheckHeightOffset", -10.0f);
SettingT<GameSettingCollection> fPlayerDetectActorValue("fPlayerDetectActorValue", -35.0f);
SettingT<GameSettingCollection> fFastTravelSpeedMult("fFastTravelSpeedMult", 1.0f);
SettingT<GameSettingCollection> fDistanceAutomaticallyActivateDoor("fDistanceAutomaticallyActivateDoor", 250.0f);
SettingT<GameSettingCollection> fDistanceFadeActorAutoLoadDoor("fDistanceFadeActorAutoLoadDoor", 150.0f);
SettingT<GameSettingCollection> iTrainingNumAllowedPerLevel("iTrainingNumAllowedPerLevel", 5);
SettingT<GameSettingCollection> iTrainingJourneymanSkill("iTrainingJourneymanSkill", 50);
SettingT<GameSettingCollection> iTrainingExpertSkill("iTrainingExpertSkill", 75);
SettingT<GameSettingCollection> iTrainingMasterSkill("iTrainingMasterSkill", 90);
SettingT<GameSettingCollection> iTrainingJourneymanCost("iTrainingJourneymanCost", 1);
SettingT<GameSettingCollection> iTrainingExpertCost("iTrainingExpertCost", 3);
SettingT<GameSettingCollection> iTrainingMasterCost("iTrainingMasterCost", 5);
SettingT<GameSettingCollection> fTrainingBaseCost("fTrainingBaseCost", 50.0f);
SettingT<GameSettingCollection> fTrainingMultCost("fTrainingMultCost", 2.0f);
SettingT<GameSettingCollection> fTimerForPlayerFurnitureEnter("fTimerForPlayerFurnitureEnter", 3.0f);
SettingT<GameSettingCollection> fLowHealthTutorialPercentage("fLowHealthTutorialPercentage", 0.25f);
SettingT<GameSettingCollection> fLowMagickaTutorialPercentage("fLowMagickaTutorialPercentage", 0.25f);
SettingT<GameSettingCollection> fLowStaminaTutorialPercentage("fLowStaminaTutorialPercentage", 0.25f);
SettingT<GameSettingCollection> fLethalRads("fLethalRads", 1000.0f);
SettingT<GameSettingCollection> fLethalFatigue("fLethalFatigue", 1000.0f);
SettingT<GameSettingCollection> fSprintBatteryDrainRate("fSprintBatteryDrainRate", 15.0f);
SettingT<GameSettingCollection> fTryTalkAnimationTimer("fTryTalkAnimationTimer", 3.0f);
SettingT<GameSettingCollection> iTryTalkAnimationAmount("iTryTalkAnimationAmount", 5);
SettingT<GameSettingCollection> fDialogueDefaultInterruptPercent("fDialogueDefaultInterruptPercent", 0.08f);
SettingT<GameSettingCollection> fDialoguePaddedAudioSubtitlePercent("fDialoguePaddedAudioSubtitlePercent", 0.3f);
SettingT<GameSettingCollection> fDialoguePaddedAudioLengthMin("fDialoguePaddedAudioLengthMin", 2.5f);

namespace PowerArmor {

SettingT<GameSettingCollection> fNewBatteryCapacity("fNewBatteryCapacity", 100.0f);
SettingT<GameSettingCollection> fPowerArmorNPCArmorDamageMultiplier("fPowerArmorNPCArmorDamageMultiplier", 2.0f);
SettingT<GameSettingCollection> fPowerArmorPCArmorDamageMultiplier("fPowerArmorPCArmorDamageMultiplier", 1.0f);

}  // namespace PowerArmor

SettingT<GameSettingCollection> fAPRestoredOnPowerArmorExit("fAPRestoredOnPowerArmorExit", 30.0f);
SettingT<GameSettingCollection> fPowerArmorPowerDrainPerActionPoint("fPowerArmorPowerDrainPerActionPoint", 0.5f);
SettingT<GameSettingCollection> fPowerArmorPowerDrainPerSecondRunning("fPowerArmorPowerDrainPerSecondRunning", 0.5f);
SettingT<GameSettingCollection> fPowerArmorPowerDrainPerMeleeAttack("fPowerArmorPowerDrainPerMeleeAttack", 5.0f);
SettingT<GameSettingCollection> fPowerArmorPowerDrainPerJump("fPowerArmorPowerDrainPerJump", 5.0f);
SettingT<GameSettingCollection> fPowerArmorPowerDrainPerImpactLand("fPowerArmorPowerDrainPerImpactLand", 10.0f);
SettingT<GameSettingCollection> fPowerArmorLowBatterySoundThreshold("fPowerArmorLowBatterySoundThreshold", 25.0f);
SettingT<GameSettingCollection> fPerkComponentRadarCheckDistance("fPerkComponentRadarCheckDistance", 192.0f);
SettingT<GameSettingCollection> fPerkComponentRadarDeactivateDistance("fPerkComponentRadarDeactivateDistance", 96.0f);
SettingT<GameSettingCollection> fPerkComponentRadarVATSBurstAmount("fPerkComponentRadarVATSBurstAmount", -1.5f);
SettingT<GameSettingCollection> fPerkComponentRadarVATSBrightness("fPerkComponentRadarVATSBrightness", 0.33f);

namespace GamePlayFormulas {

float GetActorAmmoDesirability(unsigned short asAmmoDamage) {
    return static_cast<float>(asAmmoDamage);
}

float GetActorClothingDesirability(unsigned int aiClothingValue) {
    return static_cast<float>(aiClothingValue);
}

float GetActorArmorDesirability(float afActorArmorRating, float afHealth) {
    return afActorArmorRating + afHealth;
}

}  // namespace GamePlayFormulas

SettingT<GameSettingCollection> fMoveWeightMin("fMoveWeightMin", 0.0f);
SettingT<GameSettingCollection> fMoveWeightMax("fMoveWeightMax", 150.0f);
SettingT<GameSettingCollection> fMoveEncumEffect("fMoveEncumEffect", 0.4f);
SettingT<GameSettingCollection> fMoveEncumEffectNoWeapon("fMoveEncumEffectNoWeapon", 0.3f);
SettingT<GameSettingCollection> fMoveWeightFactorSpeedPercentageMin("fMoveWeightFactorSpeedPercentageMin", 0.5f);

namespace GamePlayFormulas {

float GetHavokMovementMult(float afDrawnWeaponWeight) {
    float fresult = 1.0f;
    if (afDrawnWeaponWeight > 0.0f) {
        float fweightC = fMoveWeightMax.uValue.f;
        float w = afDrawnWeaponWeight;
        if (w >= fweightC)
            w = fweightC;
        float lo = fMoveWeightMin.uValue.f;
        if (!(w > lo))
            w = lo;
        fresult = (1.0f - (w - lo) / (fweightC - lo)) * (1.0f - fMoveWeightFactorSpeedPercentageMin.uValue.f) + fMoveWeightFactorSpeedPercentageMin.uValue.f;
    }
    return fresult;
}

}  // namespace GamePlayFormulas

SettingT<GameSettingCollection> fMoveCharWalkBase("fMoveCharWalkBase", 85.0f);
SettingT<GameSettingCollection> fMoveFlyWalkMult("fMoveFlyWalkMult", 50.0f);
SettingT<GameSettingCollection> fMoveFlyRunMult("fMoveFlyRunMult", 20.0f);
SettingT<GameSettingCollection> fMoveCharRunBase("fMoveCharRunBase", 370.0f);
SettingT<GameSettingCollection> fMoveSprintMult("fMoveSprintMult", 1.3f);
SettingT<GameSettingCollection> fSprintEncumbranceMult("fSprintEncumbranceMult", 1.0f);

namespace GamePlayFormulas {

float GetActorFlyWalkSpeed(ActorValueOwner *apActor, float afEquippedWeight, bool abSneaking) {
    float flySpeed = GetActorWalkSpeed(apActor, afEquippedWeight, abSneaking);
    float factor = fMoveFlyWalkMult.uValue.f;
    return flySpeed * factor;
}

float GetActorFlyRunSpeed(ActorValueOwner *apActor, float afEquippedWeight, bool abSneaking, bool abSprinting) {
    float flySpeed = GetActorRunSpeed(apActor, afEquippedWeight, abSneaking, abSprinting);
    float factor = fMoveFlyRunMult.uValue.f;
    return flySpeed * factor;
}

float GetActorMaxEncumbrance(float afStrength) {
    if (fActorStrengthEncumbranceMult.Float() * afStrength >= 0.0f)
        return fActorStrengthEncumbranceMult.Float() * afStrength;
    return 0.0f;
}

float GetActorObjectDesirability(unsigned int aiValue) {
    return static_cast<float>(aiValue);
}

float CalcLowLevelNPCHealthMult(int aiCalcLevel) {
    int count = iLowLevelNPCMaxLevel.uValue.i;
    float fretval = 1.0f;
    if (aiCalcLevel < count) {
        float range = 1.0f - fLowLevelNPCBaseHealthMult.uValue.f;
        float ratio = static_cast<float>(aiCalcLevel) / count;
        fretval = ratio * range + fLowLevelNPCBaseHealthMult.uValue.f;
    }
    return fretval;
}

int CalcPCBaseHealth(int aiValue, int aiValue2) {
    return static_cast<int>(fPCBaseHealthMult.Float()) * aiValue2;
}

float GetRepairedCondition(int aiRepairSkill, float afCondition1, float afCondition2, int *apiMinSkillNeeded) {
    float fskillCap = aiRepairSkill;
    afCondition2 *= 0.1f;
    afCondition1 *= 0.1f;
    float fskillFactor = (fRepairMax.uValue.f - fRepairMin.uValue.f) * fskillCap * 0.01f;
    float fresult = afCondition1 < afCondition2 ? afCondition1 : afCondition2;
    fresult *= fRepairScavengeMult.uValue.f;
    float fitemFactor = fRepairSkillMax.uValue.f - fRepairSkillBase.uValue.f;
    float fbestCondition = fitemFactor * fskillCap * 0.01f + fRepairSkillBase.uValue.f;
    float hi = BSMAX(afCondition1, afCondition2);
    float fValue = fRepairMin.uValue.f + hi + fskillFactor + fresult;
    if (fValue >= fbestCondition)
        fValue = fbestCondition;
    if (apiMinSkillNeeded) {
        float f = hi * 100.0f;
        int i = static_cast<int>(f);
        int hh = static_cast<int>(static_cast<float>(i + (f - i >= 0.5f)));
        float fOther = fValue * 100.0f;
        int j = static_cast<int>(fOther);
        int rr = static_cast<int>(static_cast<float>(j + (fOther - j >= 0.5f)));
        if (rr <= hh)
            *apiMinSkillNeeded = static_cast<int>((hi + 0.1f - fRepairSkillBase.uValue.f) * 100.0f / fitemFactor);
    }
    return fValue * 10.0f;
}

int BuyRecharge(float afMaxCharge, float afCurrentCharge) {
    return static_cast<int>((afMaxCharge - afCurrentCharge) * fRechargeGoldMult.Float());
}

float CalculatePotionStrength(float afMortorQuality, float afChance) {
    return fPotionMortPestleMult.Float() * afMortorQuality + afChance;
}

void CalculatePotionMagnitude(float &aiMagnitude, float afEffectCost, float afPotionStrength, int aiEquipment, bool bhostile,
    float afRetortQuality, float afAlembicQuality, float afCalcinatorQuality, bool abPoison) {
    float base = powf(afPotionStrength / afEffectCost / fMagicDurMagBaseCostMult.uValue.f, 1.0f / fMagicCostScale.uValue.f);
    aiMagnitude = base;
    switch (aiEquipment) {
    case 1:
        if (!bhostile) {
            if (!abPoison)
                aiMagnitude = base * afRetortQuality * fPotionT3RetMagMult.uValue.f + base;
            break;
        }
    case 2:
        if (bhostile && !abPoison)
            aiMagnitude = base * afAlembicQuality * fPotionT3AleMagMult.uValue.f + base;
        break;
    case 4:
        if (!bhostile && !abPoison) {
            aiMagnitude = base * afRetortQuality * fPotionT3RetMagMult.uValue.f * afCalcinatorQuality * fPotionT3CalMagMult.uValue.f + base;
            break;
        }
    case 3:
        aiMagnitude = base * afCalcinatorQuality * fPotionT3CalMagMult.uValue.f + base;
        break;
    case 5:
        if (bhostile && !abPoison)
            aiMagnitude = base * afAlembicQuality * fPotionT3AleMagMult.uValue.f * afCalcinatorQuality * fPotionT3CalMagMult.uValue.f + base;
        else
            aiMagnitude = base * afCalcinatorQuality * fPotionT3CalMagMult.uValue.f + base;
        break;
    }
}

float SwimBreathTime(TESObjectREFR &arRef) {
    TESObjectREFR *target = 0;
    if (arRef.GetFormTypeAsChar() == 65)
        target = &arRef;
    float result = fActorSwimBreathTime.uValue.f;
    if (target)
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_BREATH_TIMER, static_cast<Actor *>(target), &result);
    return result;
}

float SwimBreathDamage(int aiMaxHealth) {
    return static_cast<float>(aiMaxHealth) * fActorSwimBreathDamage.Float();
}

float CalculateEnchantmentCost(float afBaseCost, float afEnchantpoints, float afMagicEffectpoints) {
    if (afBaseCost != 0.0f)
        return fEnchantmentPointsMult.Float() * afEnchantpoints + afBaseCost + fEnchantmentEffectPointsMult.Float() * afMagicEffectpoints;
    return 0.0f;
}

}  // namespace GamePlayFormulas

SettingT<GameSettingCollection> fImpactShaderMaxDistance("fImpactShaderMaxDistance", 5000.0f);
SettingT<GameSettingCollection> fImpactShaderMinMagnitude("fImpactShaderMinMagnitude", 0.1f);
SettingT<GameSettingCollection> fImpactShaderMaxMagnitude("fImpactShaderMaxMagnitude", 5.0f);

namespace GamePlayFormulas {

float CalcImpactShaderAmount(float afDistance) {
    if (afDistance > fImpactShaderMaxDistance.Float())
        return 0.0f;
    return (1.0f - afDistance / fImpactShaderMaxDistance.Float()) * (fImpactShaderMaxMagnitude.Float() - fImpactShaderMinMagnitude.Float()) + fImpactShaderMinMagnitude.Float();
}

}  // namespace GamePlayFormulas

SettingT<GameSettingCollection> iXPBase("iXPBase", 1000);
SettingT<GameSettingCollection> iXPBumpBase("iXPBumpBase", 100);
SettingT<GameSettingCollection> fHackingExperienceBase("fHackingExperienceBase", 10.0f);
SettingT<GameSettingCollection> fDiffMultHPToPC_VE("fDiffMultHPToPCVE", 0.5f);
SettingT<GameSettingCollection> fDiffMultHPToPC_E("fDiffMultHPToPCE", 0.75f);
SettingT<GameSettingCollection> fDiffMultHPToPC_N("fDiffMultHPToPCN", 1.0f);
SettingT<GameSettingCollection> fDiffMultHPToPC_H("fDiffMultHPToPCH", 1.5f);
SettingT<GameSettingCollection> fDiffMultHPToPC_VH("fDiffMultHPToPCVH", 2.0f);
SettingT<GameSettingCollection> fDiffMultHPToPC_SV("fDiffMultHPToPCSV", 2.0f);
SettingT<GameSettingCollection> fDiffMultHPToPC_TSV("fDiffMultHPToPCTSV", 2.0f);
SettingT<GameSettingCollection> fDiffMultHPByPC_VE("fDiffMultHPByPCVE", 2.0f);
SettingT<GameSettingCollection> fDiffMultHPByPC_E("fDiffMultHPByPCE", 1.5f);
SettingT<GameSettingCollection> fDiffMultHPByPC_N("fDiffMultHPByPCN", 1.0f);
SettingT<GameSettingCollection> fDiffMultHPByPC_H("fDiffMultHPByPCH", 0.75f);
SettingT<GameSettingCollection> fDiffMultHPByPC_VH("fDiffMultHPByPCVH", 0.5f);
SettingT<GameSettingCollection> fDiffMultHPByPC_SV("fDiffMultHPByPCSV", 0.5f);
SettingT<GameSettingCollection> fDiffMultHPByPC_TSV("fDiffMultHPByPCTSV", 0.5f);
SettingT<GameSettingCollection> fDiffMultXP_VE("fDiffMultXPVE", 0.5f);
SettingT<GameSettingCollection> fDiffMultXP_E("fDiffMultXPE", 0.75f);
SettingT<GameSettingCollection> fDiffMultXP_N("fDiffMultXPN", 1.0f);
SettingT<GameSettingCollection> fDiffMultXP_H("fDiffMultXPH", 1.5f);
SettingT<GameSettingCollection> fDiffMultXP_VH("fDiffMultXPVH", 2.0f);
SettingT<GameSettingCollection> fDiffMultXP_SV("fDiffMultXPSV", 2.0f);
SettingT<GameSettingCollection> fDiffMultXP_TSV("fDiffMultXPTSV", 2.0f);
SettingT<GameSettingCollection> fDiffMultLegendaryChance_VE("fDiffMultLegendaryChance_VE", 0.5f);
SettingT<GameSettingCollection> fDiffMultLegendaryChance_E("fDiffMultLegendaryChance_E", 1.0f);
SettingT<GameSettingCollection> fDiffMultLegendaryChance_N("fDiffMultLegendaryChance_N", 2.0f);
SettingT<GameSettingCollection> fDiffMultLegendaryChance_H("fDiffMultLegendaryChance_H", 5.0f);
SettingT<GameSettingCollection> fDiffMultLegendaryChance_VH("fDiffMultLegendaryChance_VH", 10.0f);
SettingT<GameSettingCollection> fDiffMultLegendaryChance_SV("fDiffMultLegendaryChance_SV", 20.0f);
SettingT<GameSettingCollection> fDiffMultLegendaryChance_TSV("fDiffMultLegendaryChance_TSV", 20.0f);
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_VE("fDiffMultLegendaryRarity_VE", 10.0f);
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_E("fDiffMultLegendaryRarity_E", 5.0f);
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_N("fDiffMultLegendaryRarity_N", 2.0f);
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_H("fDiffMultLegendaryRarity_H", 1.0f);
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_VH("fDiffMultLegendaryRarity_VH", 0.5f);
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_SV("fDiffMultLegendaryRarity_SV", 0.1f);
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_TSV("fDiffMultLegendaryRarity_TSV", 0.1f);
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_VE("fDiffMultEffectMagnitude_VE", 1.0f);
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_E("fDiffMultEffectMagnitude_E", 1.0f);
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_N("fDiffMultEffectMagnitude_N", 1.0f);
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_H("fDiffMultEffectMagnitude_H", 1.0f);
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_VH("fDiffMultEffectMagnitude_VH", 1.0f);
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_SV("fDiffMultEffectMagnitude_SV", 0.1f);
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_TSV("fDiffMultEffectMagnitude_TSV", 0.1f);
SettingT<GameSettingCollection> fDiffMultEffectDuration_VE("fDiffMultEffectDuration_VE", 1.0f);
SettingT<GameSettingCollection> fDiffMultEffectDuration_E("fDiffMultEffectDuration_E", 1.0f);
SettingT<GameSettingCollection> fDiffMultEffectDuration_N("fDiffMultEffectDuration_N", 1.0f);
SettingT<GameSettingCollection> fDiffMultEffectDuration_H("fDiffMultEffectDuration_H", 1.0f);
SettingT<GameSettingCollection> fDiffMultEffectDuration_VH("fDiffMultEffectDuration_VH", 1.0f);
SettingT<GameSettingCollection> fDiffMultEffectDuration_SV("fDiffMultEffectDuration_SV", 0.1f);
SettingT<GameSettingCollection> fDiffMultEffectDuration_TSV("fDiffMultEffectDuration_TSV", 0.1f);
SettingT<GameSettingCollection> fXPDeathRewardHealthThreshold("fXPDeathRewardHealthThreshold", 0.75f);

namespace GamePlayFormulas {

bool ShouldRewardExperienceForKill(float afPCDamage, float afOriginalHealth) {
    return afPCDamage >= fXPDeathRewardHealthThreshold.Float() * afOriginalHealth;
}

}  // namespace GamePlayFormulas

SettingT<GameSettingCollection> fLockSkillBase("fLockSkillBase", 0.0f);
SettingT<GameSettingCollection> fLockSkillMult("fLockSkillMult", 12.0f);
SettingT<GameSettingCollection> fLockMaxChance("fLockMaxChance", 1.0f);
SettingT<GameSettingCollection> fLockMinChance("fLockMinChance", 0.0f);

namespace GamePlayFormulas {

float GetForceLockChance(float afPlayerPerception, int aiLockLevel) {
    float v = fLockSkillMult.uValue.f * afPlayerPerception;
    v += fLockSkillBase.uValue.f;
    v -= aiLockLevel;
    v *= 0.01f;
    if (v >= fLockMaxChance.uValue.f)
        v = fLockMaxChance.uValue.f;
    float fValue = fLockMinChance.uValue.f;
    if (v > fValue)
        fValue = v;
    return fValue;
}

bool CanPickLockGateCheck(LOCK_LEVEL aeLockLevel) {
    float fplayerLevel = -1.0f;
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::GET_PLAYER_GATE_LOCKPICK, pPlayer, &fplayerLevel);
    return fplayerLevel >= aeLockLevel;
}

}  // namespace GamePlayFormulas

SettingT<GameSettingCollection> iHackingMinWords("iHackingMinWords", 6);
SettingT<GameSettingCollection> iHackingMaxWords("iHackingMaxWords", 20);

namespace GamePlayFormulas {

bool CanHackGateCheck(LOCK_LEVEL aeLockLevel) {
    float fplayerLevel = -1.0f;
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::GET_PLAYER_GATE_HACKING, pPlayer, &fplayerLevel);
    return fplayerLevel >= aeLockLevel;
}

}  // namespace GamePlayFormulas

SettingT<GameSettingCollection> fLockpickXPRewardEasy("fLockpickXPRewardEasy", 30.0f);
SettingT<GameSettingCollection> fLockpickXPRewardAverage("fLockpickXPRewardAverage", 40.0f);
SettingT<GameSettingCollection> fLockpickXPRewardHard("fLockpickXPRewardHard", 50.0f);
SettingT<GameSettingCollection> fLockpickXPRewardVeryHard("fLockpickXPRewardVeryHard", 60.0f);

namespace GamePlayFormulas {

float GetLockXPReward(LOCK_LEVEL aeLockLevel) {
    float uResult = 0.0f;
    switch (aeLockLevel) {
    case LL_EASY:
        uResult = 30.0f;
        break;
    case LL_AVERAGE:
        uResult = 40.0f;
        break;
    case LL_HARD:
        uResult = 50.0f;
        break;
    case LL_VERYHARD:
        uResult = 60.0f;
        break;
    }
    return uResult;
}

}  // namespace GamePlayFormulas

SettingT<GameSettingCollection> fSkillUsageLockPickEasy("fSkillUsageLockPickEasy", 2.0f);
SettingT<GameSettingCollection> fSkillUsageLockPickAverage("fSkillUsageLockPickAverage", 3.0f);
SettingT<GameSettingCollection> fSkillUsageLockPickHard("fSkillUsageLockPickHard", 4.0f);
SettingT<GameSettingCollection> fSkillUsageLockPickVeryHard("fSkillUsageLockPickVeryHard", 5.0f);

namespace GamePlayFormulas {

float GetLockPickSkillUsage(unsigned int auiLockLevel) {
    float uResult = 0.0f;
    switch (auiLockLevel) {
    case 0:
        uResult = 2.0f;
        break;
    case 1:
        uResult = 3.0f;
        break;
    case 2:
        uResult = 4.0f;
        break;
    case 3:
        uResult = 5.0f;
        break;
    }
    return uResult;
}

}  // namespace GamePlayFormulas

SettingT<GameSettingCollection> fSkillUsageLockPickBroken("fSkillUsageLockPickBroken", 1.0f);

namespace GamePlayFormulas {

float GetLockPickBrokenSkillUsage() {
    return fSkillUsageLockPickBroken.Float();
}

}  // namespace GamePlayFormulas

SettingT<GameSettingCollection> fLockpickBrokenPicksMult("fLockpickBrokenPicksMult", 5.0f);
SettingT<GameSettingCollection> fLockpickSkillSweetSpotBase("fLockpickSkillSweetSpotBase", 0.82f);
SettingT<GameSettingCollection> fLockpickSkillSweetSpotMult("fLockpickSkillSweetSpotMult", 0.012f);
SettingT<GameSettingCollection> fSweetSpotEasy("fSweetSpotEasy", 17.0f);
SettingT<GameSettingCollection> fSweetSpotAverage("fSweetSpotAverage", 8.0f);
SettingT<GameSettingCollection> fSweetSpotHard("fSweetSpotHard", 5.0f);
SettingT<GameSettingCollection> fSweetSpotVeryHard("fSweetSpotVeryHard", 3.0f);

namespace GamePlayFormulas {

float GetSweetSpotAngle(float afPlayerSkill, unsigned int auiLockLevel, unsigned int auiNumPicksBroken, float afPerkBonuses) {
    float fsweetSpotSetting = (fLockpickSkillSweetSpotMult.uValue.f * afPlayerSkill + fLockpickSkillSweetSpotBase.uValue.f) * afPerkBonuses;
    float fsweetSpotSkillFactor = auiNumPicksBroken * fLockpickBrokenPicksMult.uValue.f;
    float fbrokenPickFactor = 0.0f;
    switch (auiLockLevel) {
    case 0:
        fbrokenPickFactor = fSweetSpotEasy.uValue.f;
        break;
    case 1:
        fbrokenPickFactor = fSweetSpotAverage.uValue.f;
        break;
    case 2:
        fbrokenPickFactor = fSweetSpotHard.uValue.f;
        break;
    case 3:
        fbrokenPickFactor = fSweetSpotVeryHard.uValue.f;
        break;
    }
    return fbrokenPickFactor * fsweetSpotSetting + fsweetSpotSkillFactor;
}

}  // namespace GamePlayFormulas

SettingT<GameSettingCollection> fLockpickSkillPartialPickBase("fLockpickSkillPartialPickBase", 1.0f);
SettingT<GameSettingCollection> fLockpickSkillPartialPickMult("fLockpickSkillPartialPickMult", 0.0f);
SettingT<GameSettingCollection> fPartialPickEasy("fPartialPickEasy", 26.0f);
SettingT<GameSettingCollection> fPartialPickAverage("fPartialPickAverage", 26.0f);
SettingT<GameSettingCollection> fPartialPickHard("fPartialPickHard", 26.0f);
SettingT<GameSettingCollection> fPartialPickVeryHard("fPartialPickVeryHard", 26.0f);

namespace GamePlayFormulas {

float GetPartialPickAngle(float afPlayerSkill, unsigned int auiLockLevel) {
    float fpartialPickSetting = fLockpickSkillPartialPickMult.uValue.f * afPlayerSkill + fLockpickSkillPartialPickBase.uValue.f;
    float fpartialPickSkillFactor = 0.0f;
    if (auiLockLevel) {
        switch (auiLockLevel) {
        case 1:
            return fPartialPickAverage.uValue.f * fpartialPickSetting;
        case 2:
            return fPartialPickHard.uValue.f * fpartialPickSetting;
        case 3:
            return fPartialPickVeryHard.uValue.f * fpartialPickSetting;
        default:
            break;
        }
    } else {
        fpartialPickSkillFactor = fPartialPickEasy.uValue.f;
    }
    return fpartialPickSkillFactor * fpartialPickSetting;
}

}  // namespace GamePlayFormulas

SettingT<GameSettingCollection> fLockpickBreakSkillBase("fLockpickBreakSkillBase", 1.0f);
SettingT<GameSettingCollection> fLockpickBreakSkillMult("fLockpickBreakSkillMult", 0.005f);
SettingT<GameSettingCollection> fLockpickBreakApprentice("fLockpickBreakApprentice", 1.0f);
SettingT<GameSettingCollection> fLockpickBreakAdept("fLockpickBreakAdept", 0.75f);
SettingT<GameSettingCollection> fLockpickBreakExpert("fLockpickBreakExpert", 0.5f);
SettingT<GameSettingCollection> fLockpickBreakMaster("fLockpickBreakMaster", 0.25f);

namespace GamePlayFormulas {

float GetPickBreakSeconds(float afPlayerSkill, unsigned int auiLockLevel, float fPerkBonus) {
    float flockBreakSecs = 0.0f;
    switch (auiLockLevel) {
    case 0:
        flockBreakSecs = fLockpickBreakApprentice.uValue.f;
        break;
    case 1:
        flockBreakSecs = fLockpickBreakAdept.uValue.f;
        break;
    case 2:
        flockBreakSecs = fLockpickBreakExpert.uValue.f;
        break;
    case 3:
        flockBreakSecs = fLockpickBreakMaster.uValue.f;
        break;
    }
    return (fLockpickBreakSkillMult.uValue.f * afPlayerSkill + fLockpickBreakSkillBase.uValue.f) * (flockBreakSecs * fPerkBonus);
}

}  // namespace GamePlayFormulas

SettingT<GameSettingCollection> iSkillUsageSneakMinDetection("iSkillUsageSneakMinDetection", -18);
SettingT<GameSettingCollection> iSkillUsageSneakFullDetection("iSkillUsageSneakFullDetection", 100);
SettingT<GameSettingCollection> fSkillUsageSneakPerSecond("fSkillUsageSneakPerSecond", 0.5f);
SettingT<GameSettingCollection> fSkillUsageSneakHidden("fSkillUsageSneakHidden", 2.5f);

namespace GamePlayFormulas {

float GetSneakPerSecondSkillUsage(int aiDetectionLevel) {
    if (aiDetectionLevel != 0 && aiDetectionLevel < iSkillUsageSneakFullDetection.Int() && aiDetectionLevel != -1000)
        return fSkillUsageSneakPerSecond.Float();
    return 0.0f;
}

}  // namespace GamePlayFormulas

SettingT<GameSettingCollection> fSkillUsageRechargeMult("fSkillUsageRechargeMult", 1.0f);

namespace GamePlayFormulas {

float GetRechargeSkillUsage(float afSoulGemAmount) {
    return fSkillUsageRechargeMult.Float() * afSoulGemAmount;
}

}  // namespace GamePlayFormulas

SettingT<GameSettingCollection> fEnchantingSkillFactor("fEnchantingSkillFactor", 3.0f);
SettingT<GameSettingCollection> fEnchantingSkillCostBase("fEnchantingSkillCostBase", 0.005f);
SettingT<GameSettingCollection> fEnchantingSkillCostMult("fEnchantingSkillCostMult", 3.0f);
SettingT<GameSettingCollection> fEnchantingSkillCostScale("fEnchantingSkillCostScale", 0.5f);
SettingT<GameSettingCollection> fEnchantingCostExponent("fEnchantingCostExponent", 1.1f);

namespace GamePlayFormulas {

float CalculateEnchantingCost(float afBaseCost, float afEnchantingSkill) {
    return (1.0f - powf(fEnchantingSkillCostBase.Float() * afEnchantingSkill, fEnchantingSkillCostScale.Float())) * (powf(afBaseCost,
        fEnchantingCostExponent.Float()) * fEnchantingSkillCostMult.Float());
}

}  // namespace GamePlayFormulas

SettingT<GameSettingCollection> fAlchemyIngredientInitMult("fAlchemyIngredientInitMult", 4.0f);
SettingT<GameSettingCollection> fAlchemySkillFactor("fAlchemySkillFactor", 2.0f);

namespace GamePlayFormulas {

float CalculateAlchemyPower(float afAlchemySkill) {
    return fAlchemyIngredientInitMult.Float() * (1.0f + (fAlchemySkillFactor.Float() - 1.0f) * (0.01f * afAlchemySkill));
}

}  // namespace GamePlayFormulas

namespace {

void GetItemHealthParams(float &afHealthBase, float &afHealthRange) {
    if (ExtraHealth::HealthPrefixData[0].pHealthGS && ExtraHealth::HealthPrefixData[5].pHealthGS) {
        *reinterpret_cast<unsigned int *>(&afHealthBase) = ExtraHealth::HealthPrefixData[0].pHealthGS->UInt();
        afHealthRange = ExtraHealth::HealthPrefixData[5].pHealthGS->Float() - ExtraHealth::HealthPrefixData[0].pHealthGS->Float();
    } else {
        afHealthBase = 1.0f;
        afHealthRange = 0.0f;
    }
}

}  // namespace

SettingT<GameSettingCollection> fSmithingWeaponMax("fSmithingWeaponMax", 10.0f);
SettingT<GameSettingCollection> fSmithingArmorMax("fSmithingArmorMax", 10.0f);

namespace GamePlayFormulas {

float CalculateItemHealthArmorBonus(float afItemHealth, const TESObjectARMO *apArmor, const TBO_InstanceData *apData) {
    float fhealthRange;
    float fhealthBase;
    if (ExtraHealth::HealthPrefixData[0].pHealthGS && ExtraHealth::HealthPrefixData[5].pHealthGS) {
        fhealthRange = ExtraHealth::HealthPrefixData[0].pHealthGS->uValue.f;
        fhealthBase = ExtraHealth::HealthPrefixData[5].pHealthGS->uValue.f - fhealthRange;
        if (fhealthBase == 0.0f)
            fhealthBase = 1.0f;
    } else {
        fhealthRange = 1.0f;
        fhealthBase = 1.0f;
    }
    float fbonus = (afItemHealth - fhealthRange) / fhealthBase * (fSmithingArmorMax.uValue.f - 1.0f) + 1.0f;
    const BGSKeyword *result = static_cast<const BGSKeyword *>(BGSDefaultObjectManager::GetDefaultObject(DO_CUIRASS_KEYWORD));
    if (result && apArmor && apArmor->HasKeyword(result, apData))
        fbonus *= 2.0f;
    return BSMAX(fbonus, 0.0f);
}

void SetBarterRef(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahBarterRef) {
    nsCalculateItemValue::hBarterRef = ahBarterRef;
}

void SetBarterSelling(bool abBarterSelling) {
    nsCalculateItemValue::bSellingItem = abBarterSelling;
}

}  // namespace GamePlayFormulas

SettingT<GameSettingCollection> fSprintActionPointsWeightBase("fSprintActionPointsWeightBase", 1.0f);
SettingT<GameSettingCollection> fSprintActionPointsWeightMult("fSprintActionPointsWeightMult", 0.0f);
SettingT<GameSettingCollection> fSprintActionPointsEndBase("fSprintActionPointsEndBase", 1.0f);
SettingT<GameSettingCollection> fSprintActionPointsEndMult("fSprintActionPointsEndMult", 0.0f);

namespace GamePlayFormulas {

float CalcSprintingActionPoints(float afEquippedWeight, float afElapsedTime, float afEndurance) {
    return (fSprintActionPointsWeightMult.Float() * afEquippedWeight + fSprintActionPointsWeightBase.Float()) * afElapsedTime * (fSprintActionPointsEndMult.Float() * afEndurance + fSprintActionPointsEndBase.Float()) * fSprintActionPointsDrainMult.Float();
}

}  // namespace GamePlayFormulas

SettingT<GameSettingCollection> fPickpocketSkillUsesCurve("fPickpocketSkillUsesCurve", 1.0f);

namespace GamePlayFormulas {

float CalcPickpocketSkillUse(float afItemValue) {
    return powf(afItemValue, fPickpocketSkillUsesCurve.Float());
}

}  // namespace GamePlayFormulas

SettingT<GameSettingCollection> fVATSCriticalChargeMult("fVATSCriticalChargeMult", 1.5f);
SettingT<GameSettingCollection> fVATSCriticalChargeBase("fVATSCriticalChargeBase", 5.0f);
SettingT<GameSettingCollection> fVATSCriticalChargeBonusMult("fVATSCriticalChargeBonusMult", 1.0f);
SettingT<GameSettingCollection> fBuildableScrapCountMultBase("fBuildableScrapCountMultBase", 0.5f);
