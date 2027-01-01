#include "bsmain/setting.h"
#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataiformulas.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatstate.h"
#include "game/ai/combat/combatutilities.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/tescombatstyle.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<GameSettingCollection> fCombatSpecialAttackChanceMax;
extern SettingT<GameSettingCollection> fCombatSpecialAttackChanceMin;
extern SettingT<GameSettingCollection> fCombatBlockAttackChanceMax;
extern SettingT<GameSettingCollection> fCombatBlockAttackChanceMin;
extern SettingT<GameSettingCollection> fCombatBlockWhenIncapacitatedTimeLimit;
extern SettingT<GameSettingCollection> fCombatParryChanceMax;
extern SettingT<GameSettingCollection> fCombatParryChanceMin;
extern SettingT<GameSettingCollection> fCombatBlockThreatChanceMax;
extern SettingT<GameSettingCollection> fCombatBlockThreatChanceMin;
extern SettingT<GameSettingCollection> fCombatBlockStartDistanceMax;
extern SettingT<GameSettingCollection> fCombatBlockStartDistanceMin;
extern SettingT<GameSettingCollection> fCombatBlockStopDistanceMax;
extern SettingT<GameSettingCollection> fCombatBlockStopDistanceMin;
extern SettingT<GameSettingCollection> fCombatBlockTimeMax;
extern SettingT<GameSettingCollection> fCombatBlockTimeMid;
extern SettingT<GameSettingCollection> fCombatBlockTimeMin;
extern SettingT<GameSettingCollection> fCombatBashChanceMax;
extern SettingT<GameSettingCollection> fCombatBashChanceMin;
extern SettingT<GameSettingCollection> fCombatOffensiveBashChanceMax;
extern SettingT<GameSettingCollection> fCombatOffensiveBashChanceMin;

float CombatAIFormulas::CalcSpecialAttackChance(Actor *apActor) {
    return Interpolate(apActor->GetCombatStyle()->QSpecialAttackMult(), fCombatSpecialAttackChanceMin.uValue.f,
        fCombatSpecialAttackChanceMax.uValue.f);
}

float CombatAIFormulas::CalcBlockAttackChance(Actor *apActor) {
    float fchance = Interpolate(CalcDefensiveMult(apActor), fCombatBlockAttackChanceMin.uValue.f, fCombatBlockAttackChanceMax.uValue.f);
    if (apActor->QCombatController()) {
        float fbaseMult = apActor->QCombatController()->GetCombatState()->GetLastIncapacitatedTimeStamp().ElapsedTime();
        if (fbaseMult < fCombatBlockWhenIncapacitatedTimeLimit.uValue.f)
            fchance *= apActor->GetCombatStyle()->QBlockWhenIncapacitatedMult();
    }
    return fchance;
}

float CombatAIFormulas::CalcBlockThreatChance(Actor *apActor) {
    return Interpolate(CalcDefensiveMult(apActor), fCombatBlockThreatChanceMin.Float(), fCombatBlockThreatChanceMax.Float());
}

float CombatAIFormulas::CalcBlockStartDistance(Actor *apActor, Actor *apTarget) {
    float fCalcDefensiveMult = CalcDefensiveMult(apActor);
    float fInterpolate = Interpolate(CombatUtilities::IsActorUsingMagic(apTarget) ? 0 : fCalcDefensiveMult,
        fCombatBlockStartDistanceMin.Float(), fCombatBlockStartDistanceMax.Float());
    return CombatUtilities::CalculateMeleeAttackRange(apTarget, apActor) + fInterpolate;
}

float CombatAIFormulas::CalcBlockStopDistance(Actor *apActor, Actor *apTarget) {
    float fCalcDefensiveMult = CalcDefensiveMult(apActor);
    float fInterpolate = Interpolate(CombatUtilities::IsActorUsingMagic(apTarget) ? 0 : fCalcDefensiveMult,
        fCombatBlockStopDistanceMin.Float(), fCombatBlockStopDistanceMax.Float());
    return CombatUtilities::CalculateMeleeAttackRange(apTarget, apActor) + fInterpolate;
}

float CombatAIFormulas::CalcBlockTime(Actor *apActor) {
    return Interpolate(CalcDefensiveMult(apActor) * 2.0f - 1.0f, fCombatBlockTimeMin.Float(), fCombatBlockTimeMid.Float(),
        fCombatBlockTimeMax.Float());
}

float CombatAIFormulas::CalcBashChance(Actor *apActor, Actor *apTarget) {
    float fInterpolate = Interpolate(CalcDefensiveMult(apActor), fCombatBashChanceMin.Float(), fCombatBashChanceMax.Float());
    return CalcBashChanceMult(apActor, apTarget) * fInterpolate;
}

float CombatAIFormulas::CalcOffensiveBashChance(Actor *apActor, Actor *apTarget) {
    float fInterpolate = Interpolate(CalcModifiedOffensiveMult(apActor), fCombatOffensiveBashChanceMin.Float(),
        fCombatOffensiveBashChanceMax.Float());
    return CalcBashChanceMult(apActor, apTarget) * fInterpolate;
}

float CombatAIFormulas::CalcParryChance(Actor *apActor) {
    float fchance = Interpolate(CalcDefensiveMult(apActor), fCombatParryChanceMin.uValue.f, fCombatParryChanceMax.uValue.f);
    if (apActor->QCombatController()) {
        AITimeStamp stamp = apActor->QCombatController()->GetCombatState()->GetLastIncapacitatedTimeStamp();
        if (stamp.ElapsedTime() < fCombatBlockWhenIncapacitatedTimeLimit.uValue.f)
            fchance *= apActor->GetCombatStyle()->QBlockWhenIncapacitatedMult();
    }
    return fchance;
}
