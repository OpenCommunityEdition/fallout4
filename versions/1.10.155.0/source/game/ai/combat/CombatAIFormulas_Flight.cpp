#include "bscore/bsrandom.h"
#include "bsmain/setting.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combataiformulas.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/tescombatstyle.h"

extern SettingT<GameSettingCollection> fCombatOrbitTimeMax;
extern SettingT<GameSettingCollection> fCombatOrbitTimeMin;
extern SettingT<GameSettingCollection> fCombatDiveBombChanceMax;
extern SettingT<GameSettingCollection> fCombatDiveBombChanceMin;
extern SettingT<GameSettingCollection> fCombatHoverChanceMax;
extern SettingT<GameSettingCollection> fCombatHoverChanceMin;
extern SettingT<GameSettingCollection> fCombatHoverTimeMax;
extern SettingT<GameSettingCollection> fCombatHoverTimeMin;
extern SettingT<GameSettingCollection> fCombatHoverStrafeTimeMax;
extern SettingT<GameSettingCollection> fCombatHoverStrafeTimeMin;
extern SettingT<GameSettingCollection> fCombatGroundAttackChanceMax;
extern SettingT<GameSettingCollection> fCombatGroundAttackChanceMin;
extern SettingT<GameSettingCollection> fCombatGroundAttackTimeMax;
extern SettingT<GameSettingCollection> fCombatGroundAttackTimeMin;
extern SettingT<GameSettingCollection> fCombatPerchAttackChanceMax;
extern SettingT<GameSettingCollection> fCombatPerchAttackChanceMin;
extern SettingT<GameSettingCollection> fCombatPerchAttackTimeMax;
extern SettingT<GameSettingCollection> fCombatPerchAttackTimeMin;
extern SettingT<GameSettingCollection> fCombatFlyingAttackChanceMax;
extern SettingT<GameSettingCollection> fCombatFlyingAttackChanceMin;

float CombatAIFormulas::CalcOrbitTime(Actor *apActor) {
    float foffensiveMult = CalcModifiedOffensiveMult(apActor);
    float fmaxtime = Interpolate(foffensiveMult, fCombatOrbitTimeMax.uValue.f, fCombatOrbitTimeMin.uValue.f);
    return RandomFloat(fCombatOrbitTimeMin.uValue.f, fmaxtime);
}

float CombatAIFormulas::CalcDiveBombChance(Actor *apActor) {
    return Interpolate(apActor->GetCombatStyle()->QDiveBombChance(), fCombatDiveBombChanceMin.uValue.f, fCombatDiveBombChanceMax.uValue.f);
}

float CombatAIFormulas::CalcHoverChance(Actor *apActor) {
    return Interpolate(apActor->GetCombatStyle()->QHoverChance(), fCombatHoverChanceMin.uValue.f, fCombatHoverChanceMax.uValue.f);
}

float CombatAIFormulas::CalcHoverTime(Actor *apActor) {
    TESCombatStyle *pcombatStyle = apActor->GetCombatStyle();
    float fmaxtime = pcombatStyle->QHoverTimeMult();
    return RandomFloat(fCombatHoverTimeMin.uValue.f, Interpolate(fmaxtime, fCombatHoverTimeMin.uValue.f, fCombatHoverTimeMax.uValue.f));
}

float CombatAIFormulas::CalcHoverStrafeTime(Actor *apActor) {
    TESCombatStyle *pcombatStyle = apActor->GetCombatStyle();
    float fmaxtime = pcombatStyle->QHoverTimeMult();
    return RandomFloat(fCombatHoverStrafeTimeMin.uValue.f, Interpolate(fmaxtime, fCombatHoverStrafeTimeMin.uValue.f,
        fCombatHoverStrafeTimeMax.uValue.f));
}

float CombatAIFormulas::CalcGroundAttackChance(Actor *apActor) {
    return Interpolate(apActor->GetCombatStyle()->QGroundAttackChance(), fCombatGroundAttackChanceMin.uValue.f,
        fCombatGroundAttackChanceMax.uValue.f);
}

float CombatAIFormulas::CalcGroundAttackTime(Actor *apActor) {
    TESCombatStyle *pcombatStyle = apActor->GetCombatStyle();
    float fmaxtime = pcombatStyle->QGroundAttackTimeMult();
    return RandomFloat(fCombatGroundAttackTimeMin.uValue.f, Interpolate(fmaxtime, fCombatGroundAttackTimeMin.uValue.f,
        fCombatGroundAttackTimeMax.uValue.f));
}

float CombatAIFormulas::CalcPerchAttackChance(Actor *apActor) {
    return Interpolate(apActor->GetCombatStyle()->QPerchAttackChance(), fCombatPerchAttackChanceMin.uValue.f,
        fCombatPerchAttackChanceMax.uValue.f);
}

float CombatAIFormulas::CalcPerchAttackTime(Actor *apActor) {
    TESCombatStyle *pcombatStyle = apActor->GetCombatStyle();
    return RandomFloat(fCombatPerchAttackTimeMin.uValue.f, Interpolate(pcombatStyle->QPerchAttackTimeMult(),
        fCombatPerchAttackTimeMin.uValue.f, fCombatPerchAttackTimeMax.uValue.f));
}

float CombatAIFormulas::CalcFlyingAttackChance(Actor *apActor) {
    return Interpolate(apActor->GetCombatStyle()->QFlyingAttackChance(), fCombatFlyingAttackChanceMin.uValue.f,
        fCombatFlyingAttackChanceMax.uValue.f);
}
