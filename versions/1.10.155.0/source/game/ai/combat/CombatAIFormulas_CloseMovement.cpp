#include "bscore/bsrandom.h"
#include "bsmain/setting.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combataiformulas.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/tescombatstyle.h"

extern SettingT<GameSettingCollection> fCombatFallbackChanceMax;
extern SettingT<GameSettingCollection> fCombatFallbackChanceMin;
extern SettingT<GameSettingCollection> fCombatFallbackDistanceMax;
extern SettingT<GameSettingCollection> fCombatFallbackDistanceMin;
extern SettingT<GameSettingCollection> fCombatFallbackWaitTimeMax;
extern SettingT<GameSettingCollection> fCombatFallbackWaitTimeMin;
extern SettingT<GameSettingCollection> fCombatCircleChanceMax;
extern SettingT<GameSettingCollection> fCombatCircleChanceMin;
extern SettingT<GameSettingCollection> fCombatCircleDistantChanceMax;
extern SettingT<GameSettingCollection> fCombatCircleDistantChanceMin;
extern SettingT<GameSettingCollection> fCombatFlankingDistractDistanceMax;
extern SettingT<GameSettingCollection> fCombatFlankingDistractDistanceMin;
extern SettingT<GameSettingCollection> fCombatFlankingVarianceMax;
extern SettingT<GameSettingCollection> fCombatFlankingVarianceMin;
extern SettingT<GameSettingCollection> fCombatFlankingStalkTimeMax;
extern SettingT<GameSettingCollection> fCombatFlankingStalkTimeMin;
extern SettingT<GameSettingCollection> fCombatChargingDistanceMax;
extern SettingT<GameSettingCollection> fCombatChargingDistanceMin;
extern SettingT<GameSettingCollection> fCombatBackoffChance;
extern SettingT<GameSettingCollection> fCombatFlankingDistanceMax;
extern SettingT<GameSettingCollection> fCombatFlankingDistanceMin;
namespace BSRandom { float Float(float, float); }
extern SettingT<GameSettingCollection> fCombatChargingRelentDistancePadding;
extern SettingT<GameSettingCollection> fCombatChargingGoCloseIfNotHittingDistance;

float CombatAIFormulas::CalcFallbackChance(Actor *apActor) {
    TESCombatStyle *pcombatStyle = apActor->GetCombatStyle();
    float factor = fCombatFallbackChanceMax.uValue.f;
    float factor_unknown = fCombatFallbackChanceMin.uValue.f;
    float val_from_rax = pcombatStyle->QFallbackMult();
    return Interpolate(val_from_rax, factor_unknown, factor);
}

float CombatAIFormulas::CalcFallbackDistance(Actor *apActor) {
    TESCombatStyle *pcombatStyle = apActor->GetCombatStyle();
    float fdistance = Interpolate(pcombatStyle->QFallbackMult(), fCombatFallbackDistanceMin.uValue.f, fCombatFallbackDistanceMax.uValue.f);
    float xmm = apActor->GetRadius() * 2.0f;
    if (fdistance > xmm)
        xmm = fdistance;
    return xmm;
}

float CombatAIFormulas::CalcFallbackWaitTime(Actor *apActor) {
    TESCombatStyle *pcombatStyle = apActor->GetCombatStyle();
    float factor = fCombatFallbackWaitTimeMax.uValue.f;
    float factor_unknown = fCombatFallbackWaitTimeMin.uValue.f;
    float val_from_rax = pcombatStyle->QFallbackMult();
    return Interpolate(val_from_rax, factor_unknown, factor);
}

float CombatAIFormulas::CalcCircleChance(Actor *apActor) {
    return Interpolate(apActor->GetCombatStyle()->QCircleMult(), fCombatCircleChanceMin.uValue.f, fCombatCircleChanceMax.uValue.f);
}

float CombatAIFormulas::CalcBackoffChance() {
    return fCombatBackoffChance.Float();
}

float CombatAIFormulas::CalcCircleDistantChance(Actor *apActor) {
    return Interpolate(apActor->GetCombatStyle()->QCircleMult(), fCombatCircleDistantChanceMin.uValue.f,
        fCombatCircleDistantChanceMax.uValue.f);
}

float CombatAIFormulas::CalcFlankDistance(Actor *apActor, Actor *apActor2) {
    TESCombatStyle *pCombatStyle = apActor->GetCombatStyle();
    float fInterpolate = Interpolate(pCombatStyle->QCloseRangeData()->fFlankDistanceMult, fCombatFlankingDistanceMin.Float(),
        fCombatFlankingDistanceMax.Float());
    float fInterpolate2 = Interpolate(pCombatStyle->QCloseRangeData()->fFlankVarianceMult, fCombatFlankingVarianceMin.Float(),
        fCombatFlankingVarianceMax.Float());
    return (BSRandom::Float(-fInterpolate2, fInterpolate2) + 1.0f) * fInterpolate;
}

float CombatAIFormulas::CalcDistractDistance(Actor *apActor, Actor *apTarget) {
    TESCombatStyle *pcombatStyle = apActor->GetCombatStyle();
    float fdistance = Interpolate(pcombatStyle->QFlankDistanceMult(), fCombatFlankingDistractDistanceMin.uValue.f,
        fCombatFlankingDistractDistanceMax.uValue.f);
    float fvariance = Interpolate(pcombatStyle->QFlankVarianceMult(), fCombatFlankingVarianceMin.uValue.f,
        fCombatFlankingVarianceMax.uValue.f);
    fdistance *= RandomFloat(-fvariance, fvariance) + 1.0f;
    return apTarget->GetRadius() + fdistance;
}

float CombatAIFormulas::CalcStalkTime(Actor *apActor) {
    return Interpolate(apActor->GetCombatStyle()->QStalkTimeMult(), fCombatFlankingStalkTimeMin.uValue.f,
        fCombatFlankingStalkTimeMax.uValue.f);
}

float CombatAIFormulas::CalcChargeDistance(Actor *apActor, Actor *) {
    return Interpolate(apActor->GetCombatStyle()->QChargeDistanceMult(), fCombatChargingDistanceMin.uValue.f,
        fCombatChargingDistanceMax.uValue.f);
}

float CombatAIFormulas::CalcFlipThrowProbability(Actor *apActor) {
    return apActor->GetCombatStyle()->QCloseRangeData()->fFlipThrowProbability;
}

float CombatAIFormulas::CalcSprintChargeProbability(Actor *apActor) {
    return apActor->GetCombatStyle()->QCloseRangeData()->fSprintChargeProbability;
}

float CombatAIFormulas::CalcSideswipeProbability(Actor *apActor) {
    return apActor->GetCombatStyle()->QCloseRangeData()->fSideswipeProbability;
}

float CombatAIFormulas::CalcDisengageProbability(Actor *apActor) {
    return apActor->GetCombatStyle()->QCloseRangeData()->fDisengageProbability;
}

unsigned int CombatAIFormulas::CalcThrowMaxTargets(Actor *apActor) {
    return apActor->GetCombatStyle()->QCloseRangeData()->iThrowMaxTargets;
}

float CombatAIFormulas::CalcRelentDistance(Actor *apActor, Actor *apTarget) {
    return (apActor->GetWidth() + apTarget->GetWidth()) * 1.4142135f + fCombatChargingRelentDistancePadding.Float();
}

float CombatAIFormulas::CalcGoCloseIfNotHittingDistance(Actor *apActor, Actor *apTarget) {
    return apActor->GetWidth() + apTarget->GetWidth() + fCombatChargingGoCloseIfNotHittingDistance.Float();
}
