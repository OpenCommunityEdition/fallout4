#include <float.h>
#include "bsmain/setting.h"
#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataiformulas.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatinventory.h"
#include "game/ai/combat/combatstate.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<GameSettingCollection> fCombatRangedBowAttackChanceLastAttackBonus;
extern SettingT<GameSettingCollection> fCombatRangedBowAttackChanceLastAttackBonusTime;
extern SettingT<GameSettingCollection> fCombatRangedBowAttackChanceMax;
extern SettingT<GameSettingCollection> fCombatRangedBowAttackChanceMin;
extern SettingT<GameSettingCollection> fCombatRangedGunAttackChanceMax;
extern SettingT<GameSettingCollection> fCombatRangedGunAttackChanceMin;
extern SettingT<GameSettingCollection> fCombatRangedTargetCloseDistanceMax;
extern SettingT<GameSettingCollection> fCombatRangedTargetCloseDistanceMin;
extern SettingT<GameSettingCollection> fCombatRangedTargetCloseOffsensiveMult;
extern SettingT<GameSettingCollection> fCombatRangedGunReloadBehindCoverChanceMax;
extern SettingT<GameSettingCollection> fCombatRangedGunReloadBehindCoverChanceMid;
extern SettingT<GameSettingCollection> fCombatRangedGunReloadBehindCoverChanceMin;
extern SettingT<GameSettingCollection> fCombatRangedThrowChanceMax;
extern SettingT<GameSettingCollection> fCombatRangedThrowChanceMin;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMax;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMin;

float CombatAIFormulas::CalcRangedModifiedOffensiveMult(Actor &arActor) {
    float fmodifiedOffensiveMult = CalcModifiedOffensiveMult(&arActor);
    if (fmodifiedOffensiveMult < fCombatRangedTargetCloseOffsensiveMult.uValue.f) {
        float feffectiveDistance;
        if (arActor.QCombatController())
            feffectiveDistance = arActor.QCombatController()->QCombatInventory()->QEffectiveDistanceMin();
        else
            feffectiveDistance = FLT_MAX;
        float fdistancePercent = Interpolate(feffectiveDistance, fCombatRangedTargetCloseDistanceMin.uValue.f,
            fCombatRangedTargetCloseDistanceMax.uValue.f, 1.0f, 0.0f);
        return Approach(fmodifiedOffensiveMult, fCombatRangedTargetCloseOffsensiveMult.uValue.f, fdistancePercent);
    }
    return fmodifiedOffensiveMult;
}

float CombatAIFormulas::CalcRangedBowAttackChance(Actor *apActor) {
    float fbaseChance = Interpolate(CalcRangedModifiedOffensiveMult(*apActor), fCombatRangedBowAttackChanceMin.uValue.f,
        fCombatRangedBowAttackChanceMax.uValue.f);
    if (apActor->QCombatController()) {
        AITimeStamp hit = apActor->QCombatController()->GetCombatState()->GetLastAttackTimeStamp();
        float fchance = hit.ElapsedTime();
        float fbaseMult = fCombatRangedBowAttackChanceLastAttackBonusTime.uValue.f;
        if (fchance >= fbaseMult)
            fchance = fbaseMult;
        return Interpolate(fchance, 0.0f, fbaseMult, 0.0f,
            fCombatRangedBowAttackChanceLastAttackBonus.uValue.f * fbaseChance) + fbaseChance;
    }
    return fbaseChance;
}

float CombatAIFormulas::CalcRangedGunAttackChance(Actor *apActor) {
    return Interpolate(CalcRangedModifiedOffensiveMult(*apActor), fCombatRangedGunAttackChanceMin.uValue.f,
        fCombatRangedGunAttackChanceMax.uValue.f);
}

float CombatAIFormulas::CalcRangedGunReloadBehindCoverChance(Actor *apActor) {
    return Interpolate(CalcModifiedDefensiveMultOffset(apActor), fCombatRangedGunReloadBehindCoverChanceMin.Float(),
        fCombatRangedGunReloadBehindCoverChanceMid.Float(), fCombatRangedGunReloadBehindCoverChanceMax.Float());
}

float CombatAIFormulas::CalcRangedThrowChance(Actor *apActor) {
    return Interpolate(CalcModifiedOffensiveMult(apActor), fCombatRangedThrowChanceMin.Float(), fCombatRangedThrowChanceMax.Float());
}

float CombatAIFormulas::CalcRangedGrenadeThrowChance(Actor *apActor) {
    return Interpolate(CalcModifiedOffensiveMult(apActor), fCombatRangedGrenadeThrowChanceMin.Float(),
        fCombatRangedGrenadeThrowChanceMax.Float());
}
