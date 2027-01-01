#pragma once
#include "shared/sharedenums.h"

class ActorValueInfo;
class ActorValueOwner;

class MagicFormulas {
public:
    static float GetMagicEffectCost(float afBaseEffectCost, int aiArea, int aiDuration, float afMagnitude, bool abIsRangeTarget, bool abIsConcentration);
    static float AdjustMagicSpellCost(ActorValueOwner * apActor, float afSpellCost, int aiCasterSkill);
    static float GetEnchantmentCharge(float afSpellCost);
    static float CheckExplosionStrength(int, int, float, int, int);
    static float CalcMagickaReturn(int aiWillpower, int aiStuntedMagicka, float afMaxMagicka);
    static float GetWortcraftChance(int aiAlchemySkill, int aiLuck, int aiIntelligence);
    static float GetWortcraftEffectStrength(float afAlchemyLuckModded);
    static int CalcWortcraftDuration(float afEffectStrength);
    static int CalcWortcraftMagnitude(float afEffectStrength, int aiEffectCost);
    static float CalcConstantEffectEnchantmentDrain(float afSpellCost);
    static float CalcConstantEffectMagnitude(float, float, int);
    static float CalcDiseaseTransferChance(int aiResistance);
    static float CalcAccumulatingModifierEffectRate(const ActorValueInfo & arActorValue, float afMaximum, float afSkillLevel);
    static float CalcActiveEffectMagnitude(float afEffectMagnitude, float afMeasuredValue, float afTaperThreshold, float afTaperWeight, float afTaperCurve);
    static float CalcDualCastingTime(ActorValueOwner *, float);
    static float CalcDualCastingEffectivenessMult(ActorValueOwner *, float);
    static float CalcDualCastCost(ActorValueOwner *, float);
    static SOUL_LEVEL GetActorSoulLevel(unsigned int auiActorLevel, bool abActorIsNPC);
    static unsigned int CalcMaxPlayerRunes();
};
