#include "bsmain/setting.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combataiformulas.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/tescombatstyle.h"

extern SettingT<GameSettingCollection> fCombatBackoffChance;
extern SettingT<GameSettingCollection> fCombatFlankingDistanceMax;
extern SettingT<GameSettingCollection> fCombatFlankingDistanceMin;
extern SettingT<GameSettingCollection> fCombatFlankingVarianceMax;
extern SettingT<GameSettingCollection> fCombatFlankingVarianceMin;
namespace BSRandom { float Float(float, float); }
extern SettingT<GameSettingCollection> fCombatChargingRelentDistancePadding;
extern SettingT<GameSettingCollection> fCombatChargingGoCloseIfNotHittingDistance;

float CombatAIFormulas::CalcBackoffChance() {
    return fCombatBackoffChance.Float();
}

float CombatAIFormulas::CalcFlankDistance(Actor *apActor, Actor *apActor2) {
    TESCombatStyle *pCombatStyle = apActor->GetCombatStyle();
    float fInterpolate = Interpolate(pCombatStyle->QCloseRangeData()->fFlankDistanceMult, fCombatFlankingDistanceMin.Float(),
        fCombatFlankingDistanceMax.Float());
    float fInterpolate2 = Interpolate(pCombatStyle->QCloseRangeData()->fFlankVarianceMult, fCombatFlankingVarianceMin.Float(),
        fCombatFlankingVarianceMax.Float());
    return (BSRandom::Float(-fInterpolate2, fInterpolate2) + 1.0f) * fInterpolate;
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
