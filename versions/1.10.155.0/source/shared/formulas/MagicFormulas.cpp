#include <float.h>
#include <math.h>
#include "bsmain/setting.h"
#include "game/ai/playercharacter.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorvalueowner.h"
#include "shared/formulas/magicformulas.h"
#include "shared/misc/xgamesetting.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsentrypoint.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"

extern SettingT<GameSettingCollection> fMagicExplosionAgilityMult;
extern SettingT<GameSettingCollection> fMagicExplosionPowerBase;
extern SettingT<GameSettingCollection> fMagicExplosionPowerMult;
extern SettingT<GameSettingCollection> fWortcraftStrCostDenom;
extern SettingT<GameSettingCollection> iMaxPlayerRunes;
extern SettingT<GameSettingCollection> fMagicEnchantmentChargeMult;
extern SettingT<GameSettingCollection> fMagicEnchantmentChargeBase;
extern SettingT<GameSettingCollection> fMagickaReturnMult;
extern SettingT<GameSettingCollection> fMagickaReturnBase;
extern SettingT<GameSettingCollection> fWortcraftChanceIntDenom;
extern SettingT<GameSettingCollection> fWortcraftChanceLuckDenom;
extern SettingT<GameSettingCollection> fWortAlchmult;
extern SettingT<GameSettingCollection> fWortStrMult;
extern SettingT<GameSettingCollection> fMagicEnchantmentDrainMult;
extern SettingT<GameSettingCollection> fMagicEnchantmentDrainBase;
extern SettingT<GameSettingCollection> fMagicCEEnchantMagOffset;
extern SettingT<GameSettingCollection> fMagicDiseaseTransferMult;
extern SettingT<GameSettingCollection> fMagicDiseaseTransferBase;
extern SettingT<GameSettingCollection> fMagicDualCastingTimeMult;
extern SettingT<GameSettingCollection> fMagicDualCastingTimeBase;
extern SettingT<GameSettingCollection> fMagicDualCastingEffectivenessMult;
extern SettingT<GameSettingCollection> fMagicDualCastingEffectivenessBase;
extern SettingT<GameSettingCollection> fMagicDualCastingCostMult;
extern SettingT<GameSettingCollection> fMagicDualCastingCostBase;
extern SettingT<GameSettingCollection> iGrandSoulActorLevel;
extern SettingT<GameSettingCollection> iGreaterSoulActorLevel;
extern SettingT<GameSettingCollection> iCommonSoulActorLevel;
extern SettingT<GameSettingCollection> iLesserSoulActorLevel;

SettingT<GameSettingCollection> fMagicUnitsPerFoot("fMagicUnitsPerFoot", 22.0f);
SettingT<GameSettingCollection> fMagicAreaBaseCostMult("fMagicAreaBaseCostMult", 0.15f);
SettingT<GameSettingCollection> fMagicDurMagBaseCostMult("fMagicDurMagBaseCostMult", 0.1f);
SettingT<GameSettingCollection> fMagicRangeTargetCostMult("fMagicRangeTargetCostMult", 1.5f);
SettingT<GameSettingCollection> fMagicCasterSkillCostBase("fMagicCasterSkillCostBase", 0.005f);
SettingT<GameSettingCollection> fMagicCasterSkillCostMult("fMagicCasterSkillCostMult", 1.0f);
SettingT<GameSettingCollection> fMagicCasterPCSkillCostBase("fMagicCasterPCSkillCostBase", 0.005f);
SettingT<GameSettingCollection> fMagicCasterPCSkillCostMult("fMagicCasterPCSkillCostMult", 1.0f);
SettingT<GameSettingCollection> fMagicEnchantmentChargeBase("fMagicEnchantmentChargeBase", 0.0f);
SettingT<GameSettingCollection> fMagicEnchantmentChargeMult("fMagicEnchantmentChargeMult", 1.0f);
SettingT<GameSettingCollection> fMagicEnchantmentDrainBase("fMagicEnchantmentDrainBase", 0.0f);
SettingT<GameSettingCollection> fMagicEnchantmentDrainMult("fMagicEnchantmentDrainMult", 0.25f);
SettingT<GameSettingCollection> fMagicResistActorSkillBase("fMagicResistActorSkillBase", 0.0f);
SettingT<GameSettingCollection> fMagicResistActorSkillMult("fMagicResistActorSkillMult", -0.0025f);
SettingT<GameSettingCollection> fMagicResistTargetWillpowerBase("fMagicResistTargetWillpowerBase", 0.0f);
SettingT<GameSettingCollection> fMagicResistTargetWillpowerMult("fMagicResistTargetWillpowerMult", 0.005f);
SettingT<GameSettingCollection> fMagicDefaultTouchDistance("fMagicDefaultTouchDistance", 256.0f);
SettingT<GameSettingCollection> fMagicAbsorbDistanceReachMult("fMagicAbsorbDistanceReachMult", 3.0f);
SettingT<GameSettingCollection> fMagicBoltSegmentLength("fMagicBoltSegmentLength", 300.0f);
SettingT<GameSettingCollection> fMagicBoltDuration("fMagicBoltDuration", 1.5f);
SettingT<GameSettingCollection> fMagicProjectileMaxDistance("fMagicProjectileMaxDistance", 10000.0f);
SettingT<GameSettingCollection> fMagicExplosionPowerMin("fMagicExplosionPowerMin", 0.0f);
SettingT<GameSettingCollection> fMagicExplosionPowerMax("fMagicExplosionPowerMax", 100.0f);
SettingT<GameSettingCollection> fMagicExplosionPowerBase("fMagicExplosionPowerBase", 100.0f);
SettingT<GameSettingCollection> fMagicExplosionPowerMult("fMagicExplosionPowerMult", 0.4f);
SettingT<GameSettingCollection> fMagicExplosionAgilityMult("fMagicExplosionAgilityMult", 0.0f);
SettingT<GameSettingCollection> fMagicExplosionIncorporealMult("fMagicExplosionIncorporealMult", 600.0f);
SettingT<GameSettingCollection> fMagicExplosionIncorporealTime("fMagicExplosionIncorporealTime", 1.25f);
SettingT<GameSettingCollection> fMagicChainExplosionEffectivenessDelta("fMagicChainExplosionEffectivenessDelta", 0.35f);
SettingT<GameSettingCollection> fMagicExplosionClutterMult("fMagicExplosionClutterMult", 6.5f);
SettingT<GameSettingCollection> fMagicAreaScale("fMagicAreaScale", 1.75f);
SettingT<GameSettingCollection> fMagicAreaScaleMax("fMagicAreaScaleMax", 100.0f);
SettingT<GameSettingCollection> fMagicAreaScaleMin("fMagicAreaScaleMin", 2.5f);
SettingT<GameSettingCollection> fMagicCloudSpeedBase("fMagicCloudSpeedBase", 750.0f);
SettingT<GameSettingCollection> fMagicCloudLifeScale("fMagicCloudLifeScale", 0.5f);
SettingT<GameSettingCollection> fMagicCloudSpeedScale("fMagicCloudSpeedScale", 0.75f);
SettingT<GameSettingCollection> fMagicCloudSizeScale("fMagicCloudSizeScale", 2.0f);
SettingT<GameSettingCollection> fMagicCloudSlowdownRate("fMagicCloudSlowdownRate", 0.2f);
SettingT<GameSettingCollection> fMagicCloudFindTargetTime("fMagicCloudFindTargetTime", 0.25f);
SettingT<GameSettingCollection> fMagicCloudDurationMin("fMagicCloudDurationMin", 5.0f);
SettingT<GameSettingCollection> fMagicCloudAreaMin("fMagicCloudAreaMin", 1.0f);
SettingT<GameSettingCollection> fMagickaReturnBase("fMagickaReturnBase", 0.75f);
SettingT<GameSettingCollection> fMagickaReturnMult("fMagickaReturnMult", 0.02f);
SettingT<GameSettingCollection> fWortcraftChanceIntDenom("fWortcraftChanceIntDenom", 5.0f);
SettingT<GameSettingCollection> fWortcraftChanceLuckDenom("fWortcraftChanceLuckDenom", 10.0f);
SettingT<GameSettingCollection> fWortcraftStrChanceDenom("fWortcraftStrChanceDenom", 4.0f);
SettingT<GameSettingCollection> fWortcraftStrCostDenom("fWortcraftStrCostDenom", 10.0f);
SettingT<GameSettingCollection> fWortAlchmult("fWortalchmult", 1.0f);
SettingT<GameSettingCollection> fWortStrMult("fWortStrMult", 0.2f);
SettingT<GameSettingCollection> fWortFailSkillUseMagnitude("fWortFailSkillUseMagnitude", 1.0f);
SettingT<GameSettingCollection> fSpellmakingGoldMult("fSpellmakingGoldMult", 1.0f);
SettingT<GameSettingCollection> fEnchantmentGoldMult("fEnchantmentGoldMult", 1.0f);
SettingT<GameSettingCollection> fAlchemyGoldMult("fAlchemyGoldMult", 1.0f);
SettingT<GameSettingCollection> fItemPointsMult("fItemPointsMult", 1.0f);
SettingT<GameSettingCollection> fMagicPlayerMinimumInvisibility("fMagicPlayerMinimumInvisibility", 0.1f);
SettingT<GameSettingCollection> iMagicLightMaxCount("iMagicLightMaxCount", 4);
SettingT<GameSettingCollection> fMagicLightForwardOffset("fMagicLightForwardOffset", 22.0f);
SettingT<GameSettingCollection> fMagicLightHeightOffset("fMagicLightHeightOffset", 10.0f);
SettingT<GameSettingCollection> fMagicLightSideOffset("fMagicLightSideOffset", 0.0f);
SettingT<GameSettingCollection> fMagicLightRadiusBase("fMagicLightRadiusBase", 0.0f);
SettingT<GameSettingCollection> fMagicTelekinesisMoveBase("fMagicTelekinesisMoveBase", 50.0f);
SettingT<GameSettingCollection> fMagicTelekinesisMoveAccelerate("fMagicTelekinesisMoveAccelerate", 400.0f);
SettingT<GameSettingCollection> fMagicTelekinesisMoveMax("fMagicTelekinesisMoveMax", 1000.0f);
SettingT<GameSettingCollection> fMagicTelekinesisDistanceMin("fMagicTelekinesisDistanceMin", 48.0f);
SettingT<GameSettingCollection> fMagicTelekinesisThrow("fMagicTelekinesisThrow", 1000.0f);
SettingT<GameSettingCollection> fMagicTelekinesisSpringDamping("fMagicTelekinesisSpringDamping", 0.5f);
SettingT<GameSettingCollection> fMagicTelekinesisSpringElasticity("fMagicTelekinesisSpringElasticity", 0.075f);
SettingT<GameSettingCollection> fMagicTelekinesisObjectDamping("fMagicTelekinesisObjectDamping", 0.95f);
SettingT<GameSettingCollection> fMagicTelekinesisMaxForce("fMagicTelekinesisMaxForce", 1000.0f);
SettingT<GameSettingCollection> fMagicTelekinesisComplexSpringDamping("fMagicTelekinesisComplexSpringDamping", 0.9f);
SettingT<GameSettingCollection> fMagicTelekinesisComplexSpringElasticity("fMagicTelekinesisComplexSpringElasticity", 0.1f);
SettingT<GameSettingCollection> fMagicTelekinesisComplexObjectDamping("fMagicTelekinesisComplexObjectDamping", 0.7f);
SettingT<GameSettingCollection> fMagicTelekinesisComplexMaxForce("fMagicTelekinesisComplexMaxForce", 1000.0f);
SettingT<GameSettingCollection> fMagicTelekinesisLiftPowerMult("fMagicTelekinesisLiftPowerMult", 0.5f);
SettingT<GameSettingCollection> fMagicTelekinesiDistanceMult("fMagicTelekinesiDistanceMult", 1.0f);
SettingT<GameSettingCollection> fMagicTelekinesisThrowMax("fMagicTelekinesisThrowMax", 30.0f);
SettingT<GameSettingCollection> fMagicTelekinesisThrowAccelerate("fMagicTelekinesisThrowAccelerate", 10.0f);
SettingT<GameSettingCollection> fMagicTelekinesisDualCastThrowMult("fMagicTelekinesisDualCastThrowMult", 2.0f);
SettingT<GameSettingCollection> fMagicTelekinesisBaseDistance("fMagicTelekinesisBaseDistance", 15.0f);
SettingT<GameSettingCollection> fMagicTelekinesisDamageMult("fMagicTelekinesisDamageMult", 1.0f);
SettingT<GameSettingCollection> fMagicTelekinesisDualCastDamageMult("fMagicTelekinesisDualCastDamageMult", 2.0f);
SettingT<GameSettingCollection> fMagicTelekinesisDamageBase("fMagicTelekinesisDamageBase", 5.0f);
SettingT<GameSettingCollection> sMagicTelekinesisNoRecast("sMagicTelekinesisNoRecast", "You're already holding something.");
SettingT<GameSettingCollection> sMagicSlowTimeNoRecast("sMagicSlowTimeNoRecast", "Time is already slowed.");
SettingT<GameSettingCollection> fMagicNightEyeAmbient("fMagicNightEyeAmbient", 0.75f);
SettingT<GameSettingCollection> fMagicDispelMagnitudeMult("fMagicDispelMagnitudeMult", 5.0f);
SettingT<GameSettingCollection> fMagicCEEnchantMagOffset("fMagicCEEnchantMagOffset", 5.0f);
SettingT<GameSettingCollection> fMagicDiseaseTransferBase("fMagicDiseaseTransferBase", 0.0f);
SettingT<GameSettingCollection> fMagicDiseaseTransferMult("fMagicDiseaseTransferMult", 1.0f);
SettingT<GameSettingCollection> fMagicTrackingLimit("fMagicTrackingLimit", 3.0f);
SettingT<GameSettingCollection> fMagicTrackingLimitComplex("fMagicTrackingLimitComplex", 1.0f);
SettingT<GameSettingCollection> fMagicTrackingMultBall("fMagicTrackingMultBall", 1.0f);
SettingT<GameSettingCollection> fMagicTrackingMultBolt("fMagicTrackingMultBolt", 0.5f);
SettingT<GameSettingCollection> fMagicTrackingMultFog("fMagicTrackingMultFog", 1.0f);
SettingT<GameSettingCollection> fShockBoltsLength("fShockBoltsLength", 1024.0f);
SettingT<GameSettingCollection> fShockBoltsRadius("fShockBoltsRadius", 48.0f);
SettingT<GameSettingCollection> fShockBoltsRadiusStrength("fShockBoltsRadiusStrength", 3.0f);
SettingT<GameSettingCollection> fShockBoltSmallWidth("fShockBoltSmallWidth", 3.0f);
SettingT<GameSettingCollection> fShockBoltGrowWidth("fShockBoltGrowWidth", 1.0f);
SettingT<GameSettingCollection> iShockNumBolts("iShockNumBolts", 8);
SettingT<GameSettingCollection> fShockCastVOffset("fShockCastVOffset", -5.0f);
SettingT<GameSettingCollection> fShockCoreColorR("fShockCoreColorR", 1.0f);
SettingT<GameSettingCollection> fShockCoreColorG("fShockCoreColorG", 1.0f);
SettingT<GameSettingCollection> fShockCoreColorB("fShockCoreColorB", 1.0f);
SettingT<GameSettingCollection> fShockGlowColorR("fShockGlowColorR", 0.0f);
SettingT<GameSettingCollection> fShockGlowColorG("fShockGlowColorG", 0.6f);
SettingT<GameSettingCollection> fShockGlowColorB("fShockGlowColorB", 1.0f);
SettingT<GameSettingCollection> iShockSegmentsPerBolt("iShockSegmentsPerBolt", 25);
SettingT<GameSettingCollection> fShockSegmentLength("fShockSegmentLength", 32.0f);
SettingT<GameSettingCollection> fShockSegmentVariance("fShockSegmentVariance", 20.0f);
SettingT<GameSettingCollection> iShockSubSegments("iShockSubSegments", 1);
SettingT<GameSettingCollection> fShockSubSegmentVariance("fShockSubSegmentVariance", 0.0f);
SettingT<GameSettingCollection> iShockBranchNumBolts("iShockBranchNumBolts", 3);
SettingT<GameSettingCollection> fShockBranchBoltsRadius("fShockBranchBoltsRadius", 24.0f);
SettingT<GameSettingCollection> fShockBranchBoltsRadiusStrength("fShockBranchBoltsRadiusStrength", 3.0f);
SettingT<GameSettingCollection> iShockBranchSegmentsPerBolt("iShockBranchSegmentsPerBolt", 50);
SettingT<GameSettingCollection> fShockBranchSegmentLength("fShockBranchSegmentLength", 32.0f);
SettingT<GameSettingCollection> fShockBranchSegmentVariance("fShockBranchSegmentVariance", 20.0f);
SettingT<GameSettingCollection> fShockBranchSubSegmentVariance("fSubSegmentVariance", 0.0f);
SettingT<GameSettingCollection> fShockBranchLifetime("fShockBranchLifetime", 1.0f);
SettingT<GameSettingCollection> iShockDebug("iShockDebug", 0);
SettingT<GameSettingCollection> fMagicAbsorbVisualTimer("fMagicAbsorbVisualTimer", 4.0f);
SettingT<GameSettingCollection> fMagicCostScale("fMagicCostScale", 1.1f);
SettingT<GameSettingCollection> fMagicSkillCostScale("fMagicSkillCostScale", 0.5f);
SettingT<GameSettingCollection> fMagicPCSkillCostScale("fMagicPCSkillCostScale", 0.5f);
SettingT<GameSettingCollection> fScrollCostMult("fScrollCostMult", 0.5f);
SettingT<GameSettingCollection> iMaxSummonedCreatures("iMaxSummonedCreatures", 1);
SettingT<GameSettingCollection> fMagicSummonMaxAppearTime("fMagicSummonMaxAppearTime", 4.0f);
SettingT<GameSettingCollection> fSummonedCreatureSearchRadius("fSummonedCreatureSearchRadius", 512.0f);
SettingT<GameSettingCollection> fReflectedAbsorbChanceReduction("fReflectedAbsorbChanceReduction", 0.5f);
SettingT<GameSettingCollection> fActiveEffectConditionUpdateInterval("fActiveEffectConditionUpdateInterval", 1.0f);
SettingT<GameSettingCollection> fConcussionTimer("fConcussionTimer", 15.0f);
SettingT<GameSettingCollection> fMagicVACPartTargetedMult("fMagicVACPartTargetedMult", 0.1f);
SettingT<GameSettingCollection> fMagicVACNoPartTargetedMult("fMagicVACNoPartTargetedMult", 0.1f);
SettingT<GameSettingCollection> fAddictionUsageMonitorThreshold("fAddictionUsageMonitorThreshold", 25.0f);
SettingT<GameSettingCollection> fShoutTime1("fShoutTime1", 0.2f);
SettingT<GameSettingCollection> fShoutTime2("fShoutTime2", 0.9f);
SettingT<GameSettingCollection> fShoutTimeout("fShoutTimeout", 8.0f);
SettingT<GameSettingCollection> fMagicBarrierSpacing("fMagicBarrierSpacing", 25.0f);
SettingT<GameSettingCollection> fMagicBarrierHeight("fMagicBarrierHeight", 500.0f);
SettingT<GameSettingCollection> fMagicBarrierDepth("fMagicBarrierDepth", 30.0f);
SettingT<GameSettingCollection> fMagicPostDrawCastDelay("fMagicPostDrawCastDelay", 1.5f);
SettingT<GameSettingCollection> fModelReferenceEffectMaxWaitTime("fModelReferenceEffectMaxWaitTime", 3.0f);
SettingT<GameSettingCollection> fHazardMaxWaitTime("fHazardMaxWaitTime", 3.0f);
SettingT<GameSettingCollection> fHazardSpacingMult("fHazardSpacingMult", 0.8f);
SettingT<GameSettingCollection> fSummonDistanceCheckThreshold("fSummonDistanceCheckThreshold", 750.0f);
SettingT<GameSettingCollection> iLesserSoulActorLevel("iLesserSoulActorLevel", 2);
SettingT<GameSettingCollection> iCommonSoulActorLevel("iCommonSoulActorLevel", 8);
SettingT<GameSettingCollection> iGreaterSoulActorLevel("iGreaterSoulActorLevel", 14);
SettingT<GameSettingCollection> iGrandSoulActorLevel("iGrandSoulActorLevel", 19);
SettingT<GameSettingCollection> iMagicGuideWaypoints("iMagicGuideWaypoints", 10);
SettingT<GameSettingCollection> fMagicGuideSpacing("fMagicGuideSpacing", 500.0f);

SettingT<GameSettingCollection> sMagicGuideNoMarker("sMagicGuideNoMarker",
    "You must have an active quest or have placed a marker on the map.");

SettingT<GameSettingCollection> sMagicGuideNoPath("sMagicGuideNoPath",
    "There's no way to get to the nearest active quest location or map marker.");

SettingT<GameSettingCollection> fVANSButtonHeldThreshold("fVANSButtonHeldThreshold", 0.25f);
BGSDefaultObject VANSpellObject("VANSpellObject", 25, "Spell used for the VANS perk effect. Should be Concentration on Self.");
SettingT<GameSettingCollection> fWardAngleForExplosions("fWardAngleForExplosions", 90.0f);
SettingT<GameSettingCollection> fMagicLesserPowerCooldownTimer("fMagicLesserPowerCooldownTimer", 3.0f);
SettingT<GameSettingCollection> fMagicConcentrationNotCasterMaintainedTimer("fMagicConcentrationNotCasterMaintainedTimer", 1.0f);

float MagicFormulas::GetEnchantmentCharge(float afSpellCost) {
    return fMagicEnchantmentChargeMult.Float() * afSpellCost + fMagicEnchantmentChargeBase.Float();
}

float MagicFormulas::CheckExplosionStrength(int aiCost, int aiArea, float afDistance, int aiAgility, int) {
    float fblastPower = 1.0f;
    if (aiArea > 0) {
        float fdistanceRatio = aiArea;
        float ratio = afDistance / fdistanceRatio;
        fblastPower -= ratio * ratio;
    }
    float fValue = fMagicExplosionPowerMult.uValue.f * fblastPower * aiCost;
    fValue += fMagicExplosionPowerBase.uValue.f;
    fValue -= aiAgility * fMagicExplosionAgilityMult.uValue.f;
    return fValue;
}

float MagicFormulas::CalcMagickaReturn(int aiWillpower, int aiStuntedMagicka, float afMaxMagicka) {
    if (aiStuntedMagicka > 0)
        return 0.0f;
    return (static_cast<float>(aiWillpower) * fMagickaReturnMult.Float() + fMagickaReturnBase.Float()) * (afMaxMagicka * 0.01f);
}

float MagicFormulas::GetWortcraftChance(int aiAlchemySkill, int aiLuck, int aiIntelligence) {
    return static_cast<float>(aiIntelligence) * fWortcraftChanceIntDenom.Float() + static_cast<float>(aiAlchemySkill) + static_cast<float>(aiLuck) * fWortcraftChanceLuckDenom.Float();
}

float MagicFormulas::GetWortcraftEffectStrength(float afAlchemyLuckModded) {
    return fWortAlchmult.Float() * afAlchemyLuckModded * fWortStrMult.Float();
}

int MagicFormulas::CalcWortcraftDuration(float afEffectStrength) {
    return static_cast<int>(afEffectStrength);
}

int MagicFormulas::CalcWortcraftMagnitude(float afEffectStrength, int aiEffectCost) {
    float fcostDenom = fWortcraftStrCostDenom.uValue.f;
    float scale = fcostDenom > 0.0f ? fcostDenom : 1.0f;
    float divisor = aiEffectCost / scale;
    return static_cast<int>(afEffectStrength / (divisor != 0.0f ? divisor : 1.0f));
}

float MagicFormulas::CalcConstantEffectEnchantmentDrain(float afSpellCost) {
    return fMagicEnchantmentDrainMult.Float() * afSpellCost + fMagicEnchantmentDrainBase.Float();
}

float MagicFormulas::CalcConstantEffectMagnitude(float afValue, float afValue2, int aiValue) {
    if (afValue * afValue2 + fMagicCEEnchantMagOffset.Float() + 0.5f - static_cast<float>(static_cast<int>(afValue * afValue2 + fMagicCEEnchantMagOffset.Float() + 0.5f)) < 0.0f)
        return static_cast<float>(static_cast<int>(afValue * afValue2 + fMagicCEEnchantMagOffset.Float() + 0.5f)) - 1.0f;
    return static_cast<float>(static_cast<int>(afValue * afValue2 + fMagicCEEnchantMagOffset.Float() + 0.5f));
}

float MagicFormulas::CalcDiseaseTransferChance(int aiResistance) {
    return static_cast<float>(100 - (aiResistance < 100 ? aiResistance :
        100)) * fMagicDiseaseTransferMult.Float() + fMagicDiseaseTransferBase.Float();
}

float MagicFormulas::CalcActiveEffectMagnitude(float afEffectMagnitude, float afMeasuredValue, float afTaperThreshold,
    float afTaperWeight, float afTaperCurve) {
    if (!(afMeasuredValue >= 0.0f))
        afMeasuredValue = 0.0f;
    if (!(afMeasuredValue >= afTaperThreshold)) {
        if (afMeasuredValue > 0.0f && !(afTaperCurve >= 0.0f))
            return afEffectMagnitude > 0.0f ? FLT_MAX : -FLT_MAX;
        afEffectMagnitude *= powf(afMeasuredValue / afTaperThreshold, afTaperCurve) * afTaperWeight;
    }
    return afEffectMagnitude;
}

SettingT<GameSettingCollection> fMagicAccumulatingModifierEffectHoldDuration("fMagicAccumulatingModifierEffectHoldDuration", 0.5f);
SettingT<GameSettingCollection> fMagicDefaultAccumulatingModifierEffectRate("fMagicDefaultAccumulatingModifierEffectRate", 1.0f);
SettingT<GameSettingCollection> fMagicWardPowerMaxBase("fMagicWardPowerMaxBase", 0.5f);
SettingT<GameSettingCollection> fMagicWardPowerMaxMult("fMagicWardPowerMaxMult", 0.0f);
SettingT<GameSettingCollection> fMagicDualCastingTimeBase("fMagicDualCastingTimeBase", 0.0f);
SettingT<GameSettingCollection> fMagicDualCastingTimeMult("fMagicDualCastingTimeMult", 1.5f);

float MagicFormulas::CalcDualCastingTime(ActorValueOwner *apActorValueOwner, float afValue) {
    return fMagicDualCastingTimeMult.Float() * afValue + fMagicDualCastingTimeBase.Float();
}

SettingT<GameSettingCollection> fMagicDualCastingEffectivenessBase("fMagicDualCastingEffectivenessBase", 2.0f);
SettingT<GameSettingCollection> fMagicDualCastingEffectivenessMult("fMagicDualCastingEffectivenessMult", 0.0f);

float MagicFormulas::CalcDualCastingEffectivenessMult(ActorValueOwner *apActorValueOwner, float afValue) {
    return fMagicDualCastingEffectivenessMult.Float() * afValue + fMagicDualCastingEffectivenessBase.Float();
}

SettingT<GameSettingCollection> fMagicDualCastingCostBase("fMagicDualCastingCostBase", 0.0f);
SettingT<GameSettingCollection> fMagicDualCastingCostMult("fMagicDualCastingCostMult", 1.5f);

float MagicFormulas::CalcDualCastCost(ActorValueOwner *apActorValueOwner, float afValue) {
    return fMagicDualCastingCostMult.Float() * afValue + fMagicDualCastingCostBase.Float();
}

SOUL_LEVEL MagicFormulas::GetActorSoulLevel(unsigned int auiActorLevel, bool abActorIsNPC) {
    if (!abActorIsNPC && auiActorLevel < iGrandSoulActorLevel.Int()) {
        if (auiActorLevel >= iGreaterSoulActorLevel.Int())
            return SOUL_GREATER;
        if (auiActorLevel >= iCommonSoulActorLevel.Int())
            return SOUL_COMMON;
        return auiActorLevel < iLesserSoulActorLevel.Int() ? SOUL_PETTY : SOUL_LESSER;
    }
    return SOUL_GRAND;
}

SettingT<GameSettingCollection> iMaxPlayerRunes("iMaxPlayerRunes", 6);

unsigned int MagicFormulas::CalcMaxPlayerRunes() {
    int outputValue;
    int iValue = iMaxPlayerRunes.uValue.i;
    PlayerCharacter *pPlayerCharacter = pPlayer;
    outputValue = iValue;
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MODIFY_MAX_PLACEABLE_MINES, pPlayerCharacter, &outputValue);
    return static_cast<unsigned int>(outputValue);
}
