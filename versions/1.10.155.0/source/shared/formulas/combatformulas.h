#pragma once
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/tesobjectweap.h"

class Actor;
class ActorValueInfo;
class ActorValueOwner;
class BGSAttackData;
class BGSBodyPart;
class BGSEquipIndex;
class BGSExplosion;
class BGSObjectInstance;
class BSTArrayHeapAllocator;
class EquippedWeapon;
class HitData;
class TESAmmo;
class TESCombatStyle;
class TESForm;
class TESObjectREFR;
template <class T, class U> class BSTArray;
template <class T, class U> struct BSTTuple;
template <class T> class BGSObjectInstanceT;
namespace BGSTypedFormValuePair { union SharedVal; }

class CombatFormulas {
public:
    static float ChooseMeleeWeapon(float, int, bool);
    static float ChooseRangedWeapon(float afWeaponDamage);
    static float ChooseExplosiveWeapon(float afExplosionDamage, float afExplosionRadius);
    static float ChooseMeleeMagic(float afSpellCost);
    static float ChooseRangedMagic(float afSpellCost);
    static float ChooseFlee(float afHealthCur, float afHealthMax, int aiConfidence);
    static float GetDamageSkillMultiplier(const ActorValueOwner * apActor, float afSkillValue);
    static float CalcWeaponDamage(TESForm * apActorForm, TESForm * apWeapon, const BGSObjectInstanceT<TESObjectWEAP> & afCondition, const TESAmmo * afDamageMultiplier);
    static float CalcWeaponDamage(const TESForm * apActorForm, const TESObjectWEAP::InstanceData * apWeapon, const TESAmmo * apAmmo, float afCondition, float afDamageMultiplier);
    static float CalcWeaponDamage(const TESForm * apActorForm, const TESObjectWEAP::InstanceData * apWeapon, float afCondition, float afDamageMultiplier);
    static float CalcWeaponDamagePerSecond(TESForm * apActorForm, TESForm * apTargetForm, const BGSObjectInstanceT<TESObjectWEAP> & arWeapon, const TESAmmo * apAmmo);
    static float CalcWeaponAttacksPerSecond(TESForm * apActorForm, const BGSObjectInstanceT<TESObjectWEAP> & arWeapon);
    static float CalcWeaponAccuracy(const BGSObjectInstanceT<TESObjectWEAP> & arWeapon, Actor * apActor);
    static float CalcCombatWeaponDPS(TESForm * apActorForm, TESForm * apTargetForm, const BGSObjectInstanceT<TESObjectWEAP> & arWeapon, const TESAmmo * apAmmo, TESCombatStyle * apCombatStyle);
    static float CalcWeaponAnimationSpeed(const Actor * apActor, const BGSObjectInstanceT<TESObjectWEAP> & arWeapon, BGSEquipIndex aEquipIndex);
    static float CalcResistedPercentage(const ActorValueInfo & arResistance, float afDamage, float afResistancePoints);
    static float CalcBashDamage(ActorValueOwner * apActor, const BGSObjectInstance & arItem);
    static float CalcBashSkillUse(float afDamage, bool abWithShield);
    static float CalcArmorSkillFactor(const ActorValueOwner * apActor, float afArmorSkill);
    static float CalcBlock(float afRating, float afBlockSkill, float afShieldPerks, bool abUsingWeapon, bool abUsingHands, bool abIncomingPowerAttack);
    static float CalcRepairCost(int, int, int);
    static float CalcWeaponReach(float afReachMultiplier);
    static STAGGER_MAGNITUDE CalcAttackStagger(ActorValueOwner * apAttacker, ActorValueOwner * apTarget, const BGSObjectInstance & arItem);
    static STAGGER_MAGNITUDE CalcExplosionStagger(ActorValueOwner * apTarget, BGSExplosion * apExplosion, float afPower);
    static STAGGER_MAGNITUDE CalcStagger(ActorValueOwner * apAttacker, ActorValueOwner * apTarget, int aiStaggerMagnitude);
    static float CalcAttackActionPointsDrain(ActorValueOwner * apActor, BGSAttackData * apAttackData, const BGSObjectInstanceT<TESObjectWEAP> & arWeapon);
    static float CalcBlockActionPointsDrain(const HitData & arHitData);
    static bool CheckKnockdown(ActorValueOwner * apActor, int aiDamage);
    static float GetKnockbackSpeed(ActorValueOwner *, int);
    static float GetRandomBetween(float afMin, float afMax);
    static float GetArrowGravity(float, float, int);
    static float CalcArrowPower(float afButtonHeldSecs, float afWeaponSpeedMult);
    static float GetArrowPowerSpeedMult(float afProjectilePower);
    static float GetArrowWeaponSpeedMult(float afWeaponSpeed);
    static float GetDeathForce(float afDamage, bool abRanged);
    static float GetInitialTargetValue(float afTargetBaseHealth, float afTargetCurrentHealth, float afActorBaseHealth, float afTargetModfiedDamage, float afDistance);
    static float GetCriticalChance(Actor * apActor);
    static void CheckDismemberOrExplode(Actor * apAttacker, const BGSObjectInstanceT<TESObjectWEAP> & arWeapon, int aiExplodeChance, int aiDismemberBonus, int aiExplodeBonus, bool abExplodeChanceAbsolute, float afDismemberExplodeChanceMult, bool & abDismember, bool & abExplode);
    static float CalcExplosionPower(float afExplosionInnerRadius, float afExplosionOuterRadius, float afDistance);
    static float CalcExplosionPowerDistance(float afExplosionInnerRadius, float afExplosionOuterRadius, float afPower);
    static float CalcExplosionDamageDistance(float afExplosionInnerRadius, float afExplosionOuterRadius, float afBaseExplosionDamage, float afActualDamage);
    static float GetGrenadeBounceTime(ActorValueOwner *);
    static float GetBaseChanceToHitFromSize(float afScreenPercentage);
    static bool GetVATSKillCamera(unsigned short aiPlayerLevel, unsigned short aiTargetLevel);
    static int GetScreenSplatterCount(float fDamage);
    static float CalcTargetedLimbDamage(Actor & arTarget, const BGSBodyPart & arBodyPart, float afPhysicalDamage, BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> * apDamageTypes);
    static float GetVATSChanceToHit(TESObjectREFR & arTarget, BGSObjectInstanceT<TESObjectWEAP> aWeapon, const BGSBodyPart * apTargetedLimb, float afPartPercentVisible);
    static float CalculateActorAccuracyMult(const Actor & arActor);
    static float CalculateActorAimStability(const Actor & arActor);
    static float CalculateAimModelWobble(Actor & arActor);
    static float CalculateAimCrippleWobble(const Actor & arActor);
    static unsigned int GetNumCrippledForCondition(const Actor & arActor, const ActorValueInfo & arActorValue);
    static bool IsConditionCrippled(const Actor & arActor, const ActorValueInfo & arActorValue);
    static unsigned int GetNumCrippledAttackConditions(const Actor & arActor);
    static float CalcWeaponPower(const EquippedWeapon & arEquippedWeapon, const Actor & arFiringActor, bool abPreviousPower);
    static void CalcWeaponRanges(Actor * apActor, const BGSObjectInstanceT<TESObjectWEAP> & arWeapon, float & arfMinRange, float & arfMaxRange);
    static float CalcWeaponRangeDamageMult(Actor * apShooter, const BGSObjectInstanceT<TESObjectWEAP> & arWeapon, float afDistance);
    static float CalcScopeSteadyActionPointDrain(Actor & arActor, float afDeltaSec);
    static float GetWeaponDisplayDamage(const BGSObjectInstanceT<TESObjectWEAP> & arWeapon, const TESAmmo * apAmmo, float aCondition);
    static float GetWeaponDisplayRange(const BGSObjectInstanceT<TESObjectWEAP> & arWeapon);
    static float GetWeaponDisplayRateOfFire(const TESObjectWEAP & arWeapon, const TESObjectWEAP::InstanceData * apInstanceData);
    static float GetWeaponDisplayAccuracy(const BGSObjectInstanceT<TESObjectWEAP> & arWeapon, Actor * apActor);
};
