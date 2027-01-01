#include "bsmain/setting.h"
#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataiformulas.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatstate.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/tescombatstyle.h"

extern SettingT<GameSettingCollection> fCombatCoverBlindFireChanceBonusLastAttackedTime;
extern SettingT<GameSettingCollection> fCombatCoverBlindFireChanceBonusMult;
extern SettingT<GameSettingCollection> fCombatCoverBlindFireChanceMax;
extern SettingT<GameSettingCollection> fCombatCoverBlindFireChanceMid;
extern SettingT<GameSettingCollection> fCombatCoverBlindFireChanceMin;
extern SettingT<GameSettingCollection> fCombatCoverBlindFireTimeMax;
extern SettingT<GameSettingCollection> fCombatCoverBlindFireTimeMin;
namespace BSRandom { float Float(float, float); }
extern SettingT<GameSettingCollection> fCombatCoverChangeStanceChance;
extern SettingT<GameSettingCollection> fCombatCoverChangePositionChance;
extern SettingT<GameSettingCollection> fCombatCoverChangeCoverChance;
extern SettingT<GameSettingCollection> fCombatCoverSearchDistanceMax;
extern SettingT<GameSettingCollection> fCombatCoverSearchDistanceMin;
extern SettingT<GameSettingCollection> fCombatCoverWaitTimeMax;
extern SettingT<GameSettingCollection> fCombatCoverWaitTimeMid;
extern SettingT<GameSettingCollection> fCombatCoverWaitTimeMin;
extern SettingT<GameSettingCollection> fCombatCoverWaitTimeVariance;
extern SettingT<GameSettingCollection> fCombatCoverAttackTimeMax;
extern SettingT<GameSettingCollection> fCombatCoverAttackTimeMid;
extern SettingT<GameSettingCollection> fCombatCoverAttackTimeMin;
extern SettingT<GameSettingCollection> fCombatCoverAttackTimeVariance;
extern SettingT<GameSettingCollection> fCombatCoverAttackStopHealthPercentageMin;
extern SettingT<GameSettingCollection> fCombatCoverAttackStopHealthPercentageMax;
extern SettingT<GameSettingCollection> fCombatCoverAttackStopChanceMax;
extern SettingT<GameSettingCollection> fCombatCoverAttackStopChanceMin;
extern SettingT<GameSettingCollection> fCombatCoverAdvanceChanceMax;
extern SettingT<GameSettingCollection> fCombatCoverAdvanceChanceMid;
extern SettingT<GameSettingCollection> fCombatCoverAdvanceChanceMin;
extern SettingT<GameSettingCollection> fCombatCoverFlankChanceMax;
extern SettingT<GameSettingCollection> fCombatCoverFlankChanceMid;
extern SettingT<GameSettingCollection> fCombatCoverFlankChanceMin;
extern SettingT<GameSettingCollection> fCombatCoverPairedRushChanceMax;
extern SettingT<GameSettingCollection> fCombatCoverPairedRushChanceMid;
extern SettingT<GameSettingCollection> fCombatCoverPairedRushChanceMin;

float CombatAIFormulas::CalcCoverSearchDistance(Actor *apActor) {
    TESCombatStyle *pCombatStyle = apActor->GetCombatStyle();
    if (pCombatStyle->QCoverData()->fCoverSearchDistanceMult > 0.0f)
        return Interpolate(pCombatStyle->QCoverData()->fCoverSearchDistanceMult, fCombatCoverSearchDistanceMin.Float(),
            fCombatCoverSearchDistanceMax.Float());
    return 0.0f;
}

float CombatAIFormulas::CalcCoverWaitTime(Actor *apActor) {
    float fInterpolate = Interpolate(CalcModifiedDefensiveMultOffset(apActor), fCombatCoverWaitTimeMin.Float(),
        fCombatCoverWaitTimeMid.Float(), fCombatCoverWaitTimeMax.Float());
    return (BSRandom::Float(-fCombatCoverWaitTimeVariance.Float(), fCombatCoverWaitTimeVariance.Float()) + 1.0f) * fInterpolate;
}

float CombatAIFormulas::CalcCoverAttackTime(Actor *apActor) {
    float fInterpolate = Interpolate(CalcModifiedOffensiveMultOffset(apActor), fCombatCoverAttackTimeMin.Float(),
        fCombatCoverAttackTimeMid.Float(), fCombatCoverAttackTimeMax.Float());
    return (BSRandom::Float(-fCombatCoverAttackTimeVariance.Float(), fCombatCoverAttackTimeVariance.Float()) + 1.0f) * fInterpolate;
}

float CombatAIFormulas::CalcCoverAttackStopChance(Actor *apActor) {
    if (apActor->QCombatController()) {
        float fHealthPercentage = apActor->GetHealthPercentage(apActor->QCombatController()->GetCombatState()->GetContinuousDamageTaken());
        float fInterpolate = Interpolate(CalcDefensiveMult(apActor), fCombatCoverAttackStopHealthPercentageMax.Float(),
            fCombatCoverAttackStopHealthPercentageMin.Float());
        if (fHealthPercentage > fInterpolate)
            return Interpolate(fHealthPercentage, fInterpolate, fCombatCoverAttackStopHealthPercentageMax.Float(),
                fCombatCoverAttackStopChanceMin.Float(), fCombatCoverAttackStopChanceMax.Float());
        return 0.0f;
    }
    return 0.0f;
}

float CombatAIFormulas::CalcCoverBlindFireChance(Actor *apActor) {
    float fdefensiveMultOffset = Interpolate(CalcDefensiveMultOffset(apActor), fCombatCoverBlindFireChanceMin.uValue.f,
        fCombatCoverBlindFireChanceMid.uValue.f, fCombatCoverBlindFireChanceMax.uValue.f);
    if (apActor->QCombatController()) {
        AITimeStamp stamp = apActor->QCombatController()->GetCombatState()->GetLastAttackedTimeStamp();
        if (stamp.ElapsedTime() < fCombatCoverBlindFireChanceBonusLastAttackedTime.uValue.f)
            fdefensiveMultOffset *= fCombatCoverBlindFireChanceBonusMult.uValue.f;
    }
    return fdefensiveMultOffset;
}

float CombatAIFormulas::CalcCoverBlindFireTime() {
    return BSRandom::Float(fCombatCoverBlindFireTimeMin.Float(), fCombatCoverBlindFireTimeMax.Float());
}

float CombatAIFormulas::CalcCoverChangeStanceChance() {
    return fCombatCoverChangeStanceChance.Float();
}

float CombatAIFormulas::CalcCoverChangePositionChance() {
    return fCombatCoverChangePositionChance.Float();
}

float CombatAIFormulas::CalcCoverAdvanceChance(Actor *apActor) {
    return Interpolate(CalcOffensiveMultOffset(apActor), fCombatCoverAdvanceChanceMin.Float(), fCombatCoverAdvanceChanceMid.Float(),
        fCombatCoverAdvanceChanceMax.Float());
}

float CombatAIFormulas::CalcCoverFlankChance(Actor *apActor) {
    return Interpolate(CalcOffensiveMultOffset(apActor), fCombatCoverFlankChanceMin.Float(), fCombatCoverFlankChanceMid.Float(),
        fCombatCoverFlankChanceMax.Float());
}

float CombatAIFormulas::CalcCoverChangeCoverChance() {
    return fCombatCoverChangeCoverChance.Float();
}

float CombatAIFormulas::CalcCoverPairedRushChance(Actor *apActor) {
    return Interpolate(CalcOffensiveMultOffset(apActor), fCombatCoverPairedRushChanceMin.Float(), fCombatCoverPairedRushChanceMid.Float(),
        fCombatCoverPairedRushChanceMax.Float());
}
