#include "bsmain/setting.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combataiformulas.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<GameSettingCollection> fCombatRangedGunReloadBehindCoverChanceMax;
extern SettingT<GameSettingCollection> fCombatRangedGunReloadBehindCoverChanceMid;
extern SettingT<GameSettingCollection> fCombatRangedGunReloadBehindCoverChanceMin;
extern SettingT<GameSettingCollection> fCombatRangedThrowChanceMax;
extern SettingT<GameSettingCollection> fCombatRangedThrowChanceMin;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMax;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMin;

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
